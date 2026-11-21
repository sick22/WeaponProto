// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HealthWidget.generated.h"

class UProgressBar;


UCLASS()
class WEAPONPROTO_API UHealthWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:

	UFUNCTION()
	void OnHealthChanged(float MaxHealth, float CurrentHealth);

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> ProgressBar;
};
