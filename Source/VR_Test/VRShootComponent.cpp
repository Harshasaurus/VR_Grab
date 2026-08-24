#include "VRShootComponent.h"
#include "VRTarget.h"
#include "MotionControllerComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "GameFramework/Pawn.h"
#include "DrawDebugHelpers.h"
#include "Kismet/GameplayStatics.h"

UVRShootComponent::UVRShootComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UVRShootComponent::BeginPlay()
{
    Super::BeginPlay();

    TimeRemaining = GameDuration;

    // Auto find motion controller
    AActor* Owner = GetOwner();
    if (Owner)
    {
        TArray<UActorComponent*> Components;
        Owner->GetComponents(UMotionControllerComponent::StaticClass(), Components);

        for (UActorComponent* Comp : Components)
        {
            UMotionControllerComponent* MC = Cast<UMotionControllerComponent>(Comp);
            if (MC && MC->GetName().Contains(bIsRightHand ? "RightAim" : "LeftAim"))
            {
                MotionControllerComponent = MC;
                UE_LOG(LogTemp, Warning, TEXT("ShootComponent: Found controller: %s"),
                    *MC->GetName());
                break;
            }
        }
    }

    SetupInputBindings();
    // Game no longer auto-starts here  call StartGame() from the start screen widget
}

void UVRShootComponent::SetupInputBindings()
{
    APawn* OwnerPawn = Cast<APawn>(GetOwner());
    if (!OwnerPawn) return;

    UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(
        OwnerPawn->InputComponent);
    if (!EIC) return;

    // Use Index Trigger (T key in simulator) for shooting
    FString ActionName = bIsRightHand ?
        TEXT("/Game/VRTemplate/Input/Actions/IA_Shoot_Right") :
        TEXT("/Game/VRTemplate/Input/Actions/IA_Shoot_Left");

    UInputAction* ShootAction = LoadObject<UInputAction>(nullptr, *ActionName);

    if (ShootAction)
    {
        EIC->BindAction(ShootAction, ETriggerEvent::Started,
            this, &UVRShootComponent::OnShootPressed);
        UE_LOG(LogTemp, Warning, TEXT("ShootComponent: Input bound for %s hand"),
            bIsRightHand ? TEXT("Right") : TEXT("Left"));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("ShootComponent: Could not find shoot action!"));
    }
}

void UVRShootComponent::StartGame()
{
    bGameActive = true;
    Score = 0;
    ShotsFired = 0;
    ShotsHit = 0;
    TimeRemaining = GameDuration;

    // Tick every second for timer
    GetWorld()->GetTimerManager().SetTimer(
        GameTimerHandle,
        this,
        &UVRShootComponent::OnGameTimerTick,
        1.0f,
        true
    );

    UE_LOG(LogTemp, Warning, TEXT("Game Started! You have %f seconds!"), GameDuration);
}

void UVRShootComponent::OnGameTimerTick()
{
    if (!bGameActive) return;

    TimeRemaining -= 1.0f;
    UE_LOG(LogTemp, Warning, TEXT("Time remaining: %f | Score: %d"),
        TimeRemaining, Score);

    if (TimeRemaining <= 0.0f)
    {
        bGameActive = false;
        GetWorld()->GetTimerManager().ClearTimer(GameTimerHandle);
        OnGameOver.Broadcast();
        UE_LOG(LogTemp, Warning, TEXT("GAME OVER! Final Score: %d | Accuracy: %.1f%% (%d/%d)"),
            Score, GetAccuracy(), ShotsHit, ShotsFired);
    }
}

void UVRShootComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    // Draw debug laser from controller every frame
    if (MotionControllerComponent && bGameActive)
    {
        FVector Start = MotionControllerComponent->GetComponentLocation();
        FVector Forward = MotionControllerComponent->GetForwardVector();
        FVector End = Start + (Forward * ShootRange);

        DrawDebugLine(GetWorld(), Start, End, FColor::Red, false, -1.0f, 0, 0.5f);
    }
}

void UVRShootComponent::OnShootPressed()
{
    Shoot();
}

void UVRShootComponent::Shoot()
{
    if (!bGameActive || !MotionControllerComponent) return;

    ShotsFired++;

    FVector Start = MotionControllerComponent->GetComponentLocation();
    FVector Forward = MotionControllerComponent->GetForwardVector();
    FVector End = Start + (Forward * ShootRange);

    FHitResult HitResult;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(GetOwner());

    bool bHit = GetWorld()->LineTraceSingleByChannel(
        HitResult,
        Start,
        End,
        ECC_Visibility,
        Params
    );

    bool bHitTarget = false;
    FString HitActorName = TEXT("Nothing");

    if (bHit)
    {
        // Cache the name now  the actor may be destroyed by OnHit() below
        HitActorName = HitResult.GetActor()->GetName();

        AVRTarget* Target = Cast<AVRTarget>(HitResult.GetActor());
        if (Target)
        {
            bHitTarget = true;
            Target->OnHit();
            AddScore(Target->PointValue);
        }

        // Debug sphere at hit point
        DrawDebugSphere(GetWorld(), HitResult.Location, 5.0f, 8,
            FColor::Green, false, 1.0f);
    }

    if (bHitTarget)
    {
        ShotsHit++;
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("Shot missed! Accuracy: %.1f%% (%d/%d)"),
            GetAccuracy(), ShotsHit, ShotsFired);
    }

    UE_LOG(LogTemp, Warning, TEXT("Shot fired! Hit: %s"), *HitActorName);
}

void UVRShootComponent::AddScore(int32 Points)
{
    Score += Points;
    OnScoreChanged.Broadcast(Score);
    UE_LOG(LogTemp, Warning, TEXT("Score: %d"), Score);
}

float UVRShootComponent::GetAccuracy() const
{
    if (ShotsFired <= 0) return 0.0f;
    return (static_cast<float>(ShotsHit) / static_cast<float>(ShotsFired)) * 100.0f;
}
