// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/MatchInfoWidget.h"
#include "Components/TextBlock.h"

void UMatchInfoWidget::OnRemainingEnemiesChanged(int32 DeadEnemies, int32 MaxEnemies)
{
	if (IsValid(EnemiesText))
	{
		EnemiesText->SetText(FText::AsNumber(DeadEnemies));
	}
	if (IsValid(MaxEnemiesText))
	{
		MaxEnemiesText->SetText(FText::AsNumber(MaxEnemies));
	}
}

void UMatchInfoWidget::OnWaveChanged(int32 CurrentWave, int32 MaxWave)
{
	if (IsValid(CurrentWaveText))
	{
		CurrentWaveText->SetText(FText::AsNumber(CurrentWave));
	}
	if (IsValid(MaxWaveText))
	{
		MaxWaveText->SetText(FText::AsNumber(MaxWave));
	}
}

void UMatchInfoWidget::OnRemainingLivesChanged(int32 Lives)
{
	if (!IsValid(LivesText)) return;
	LivesText->SetText(FText::AsNumber(Lives));
}
