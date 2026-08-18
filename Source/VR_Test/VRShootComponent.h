#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "VRShootComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnScoreChanged, int32, NewScore);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGameOver);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class VR_TEST_API UVRShootComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UVRShootComponent();

    // Motion controller this component shoots from
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VR Shoot")
    class UMotionControllerComponent* MotionControllerComponent;

    // Is this the right hand?
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VR Shoot")
    bool bIsRightHand = true;

    // How far the raycast shoots in cm
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VR Shoot")
    float ShootRange = 5000.0f;

    // Current score
    UPROPERTY(BlueprintReadOnly, Category = "VR Shoot")
    int32 Score = 0;

    // Game timer in seconds
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VR Shoot")
    float GameDuration = 60.0f;

    // Time remaining
    UPROPERTY(BlueprintReadOnly, Category = "VR Shoot")
    float TimeRemaining = 60.0f;

    // Is game active?
    UPROPERTY(BlueprintReadOnly, Category = "VR Shoot")
    bool bGameActive = false;

    // Total shots fired this game
    UPROPERTY(BlueprintReadOnly, Category = "VR Shoot")
    int32 ShotsFired = 0;

    // Total shots that hit a target this game
    UPROPERTY(BlueprintReadOnly, Category = "VR Shoot")
    int32 ShotsHit = 0;

    // Called when score changes
    UPROPERTY(BlueprintAssignable, Category = "VR Shoot")
    FOnScoreChanged OnScoreChanged;

    // Called when game ends
    UPROPERTY(BlueprintAssignable, Category = "VR Shoot")
    FOnGameOver OnGameOver;

    // Start the game
    UFUNCTION(BlueprintCallable, Category = "VR Shoot")
    void StartGame();

    // Shoot raycast from controller
    UFUNCTION(BlueprintCallable, Category = "VR Shoot")
    void Shoot();

    // Add points to score
    UFUNCTION(BlueprintCallable, Category = "VR Shoot")
    void AddScore(int32 Points);

    // Accuracy as a 0-100 percentage (0 if no shots fired yet)
    UFUNCTION(BlueprintCallable, Category = "VR Shoot")
    float GetAccuracy() const;

protected:
    virtual void BeginPlay() override;

public:
    virtual void TickComponent(float DeltaTime, ELevelTick TickType,
        FActorComponentTickFunction* ThisTickFunction) override;

private:
    void OnShootPressed();
    void SetupInputBindings();
    FTimerHandle GameTimerHandle;
    void OnGameTimerTick();
};
