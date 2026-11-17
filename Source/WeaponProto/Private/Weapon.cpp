// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"

AWeapon::AWeapon()
{
	PrimaryActorTick.bCanEverTick = false;

	WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	SetRootComponent(WeaponMesh);
	MuzzlePoint = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzlePoint"));
	MuzzlePoint->SetupAttachment(WeaponMesh);

	WeaponMesh->SetSimulatePhysics(false);
	WeaponMesh->SetGenerateOverlapEvents(false);
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();
	
	CurrentAmmo = MaxAmmo;

}



void AWeapon::StartFire()
{
	// 발사 가능한지 체크
	if (WeaponState == EWeaponState::Unoccupied)
	{
		WeaponState = EWeaponState::Firing;


		if (!GetWorldTimerManager().IsTimerActive(FireTimerHandle))
		{
			Fire();
		}
	}
}
void AWeapon::Fire()
{
	// 발사 (FTimer)
	if (CurrentAmmo <= 0 || WeaponState != EWeaponState::Firing) {
		StopFire();
		return;
	}
	CurrentAmmo -= 1;

	if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				-1, 1.f, FColor::Blue, 
				FString::Printf(TEXT("Fire %d"), CurrentAmmo)
			);
		}

	GetWorldTimerManager().SetTimer(FireTimerHandle, this, &ThisClass::Fire, FireRate, false);	
}

void AWeapon::StopFire()
{
	// Fire 강제 종료 
	if (WeaponState == EWeaponState::Reloading) return;

	WeaponState = EWeaponState::Unoccupied;
}

void AWeapon::Reload()
{
	if (ReserveAmmo > 0 && WeaponState != EWeaponState::Reloading && CurrentAmmo != MaxAmmo)
	{
		StopFire();
		WeaponState = EWeaponState::Reloading;
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage
			(
				-1, 2.f, FColor::Red,
				TEXT("Reloading")
			);
		}
		GetWorldTimerManager().SetTimer(ReloadTimerHandle, this, &ThisClass::FinishReload, ReloadTime, false);
	}
}

void AWeapon::FinishReload()
{
	int32 TempAmmo = MaxAmmo - CurrentAmmo;
	if (ReserveAmmo < TempAmmo)
	{
		CurrentAmmo += ReserveAmmo;
		ReserveAmmo = 0;
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage
			(
				-1, 2.f, FColor::Red,
				FString::Printf(TEXT("Last Reloading %d : %d"), CurrentAmmo, ReserveAmmo)
			);
		}
	}
	else
	{
		CurrentAmmo += TempAmmo;
		ReserveAmmo -= TempAmmo;
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage
			(
				-1, 2.f, FColor::Orange, 
				FString::Printf(TEXT("Reloading %d : %d"),CurrentAmmo, ReserveAmmo)
			);
		}
	}
	WeaponState = EWeaponState::Unoccupied;
}