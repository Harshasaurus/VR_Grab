#include "VRTargetSpawner.h"
#include "VRTarget.h"

AVRTargetSpawner::AVRTargetSpawner()
{
    PrimaryActorTick.bCanEverTick = false;
}

void AVRTargetSpawner::BeginPlay()
{
    Super::BeginPlay();
    // No longer auto-starts  call StartSpawning() from the start screen widget
}

void AVRTargetSpawner::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AVRTargetSpawner::StartSpawning()
{
    GetWorldTimerManager().SetTimer(
        SpawnTimerHandle,
        this,
        &AVRTargetSpawner::SpawnTarget,
        SpawnInterval,
        true  // loop
    );

    UE_LOG(LogTemp, Warning, TEXT("Spawner: Started spawning every %f seconds"),
        SpawnInterval);
}

void AVRTargetSpawner::StopSpawning()
{
    GetWorldTimerManager().ClearTimer(SpawnTimerHandle);
    UE_LOG(LogTemp, Warning, TEXT("Spawner: Stopped"));
}

void AVRTargetSpawner::CleanDeadTargets()
{
    // Remove null/destroyed targets from array
    ActiveTargets.RemoveAll([](AVRTarget* T)
        {
            return T == nullptr || !IsValid(T);
        });
}

void AVRTargetSpawner::SpawnTarget()
{
    if (!TargetClass)
    {
        UE_LOG(LogTemp, Error, TEXT("Spawner: No TargetClass set!"));
        return;
    }

    CleanDeadTargets();

    // Don't spawn if at max
    if (ActiveTargets.Num() >= MaxTargets)
    {
        UE_LOG(LogTemp, Warning, TEXT("Spawner: Max targets reached (%d)"), MaxTargets);
        return;
    }

    // Random position within spawn area
    FVector SpawnOffset = FVector(
        0.0f,
        FMath::RandRange(-SpawnAreaWidth / 2, SpawnAreaWidth / 2),
        FMath::RandRange(0.0f, SpawnAreaHeight)
    );

    FVector SpawnLocation = GetActorLocation() + SpawnOffset;
    FRotator SpawnRotation = GetActorRotation();

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    AVRTarget* NewTarget = GetWorld()->SpawnActor<AVRTarget>(
        TargetClass, SpawnLocation, SpawnRotation, SpawnParams);

    if (NewTarget)
    {
        ActiveTargets.Add(NewTarget);
        NewTarget->OnTargetMissed.AddDynamic(this, &AVRTargetSpawner::HandleTargetMissed);
        UE_LOG(LogTemp, Warning, TEXT("Spawner: Spawned target. Active: %d"),
            ActiveTargets.Num());
    }
}

void AVRTargetSpawner::HandleTargetMissed()
{
    UE_LOG(LogTemp, Warning, TEXT("Spawner: A target expired unhit."));
}