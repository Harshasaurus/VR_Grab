#include "VRGrabComponent.h"
#include "VRGrabbable.h"
#include "DrawDebugHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

UVRGrabComponent::UVRGrabComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
    bIsHolding = false;
    HeldObject = nullptr;
}

void UVRGrabComponent::BeginPlay()
{
    Super::BeginPlay();
    SetupInputBindings();
}

void UVRGrabComponent::SetupInputBindings()
{
    // Get the pawn that owns this component
    APawn* OwnerPawn = Cast<APawn>(GetOwner());
    if (!OwnerPawn) return;

    // Get the player controller
    APlayerController* PC = Cast<APlayerController>(OwnerPawn->GetController());
    if (!PC) return;

    // Get Enhanced Input Component from the pawn
    UEnhancedInputComponent* EIC = Cast<UEnhancedInputComponent>(
        OwnerPawn->InputComponent);
    if (!EIC) return;

    // Find the grab input action from the project
    // Right hand uses GrabRight, Left hand uses GrabLeft
    FString ActionName = bIsRightHand ?
        TEXT("/Game/VRTemplate/Input/Actions/IA_Grab_Right") :
        TEXT("/Game/VRTemplate/Input/Actions/IA_Grab_Left");

    UInputAction* GrabAction = LoadObject<UInputAction>(
        nullptr, *ActionName);

    if (GrabAction)
    {
        // Bind Grab Pressed
        EIC->BindAction(GrabAction, ETriggerEvent::Started,
            this, &UVRGrabComponent::OnGrabPressed);

        // Bind Grab Released
        EIC->BindAction(GrabAction, ETriggerEvent::Completed,
            this, &UVRGrabComponent::OnGrabReleased);

        UE_LOG(LogTemp, Warning, TEXT("VRGrabComponent: Input bound for %s hand"),
            bIsRightHand ? TEXT("Right") : TEXT("Left"));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("VRGrabComponent: Could not find grab action at %s"),
            *ActionName);
    }
}

void UVRGrabComponent::OnGrabPressed()
{
    TryGrab();
}

void UVRGrabComponent::OnGrabReleased()
{
    TryRelease();
}

void UVRGrabComponent::TickComponent(float DeltaTime, ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    if (MotionControllerComponent)
    {
        FVector CurrentPos = MotionControllerComponent->GetComponentLocation();
        PositionHistory.Add(CurrentPos);

        if (PositionHistory.Num() > 5)
            PositionHistory.RemoveAt(0);

        // Debug sphere — green = empty hand, red = holding
        DrawDebugSphere(GetWorld(), CurrentPos, GrabRadius, 8,
            bIsHolding ? FColor::Red : FColor::Green, false, -1.0f);
    }
}

void UVRGrabComponent::TryGrab()
{
    if (bIsHolding) return;

    AVRGrabbable* Nearest = FindNearestGrabbable();
    if (Nearest && MotionControllerComponent)
    {
        HeldObject = Nearest;
        bIsHolding = true;
        HeldObject->Grab(MotionControllerComponent);
        UE_LOG(LogTemp, Warning, TEXT("Grabbed: %s"), *HeldObject->GetName());
    }
}

void UVRGrabComponent::TryRelease()
{
    if (!bIsHolding || !HeldObject) return;

    FVector ThrowVelocity = CalculateThrowVelocity();
    HeldObject->Release(ThrowVelocity);
    UE_LOG(LogTemp, Warning, TEXT("Released with velocity: %s"),
        *ThrowVelocity.ToString());

    HeldObject = nullptr;
    bIsHolding = false;
    PositionHistory.Empty();
}

AVRGrabbable* UVRGrabComponent::FindNearestGrabbable()
{
    if (!MotionControllerComponent) return nullptr;

    FVector HandLocation = MotionControllerComponent->GetComponentLocation();

    TArray<AActor*> FoundActors;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(),
        AVRGrabbable::StaticClass(), FoundActors);

    AVRGrabbable* Nearest = nullptr;
    float NearestDistance = GrabRadius;

    for (AActor* Actor : FoundActors)
    {
        float Distance = FVector::Dist(HandLocation, Actor->GetActorLocation());
        if (Distance < NearestDistance)
        {
            NearestDistance = Distance;
            Nearest = Cast<AVRGrabbable>(Actor);
        }
    }

    return Nearest;
}

FVector UVRGrabComponent::CalculateThrowVelocity()
{
    if (PositionHistory.Num() < 2) return FVector::ZeroVector;

    FVector OldestPos = PositionHistory[0];
    FVector NewestPos = PositionHistory.Last();
    return (NewestPos - OldestPos) * 1000.0f;
}