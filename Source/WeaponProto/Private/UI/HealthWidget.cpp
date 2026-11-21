// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/HealthWidget.h"
#include "Components/ProgressBar.h"

void UHealthWidget::OnHealthChanged(float MaxHealth, float CurrentHealth)
{
	if (!IsValid(ProgressBar) || MaxHealth <= 0.f) return;
	float Percent = FMath::Clamp (CurrentHealth / MaxHealth , 0.f, 1.f);
	ProgressBar->SetPercent(Percent);
}
