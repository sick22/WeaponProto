// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WeaponProtoTypes.h"
#include "MatchResultWidget.generated.h"

class UTextBlock;
class UButton;

UCLASS()
class WEAPONPROTO_API UMatchResultWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION()
	void OnMatchResult(EMatchState MatchState);

protected:

	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UTextBlock> ResultText;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UButton> ResultButton;
};
