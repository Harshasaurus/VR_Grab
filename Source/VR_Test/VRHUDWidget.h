#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VRHUDWidget.generated.h"

class UTextBlock;
class UVRShootComponent;

UCLASS()
class VR_TEST_API UVRHUDWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    // Call this once after creating the widget, passing the Pawn's shoot component
    UFUNCTION(BlueprintCallable, Category = "VR HUD")
    void InitializeFromShootComponent(UVRShootComponent* InShootComponent);

    // Bind these names to matching TextBlocks in the WBP editor
    UPROPERTY(meta = (BindWidget))
    UTextBlock* ScoreText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* TimeText;

    UPROPERTY(meta = (BindWidget))
    UTextBlock* AccuracyText;

    // Optional  shown/hidden via Blueprint on game over if you add it
    UPROPERTY(meta = (BindWidgetOptional))
    UTextBlock* GameOverText;

protected:
    virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

private:
    UPROPERTY()
    UVRShootComponent* ShootComponent;

    UFUNCTION()
    void HandleScoreChanged(int32 NewScore);

    UFUNCTION()
    void HandleGameOver();
};
