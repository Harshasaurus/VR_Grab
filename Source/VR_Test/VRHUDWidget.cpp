#include "VRHUDWidget.h"
#include "Components/TextBlock.h"
#include "VRShootComponent.h"

void UVRHUDWidget::InitializeFromShootComponent(UVRShootComponent* InShootComponent)
{
    ShootComponent = InShootComponent;
    if (!ShootComponent) return;

    ShootComponent->OnScoreChanged.AddDynamic(this, &UVRHUDWidget::HandleScoreChanged);
    ShootComponent->OnGameOver.AddDynamic(this, &UVRHUDWidget::HandleGameOver);

    // Initialize display immediately
    HandleScoreChanged(ShootComponent->Score);

    if (GameOverText)
    {
        GameOverText->SetText(FText::GetEmpty());
    }
}

void UVRHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
    Super::NativeTick(MyGeometry, InDeltaTime);

    if (!ShootComponent) return;

    if (TimeText)
    {
        int32 SecondsLeft = FMath::Max(0, FMath::CeilToInt(ShootComponent->TimeRemaining));
        TimeText->SetText(FText::AsNumber(SecondsLeft));
    }

    if (AccuracyText)
    {
        float Accuracy = ShootComponent->GetAccuracy();
        AccuracyText->SetText(FText::FromString(
            FString::Printf(TEXT("%.0f%%"), Accuracy)));
    }
}

void UVRHUDWidget::HandleScoreChanged(int32 NewScore)
{
    if (ScoreText)
    {
        ScoreText->SetText(FText::AsNumber(NewScore));
    }
}

void UVRHUDWidget::HandleGameOver()
{
    if (GameOverText)
    {
        GameOverText->SetText(FText::FromString(TEXT("GAME OVER")));
    }
}
