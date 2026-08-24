#include "VRStartWidget.h"
#include "Components/Button.h"

void UVRStartWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (StartButton)
    {
        StartButton->OnClicked.AddDynamic(this, &UVRStartWidget::HandleStartClicked);
    }
}

void UVRStartWidget::HandleStartClicked()
{
    OnStartRequested.Broadcast();
}
