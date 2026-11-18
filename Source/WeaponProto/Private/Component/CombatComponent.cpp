// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/CombatComponent.h"
#include "GameFramework/Character.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "Weapon.h"

UCombatComponent::UCombatComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}


void UCombatComponent::BeginPlay()
{
	Super::BeginPlay();

	OwningCharacter = Cast<ACharacter>(GetOwner());
	if (OwningCharacter)
	{
		SpawnWeapon();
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
	UE_LOG(LogTemp, Warning, TEXT("Start Fire"));
	if (!IsValid(CurrentWeapon)) return;
	CurrentWeapon->StartFire();
}

void UCombatComponent::StopFire()
{
	UE_LOG(LogTemp, Warning, TEXT("Stop Fire"));
	CurrentWeapon->StopFire();
}

void UCombatComponent::Reload()
{
	UE_LOG(LogTemp, Warning, TEXT("Reloading"));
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