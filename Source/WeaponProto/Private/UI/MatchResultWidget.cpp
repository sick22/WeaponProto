// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/MatchResultWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"

void UMatchResultWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (!IsValid(ResultButton)) return;
	ResultButton->OnClicked.AddDynamic(this, &ThisClass::OnButtonClicked);
}

void UMatchResultWidget::OnMatchResult(EMatchState MatchState)
{
	if (!IsValid(ResultText)) return;
	if (MatchState == EMatchState::Victory)
	{
		ResultText->SetText(INVTEXT("Victory"));

	}
	else if (MatchState == EMatchState::Defeat)
	{
		ResultText->SetText(INVTEXT("Defeat"));

	}
}

void UMatchResultWidget::OnButtonClicked()
{
	OnRestartClicked.Broadcast();
}