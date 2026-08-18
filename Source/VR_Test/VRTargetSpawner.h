#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VRTargetSpawner.generated.h"

UCLASS()
class VR_TEST_API AVRTargetSpawner : public AActor
{
    GENERATED_BODY()

public:
    AVRTargetSpawner();

    // Target Blueprint to spawn
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner")
    TSubclassOf<class AVRTarget> TargetClass;

    // How often to spawn a target in seconds
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner")
    float SpawnInterval = 2.0f;

    // Spawn area width in cm
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner")
    float SpawnAreaWidth = 300.0f;

    // Spawn area height in cm
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner")
    float SpawnAreaHeight = 200.0f;

    // Max targets alive at once
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawner")
    int32 MaxTargets = 5;

    // Start spawning
    UFUNCTION(BlueprintCallable, Category = "Spawner")
    void StartSpawning();

    // Stop spawning
    UFUNCTION(BlueprintCallable, Category = "Spawner")
    void StopSpawning();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

private:
    FTimerHandle SpawnTimerHandle;
    TArray<AVRTarget*> ActiveTargets;
    void SpawnTarget();
    void CleanDeadTargets();

    UFUNCTION()
    void HandleTargetMissed();
};