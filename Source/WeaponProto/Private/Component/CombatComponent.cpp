// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/CombatComponent.h"
#include "GameFramework/Character.h"
#include "EnhancedInputComponent.h"
#include "UI/WeaponWidget.h"
#include "Data/WeaponData.h"
#include "Weapon.h"

UCombatComponent::UCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}


void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	OwningCharacter = Cast<ACharacter>(GetOwner());
	if (OwningCharacter.IsValid())
	{
		SpawnInventory();
		SetupHUD();
	}
	
}

void UCombatComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	ClearHUD();
	for (AWeapon* Weapon : WeaponInventory)
	{
		if (!IsValid(Weapon)) continue;
		Weapon->Destroy();
	}
	WeaponInventory.Empty();
}

void UCombatComponent::SetupInputComponent(UEnhancedInputComponent* EnhancedInput)
{
	if (!IsValid(EnhancedInput)) return;
	EnhancedInput->BindAction(FireAction, ETriggerEvent::Started,this, &ThisClass::StartFire);
	EnhancedInput->BindAction(FireAction, ETriggerEvent::Completed,this, &ThisClass::StopFire);
	EnhancedInput->BindAction(ReloadAction, ETriggerEvent::Started, this, &ThisClass::Reload);
	EnhancedInput->BindAction(SwapAction, ETriggerEvent::Started, this, &ThisClass::WeaponSwap);
}

void UCombatComponent::StartFire()
{
	if (!CurrentWeapon.IsValid()) return;
	CurrentWeapon->StartFire();
}

void UCombatComponent::StopFire()
{
	if (!CurrentWeapon.IsValid()) return;
	CurrentWeapon->StopFire();
}

void UCombatComponent::Reload()
{
	if (!CurrentWeapon.IsValid()) return;
	CurrentWeapon->Reload();
}

void UCombatComponent::WeaponSwap()
{
	if (WeaponInventory.Num() <= 1) return;

	if (!CurrentWeapon.IsValid()) return;

	CurrentWeapon->WeaponSwap();
	WeaponNum = (WeaponNum + 1) % WeaponInventory.Num();

	UnbindWeaponDelegate();
	CurrentWeapon->SetActorHiddenInGame(true);
	Equip(WeaponNum);
	BindWeaponDelegate();
}

void UCombatComponent::BindWeaponDelegate()
{
	if (!IsValid(WeaponWidget) || !CurrentWeapon.IsValid()) return;

	CurrentWeapon->OnAmmoChanged.AddDynamic(WeaponWidget, &UWeaponWidget::OnAmmoChanged);
	CurrentWeapon->OnReload.AddDynamic(WeaponWidget, &UWeaponWidget::OnReloading);

	CurrentWeapon->BroadcastAmmoChanged();
	CurrentWeapon->BroadcastStateChanged();
}

void UCombatComponent::UnbindWeaponDelegate()
{
	if (IsValid(WeaponWidget) && CurrentWeapon.IsValid())
	{
		CurrentWeapon->OnAmmoChanged.RemoveDynamic(WeaponWidget, &UWeaponWidget::OnAmmoChanged);
		CurrentWeapon->OnReload.RemoveDynamic(WeaponWidget, &UWeaponWidget::OnReloading);
	}

}

AWeapon* UCombatComponent::SpawnWeapon() const
{
	if (UWorld* World = GetWorld(); IsValid(WeaponClass))
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = OwningCharacter.Get();
		SpawnParams.Instigator = OwningCharacter.Get();
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		
		return World->SpawnActor<AWeapon>(WeaponClass, SpawnParams);
	}
	return nullptr;
}

void UCombatComponent::SpawnInventory()
{
	for (UWeaponData* Data : WeaponDataList)
	{
		if (!IsValid(Data)) continue;
		AWeapon* Weapon = SpawnWeapon();
		if (!IsValid(Weapon)) continue;
		Weapon->SetActorHiddenInGame(true);
		Weapon->InitWeaponData(Data);
		WeaponInventory.AddUnique(Weapon);
		Weapon->AttachToComponent
		(
			OwningCharacter->GetMesh(),
			FAttachmentTransformRules::SnapToTargetNotIncludingScale,
			WeaponSocketName
		);
	}
	Equip(0);
}

void UCombatComponent::Equip(int32 index)
{
	if (!WeaponInventory.IsValidIndex(index)) return;
	CurrentWeapon = WeaponInventory[index];
	if (CurrentWeapon.IsValid())
	{
		CurrentWeapon->SetActorHiddenInGame(false);
	}
}

void UCombatComponent::SetupHUD()
{
	if (!CurrentWeapon.IsValid() || !IsValid(HUDWidgetClass) || !OwningCharacter->IsPlayerControlled()) return;

	WeaponWidget = CreateWidget<UWeaponWidget>(GetWorld(), HUDWidgetClass);
	if (IsValid(WeaponWidget)) 
	{
		WeaponWidget->AddToViewport();
		BindWeaponDelegate();
	}
}

void UCombatComponent::ClearHUD()
{
	if (IsValid(WeaponWidget))
	{
		WeaponWidget->RemoveFromParent();
		UnbindWeaponDelegate();
		WeaponWidget = nullptr;
	}
	CurrentWeapon.Reset();
}