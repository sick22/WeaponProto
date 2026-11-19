// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"
#include "DrawDebugHelpers.h"
#include "Interfaces/HitInterface.h"
#include "Engine/World.h"
#include "Data/WeaponData.h"

AWeapon::AWeapon()
{
	PrimaryActorTick.bCanEverTick = false;

	WeaponRoot = CreateDefaultSubobject<USceneComponent>(TEXT("WeaponRoot"));
	SetRootComponent(WeaponRoot);

	WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WeaponMesh"));
	WeaponMesh->SetupAttachment(WeaponRoot);
	MuzzlePoint = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzlePoint"));
	MuzzlePoint->SetupAttachment(WeaponMesh);

	WeaponMesh->SetSimulatePhysics(false);
	WeaponMesh->SetGenerateOverlapEvents(false);
	WeaponMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();
	
}

void AWeapon::InitWeaponData(UWeaponData* InData)
{
	if (!IsValid(InData)) return;
	WeaponData = InData;
	if (IsValid(WeaponData))
	{
		CurrentAmmo = WeaponData->MaxAmmo;
		ReserveAmmo = WeaponData->ReserveAmmo;
	}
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
	OnAmmoChanged.Broadcast(CurrentAmmo, ReserveAmmo);

	LineTrace();
	if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(
				-1, 1.f, FColor::Blue, 
				FString::Printf(TEXT("Fire %d"), CurrentAmmo)
			);
		}

	GetWorldTimerManager().SetTimer(FireTimerHandle, this, &ThisClass::Fire, WeaponData->FireRate, false);	
}

void AWeapon::StopFire()
{
	// Fire 강제 종료 
	if (WeaponState == EWeaponState::Reloading) return;

	WeaponState = EWeaponState::Unoccupied;
}

void AWeapon::Reload()
{
	if (ReserveAmmo > 0 && WeaponState != EWeaponState::Reloading && CurrentAmmo != WeaponData->MaxAmmo)
	{
		StopFire();
		WeaponState = EWeaponState::Reloading;
		OnReload.Broadcast(WeaponState);
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage
			(
				-1, 2.f, FColor::Red,
				TEXT("Reloading")
			);
		}
		GetWorldTimerManager().SetTimer(ReloadTimerHandle, this, &ThisClass::FinishReload, WeaponData->ReloadTime, false);
	}
}

void AWeapon::WeaponSwap()
{
	WeaponState = EWeaponState::Unoccupied;
	GetWorldTimerManager().ClearTimer(ReloadTimerHandle);
}

void AWeapon::FinishReload()
{
	if (WeaponState != EWeaponState::Reloading) return;
	int32 TempAmmo = WeaponData->MaxAmmo - CurrentAmmo;

	CurrentAmmo += FMath::Min(TempAmmo, ReserveAmmo);
	ReserveAmmo -= FMath::Min(TempAmmo, ReserveAmmo);
	OnAmmoChanged.Broadcast(CurrentAmmo, ReserveAmmo);

	WeaponState = EWeaponState::Unoccupied;
	OnReload.Broadcast(WeaponState);
}

void AWeapon::LineTrace()
{
	APawn* WeaponOwner = Cast<APawn>(GetOwner());
	const UWorld* World = GetWorld();
	if (!IsValid(WeaponOwner) || !IsValid(World)) return; 
	
	//Get Target Point
	FVector EyesViewPoint;
	FVector AimPoint;
	FRotator CameraRotation;

	AController* OwnerController = WeaponOwner->GetController();
	if (!IsValid(OwnerController)) return;
	
	//Camera Location
	OwnerController->GetPlayerViewPoint(EyesViewPoint, CameraRotation);
	FVector Forward = CameraRotation.Vector();
	AimPoint = EyesViewPoint + Forward * WeaponData->TraceDistance;
	
	// LineTrace Params
	FHitResult AimResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(WeaponOwner);
	QueryParams.AddIgnoredActor(this);

	const bool bTarget = World->LineTraceSingleByChannel
	(
		AimResult,
		EyesViewPoint,
		AimPoint,
		ECollisionChannel::ECC_Visibility,
		QueryParams,
		FCollisionResponseParams::DefaultResponseParam
	);
	

	//Muzzle Point to Target Point
	FVector MuzzlePointLocation = MuzzlePoint->GetComponentLocation();
	FVector HitPoint = bTarget ? AimResult.ImpactPoint : AimPoint;

	//Debug
	DrawDebugCircle(World, HitPoint, 30.f, 32, FColor::Orange, false, 5.f);

	FVector ShootDirection = (HitPoint - MuzzlePointLocation).GetSafeNormal();
	HitPoint += (ShootDirection * 10.f);
	FHitResult HitResult;

	const bool bHit = World->LineTraceSingleByChannel
	(
		HitResult,
		MuzzlePointLocation,
		HitPoint,
		ECollisionChannel::ECC_Visibility,
		QueryParams,
		FCollisionResponseParams::DefaultResponseParam
	);

	IHitInterface* HitInterface = Cast<IHitInterface>(HitResult.GetActor());
	FDamageInfo DamageInfo;
	DamageInfo.Damage = WeaponData->Damage;
	DamageInfo.Instigator = WeaponOwner;
	DamageInfo.DamageCauser = this;
	if (HitInterface)
	{
		HitInterface->Hit(DamageInfo);
	}

	/* Debug */
	DrawDebugLine
	(
		World,
		MuzzlePointLocation,
		(bHit ? HitResult.ImpactPoint : HitPoint),
		FColor::Green,
		false,
		5.f
	);
	DrawDebugCircle(World, (bHit ? HitResult.ImpactPoint : HitPoint), 15.f, 32, FColor::Green, false, 5.f);

	
}
