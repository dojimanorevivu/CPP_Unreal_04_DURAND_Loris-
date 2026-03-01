// Fill out your copyright notice in the Description page of Project Settings.

#include "FightingWidget.h"

void UFightingWidget::NativeConstruct()
{
    Super::NativeConstruct();
}

void UFightingWidget::SetText(const FString& Text)
{
    if (Text != InteractionText->Text.ToString())
    {
        InteractionText->SetText(FText::FromString(Text));
    }
}

void UFightingWidget::SetHealth(float HealthRatio)
{
    if (HealthProgressBar)
    {
        HealthProgressBar->SetPercent(FMath::Clamp(HealthRatio, 0.0f, 1.0f));
    }
}
