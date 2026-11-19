// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/WeaponWidget.h"
#include "Components/TextBlock.h"
#include "Components/SlateWrapperTypes.h"


void UWeaponWidget::OnAmmoChanged(int32 CurrentAmmo, int32 ReserveAmmo)
{
	if (!IsValid(CurrentAmmoText) || !IsValid(ReserveAmmoText)) return;
	CurrentAmmoText->SetText(FText::AsNumber(CurrentAmmo));
	ReserveAmmoText->SetText(FText::AsNumber(ReserveAmmo));
}

void UWeaponWidget::OnReloading(EWeaponState WeaponState)
{
	if (!IsValid(ReloadingText)) return;
	(WeaponState == EWeaponState::Reloading) 
	? ReloadingText->SetVisibility(ESlateVisibility::HitTestInvisible) 
	: ReloadingText->SetVisibility(ESlateVisibility::Collapsed);
}