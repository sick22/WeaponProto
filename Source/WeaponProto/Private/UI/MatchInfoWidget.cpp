// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/MatchInfoWidget.h"
#include "Components/TextBlock.h"

void UMatchInfoWidget::OnRemainingEnemiesChanged(int32 Enemies)
{
	if (!IsValid(EnemiesText)) return;
	EnemiesText->SetText(FText::AsNumber(Enemies));
}

void UMatchInfoWidget::OnRemainingLivesChanged(int32 Lives)
{
	if (!IsValid(LivesText)) return;
	LivesText->SetText(FText::AsNumber(Lives));
}
