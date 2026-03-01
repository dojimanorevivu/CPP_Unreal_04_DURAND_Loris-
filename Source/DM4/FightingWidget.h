
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "FightingWidget.generated.h"

UCLASS()
class DM4_API UFightingWidget : public UUserWidget
{
    GENERATED_BODY()

public:

    virtual void NativeConstruct() override;

    UFUNCTION(BlueprintCallable)
    void SetText(const FString& Text);

    UFUNCTION(BlueprintCallable)
    void SetHealth(float HealthRatio);

protected:

    UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
    UTextBlock* InteractionText;

    UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
    UProgressBar* HealthProgressBar;
};
