// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/CombatComponent.h"
#include "GameFramework/Character.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "HUD/WeaponWidget.h"
#include "Weapon.h"

UCombatComponent::UCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}


void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	if (OwningCharacter = Cast<ACharacter>(GetOwner()))
	{
		SpawnWeapon();
		SetupHUD();
	}
	
}

void UCombatComponent::SetupInputComponent(UEnhancedInputComponent* EnhancedInput)
{
	if (!IsValid(EnhancedInput)) return;
	EnhancedInput->BindAction(FireAction, ETriggerEvent::Started,this, &ThisClass::StartFire);
	EnhancedInput->BindAction(FireAction, ETriggerEvent::Completed,this, &ThisClass::StopFire);
	EnhancedInput->BindAction(ReloadAction, ETriggerEvent::Started, this, &ThisClass::Reload);
}

void UCombatComponent::StartFire()
{
	if (!IsValid(CurrentWeapon)) return;
	CurrentWeapon->StartFire();
}

void UCombatComponent::StopFire()
{
	if (!IsValid(CurrentWeapon)) return;
	CurrentWeapon->StopFire();
}

void UCombatComponent::Reload()
{
	if (!IsValid(CurrentWeapon)) return;
	CurrentWeapon->Reload();
}

void UCombatComponent::SpawnWeapon()
{
	if (UWorld* World = GetWorld())
	{
		if (IsValid(WeaponClass))
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = OwningCharacter.Get();
			SpawnParams.Instigator = OwningCharacter.Get();
			SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			CurrentWeapon = World->SpawnActor<AWeapon>(WeaponClass, SpawnParams);
			if (IsValid(CurrentWeapon))
			{
				CurrentWeapon->AttachToComponent
				(
					OwningCharacter->GetMesh(),
					FAttachmentTransformRules::SnapToTargetNotIncludingScale,
					WeaponSocketName
				);
			}
		}
	}
}

void UCombatComponent::SetupHUD()
{
	if (!IsValid(CurrentWeapon) || !IsValid(HUDWidgetClass)) return;

	WeaponWidget = CreateWidget<UWeaponWidget>(GetWorld(), HUDWidgetClass);
	if (IsValid(WeaponWidget)) 
	{
		WeaponWidget->AddToViewport();
		CurrentWeapon->OnAmmoChanged.AddDynamic(WeaponWidget, &UWeaponWidget::OnAmmoChanged);
		CurrentWeapon->OnReload.AddDynamic(WeaponWidget, &UWeaponWidget::OnReloading);

		CurrentWeapon->BroadcastAmmoChanged();
		CurrentWeapon->BroadcastStateChanged();
	}
}
