#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VRStartWidget.generated.h"

class UButton;

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnStartRequested);

UCLASS()
class VR_TEST_API UVRStartWidget : public UUserWidget
{
    GENERATED_BODY()

public:
    // Bind this name to a Button in the WBP editor
    UPROPERTY(meta = (BindWidget))
    UButton* StartButton;

    // Blueprint binds to this to know when the player pressed Start
    UPROPERTY(BlueprintAssignable, Category = "VR Start")
    FOnStartRequested OnStartRequested;

protected:
    virtual void NativeConstruct() override;

private:
    UFUNCTION()
    void HandleStartClicked();
};
