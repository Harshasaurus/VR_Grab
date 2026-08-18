#include "VRTarget.h"
#include "Components/StaticMeshComponent.h"

AVRTarget::AVRTarget()
{
    PrimaryActorTick.bCanEverTick = true;

    MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
    RootComponent = MeshComponent;

    // No physics  targets are stationary/scripted movement
    MeshComponent->SetSimulatePhysics(false);
    MeshComponent->SetCollisionProfileName(TEXT("BlockAll"));
}

void AVRTarget::BeginPlay()
{
    Super::BeginPlay();

    StartLocation = GetActorLocation();

    // Start lifetime countdown
    GetWorldTimerManager().SetTimer(
        LifeTimerHandle,
        this,
        &AVRTarget::OnLifeTimeExpired,
        LifeTime,
        false
    );
}

void AVRTarget::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bIsDead) return;

    // Sine wave side to side movement
    if (MovementSpeed > 0.0f)
    {
        MovementTime += DeltaTime * MovementSpeed;
        FVector NewLocation = StartLocation;
        NewLocation.Y += FMath::Sin(MovementTime) * MovementRange;
        SetActorLocation(NewLocation);
    }
}

void AVRTarget::OnHit()
{
    if (bIsDead) return;
    bIsDead = true;

    // Cancel lifetime timer
    GetWorldTimerManager().ClearTimer(LifeTimerHandle);

    // Broadcast score to anyone listening
    OnTargetHit.Broadcast(PointValue);

    UE_LOG(LogTemp, Warning, TEXT("Target hit! Points: %d"), PointValue);

    // Enable physics so target falls dramatically on hit
    MeshComponent->SetSimulatePhysics(true);
    MeshComponent->SetCollisionProfileName(TEXT("PhysicsActor"));

    // Apply random impulse for dramatic fall
    FVector RandomImpulse = FVector(
        FMath::RandRange(-200.0f, 200.0f),
        FMath::RandRange(-200.0f, 200.0f),
        FMath::RandRange(300.0f, 600.0f)
    );
    MeshComponent->AddImpulse(RandomImpulse);

    // Destroy after 2 seconds
    FTimerHandle DestroyTimer;
    GetWorldTimerManager().SetTimer(
        DestroyTimer,
        [this]() { Destroy(); },
        2.0f,
        false
    );
}

void AVRTarget::OnLifeTimeExpired()
{
    if (bIsDead) return;
    bIsDead = true;

    UE_LOG(LogTemp, Warning, TEXT("Target expired! Missed."));

    // Notify listeners (spawner) this target went unhit
    OnTargetMissed.Broadcast();

    // Just destroy  missed shot
    Destroy();
}
