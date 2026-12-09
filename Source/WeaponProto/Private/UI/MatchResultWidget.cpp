// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/MatchResultWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"

void UMatchResultWidget::OnMatchResult(EMatchState MatchState)
{
	if (!IsValid(ResultText)) return;
	if (MatchState == EMatchState::Victory)
	{
		ResultText->SetText(FText::INVTEXT("Victory"));

	}
	else if (MatchState == EMatchState::Defeat)
	{
		ResultText->SetText(FText::INVTEXT("Defeat"));

	}
}
