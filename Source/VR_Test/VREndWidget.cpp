#include "VREndWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "VRShootComponent.h"

void UVREndWidget::InitializeFromShootComponent(UVRShootComponent* InShootComponent)
{
    ShootComponent = InShootComponent;
    if (!ShootComponent) return;

    ShootComponent->OnGameOver.AddDynamic(this, &UVREndWidget::HandleGameOver);
}

void UVREndWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (RetryButton)
    {
        RetryButton->OnClicked.AddDynamic(this, &UVREndWidget::HandleRetryClicked);
    }
}

void UVREndWidget::HandleGameOver()
{
    if (!ShootComponent) return;

    if (FinalScoreText)
    {
        FinalScoreText->SetText(FText::AsNumber(ShootComponent->Score));
    }

    if (FinalAccuracyText)
    {
        FinalAccuracyText->SetText(FText::FromString(
            FString::Printf(TEXT("%.0f%%"), ShootComponent->GetAccuracy())));
    }

    OnEndScreenReady.Broadcast();
}

void UVREndWidget::HandleRetryClicked()
{
    OnRetryRequested.Broadcast();
}
