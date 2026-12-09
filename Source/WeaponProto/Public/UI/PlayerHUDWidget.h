// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "PlayerHUDWidget.generated.h"

class UWeaponWidget;
class UHealthWidget;
class UMatchInfoWidget;

UCLASS()
class WEAPONPROTO_API UPlayerHUDWidget : public UUserWidget
{
	GENERATED_BODY()
	
public: 
	FORCEINLINE UWeaponWidget* GetWeaponWidget() const { return WeaponWidget; }
	FORCEINLINE UHealthWidget* GetHealthWidget() const { return HealthWidget; }
	FORCEINLINE UMatchInfoWidget* GetMatchInfoWidget() const { return MatchInfoWidget; }

protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWeaponWidget> WeaponWidget;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHealthWidget> HealthWidget;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UMatchInfoWidget> MatchInfoWidget;

};
