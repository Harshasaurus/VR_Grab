#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VREndWidget.generated.h"

class UTextBlock;
class UButton;
class UVRShootComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEndScreenReady);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnRetryRequested);

UCLASS()
class VR_TEST_API UVREndWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    // Call this once after creating the widget, passing the Pawn's shoot component
    UFUNCTION(BlueprintCallable, Category = "VR End")
    void InitializeFromShootComponent(UVRShootComponent* InShootComponent);

    // Bind these names to matching widgets in the WBP editor
    UPROPERTY(meta = (BindWidget))
    UTextBlock* FinalScoreText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* FinalAccuracyText;

    UPROPERTY(meta = (BindWidget))
    UButton* RetryButton;

    // Blueprint binds to this to know when to swap HUD -> End Screen
    UPROPERTY(BlueprintAssignable, Category = "VR End")
    FOnEndScreenReady OnEndScreenReady;

    // Blueprint binds to this to know when the player pressed Retry
    UPROPERTY(BlueprintAssignable, Category = "VR End")
    FOnRetryRequested OnRetryRequested;

protected:
    virtual void NativeConstruct() override;

private:
    UPROPERTY()
    UVRShootComponent* ShootComponent;

    UFUNCTION()
    void HandleGameOver();

    UFUNCTION()
    void HandleRetryClicked();
};
