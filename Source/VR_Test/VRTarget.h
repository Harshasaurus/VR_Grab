#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VRTarget.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTargetHit, int32, PointValue);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTargetMissed);

UCLASS()
class VR_TEST_API AVRTarget : public AActor
{
    GENERATED_BODY()

public:
    AVRTarget();

    // Main mesh of the target
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "VR Target")
    UStaticMeshComponent* MeshComponent;

    // Points awarded when hit
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VR Target")
    int32 PointValue = 100;

    // How long before target disappears if not hit
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VR Target")
    float LifeTime = 5.0f;

    // How fast target moves side to side (0 = stationary)
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VR Target")
    float MovementSpeed = 0.0f;

    // Movement range in cm
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VR Target")
    float MovementRange = 100.0f;

    // Called when target is hit by raycast
    UFUNCTION(BlueprintCallable, Category = "VR Target")
    void OnHit();

    // Delegate  notifies spawner/score manager when hit
    UPROPERTY(BlueprintAssignable, Category = "VR Target")
    FOnTargetHit OnTargetHit;

    // Delegate  notifies spawner when target expired unhit (a "miss")
    UPROPERTY(BlueprintAssignable, Category = "VR Target")
    FOnTargetMissed OnTargetMissed;

    // Is this target already dead?
    UPROPERTY(BlueprintReadOnly, Category = "VR Target")
    bool bIsDead = false;

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

private:
    // Timer handle for lifetime
    FTimerHandle LifeTimerHandle;

    // Called when lifetime expires
    void OnLifeTimeExpired();

    // Starting location for movement calculation
    FVector StartLocation;

    // Time accumulator for sine movement
    float MovementTime = 0.0f;
};
