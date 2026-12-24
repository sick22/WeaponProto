// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "MatchInfoWidget.generated.h"

class UTextBlock;

UCLASS()
class WEAPONPROTO_API UMatchInfoWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION()
	void OnRemainingEnemiesChanged(int32 DeadEnemies, int32 MaxEnemies);

	UFUNCTION()
	void OnWaveChanged(int32 CurrentWave, int32 MaxWave);

	UFUNCTION()
	void OnRemainingLivesChanged(int32 Lives);

protected:

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UTextBlock> EnemiesText;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UTextBlock> MaxEnemiesText;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UTextBlock> MaxWaveText;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UTextBlock> CurrentWaveText;

	UPROPERTY(BlueprintReadWrite, meta = (BindWidget))
	TObjectPtr<UTextBlock> LivesText;

};
