// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"
#include "DrawDebugHelpers.h"
#include "Interfaces/Damageable.h"
#include "Engine/World.h"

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

	LineTrace();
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

void AWeapon::LineTrace()
{
	APawn* WeaponOwner = Cast<APawn>(GetOwner());
	const UWorld* World = GetWorld();
	if (!IsValid(WeaponOwner) || !IsValid(World)) return; 
	
	//Get Target Point
	FVector EyesViewPoint;
	FVector TargetPoint;
	FRotator CameraRotation;

	AController* OwnerController = WeaponOwner->GetController();
	if (!IsValid(OwnerController)) return;
	
	//Camera Location
	OwnerController->GetPlayerViewPoint(EyesViewPoint, CameraRotation);
	FVector Forward = CameraRotation.Vector();
	TargetPoint = EyesViewPoint + Forward * TraceDistance;
	
	// LineTrace Params
	FHitResult TargetResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(WeaponOwner);
	QueryParams.AddIgnoredActor(this);

	const bool bTarget = World->LineTraceSingleByChannel
	(
		TargetResult,
		EyesViewPoint,
		TargetPoint,
		ECollisionChannel::ECC_Visibility,
		QueryParams,
		FCollisionResponseParams::DefaultResponseParam
	);
	

	//Muzzle Point to Target Point
	FVector MuzzlePointLocation = MuzzlePoint->GetComponentLocation();
	FVector AimPoint = bTarget ? TargetResult.ImpactPoint : TargetPoint;

	//Debug
	DrawDebugCircle(World, AimPoint, 30.f, 32, FColor::Orange, false, 5.f);

	FVector ShootDirection = (AimPoint - MuzzlePointLocation).GetSafeNormal();
	AimPoint += (ShootDirection * 10.f);
	FHitResult HitResult;

	const bool bHit = World->LineTraceSingleByChannel
	(
		HitResult,
		MuzzlePointLocation,
		AimPoint,
		ECollisionChannel::ECC_Visibility,
		QueryParams,
		FCollisionResponseParams::DefaultResponseParam
	);

	IDamageable* Damageable = Cast<IDamageable>(HitResult.GetActor());
	FDamageInfo DamageInfo;
	DamageInfo.Damage = Damage;
	DamageInfo.Instigator = WeaponOwner;
	DamageInfo.DamageCauser = this;
	if (Damageable)
	{
		Damageable->Hit(DamageInfo);
	}

	/* Debug */
	DrawDebugLine
	(
		World,
		MuzzlePointLocation,
		(bHit ? HitResult.ImpactPoint : AimPoint),
		FColor::Green,
		false,
		5.f
	);
	DrawDebugCircle(World, (bHit ? HitResult.ImpactPoint : AimPoint), 15.f, 32, FColor::Green, false, 5.f);

	
}
