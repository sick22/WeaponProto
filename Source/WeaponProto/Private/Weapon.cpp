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

bool AWeapon::CanFire() const
{
	return IsValid(WeaponData) 
		&& WeaponState == EWeaponState::Unoccupied
		&& CurrentAmmo > 0;
}

bool AWeapon::CanReload() const
{
	return IsValid(WeaponData) 
		&& WeaponState != EWeaponState::Reloading
		&& ReserveAmmo > 0
		&& CurrentAmmo < WeaponData->MaxAmmo;
}

void AWeapon::StartFire()
{
	// 발사 가능한지 체크
	bContinueFire = true;
	if (CanFire()) 
	{
		UE_LOG(LogTemp, Warning, TEXT("StartFire"));

		WeaponState = EWeaponState::Firing;
		float CurrentTime = GetWorld()->GetTimeSeconds();
		float FirstDelay = FMath::Max(LastFireTime + WeaponData->FireRate - CurrentTime, 0.f);
		GetWorldTimerManager().SetTimer
		(
			FireTimerHandle, 
			this, 
			&ThisClass::Fire, 
			WeaponData->FireRate, 
			true,
			FirstDelay
		);
	}
	else if (CurrentAmmo <= 0 && CanReload())
	{
		Reload();
	}
}
void AWeapon::Fire()
{
	if (!CanFire() && WeaponState != EWeaponState::Firing)
	{
		PauseFire();
		return;
	}
	UE_LOG(LogTemp, Warning, TEXT("Fire"));

	LastFireTime = GetWorld()->GetTimeSeconds();
	--CurrentAmmo;
	OnAmmoChanged.Broadcast(CurrentAmmo, ReserveAmmo);
	LineTrace();

	if(CurrentAmmo <= 0)
	{
		if (CanReload())
		{
			Reload();
		}
		else
		{
			StopFire();
		}
	}
}

void AWeapon::PauseFire()
{
	GetWorldTimerManager().ClearTimer(FireTimerHandle);
	if (WeaponState == EWeaponState::Firing)
	{
		UE_LOG(LogTemp, Warning, TEXT("Pause"));

		WeaponState = EWeaponState::Unoccupied;
	}

}

void AWeapon::StopFire()
{
	// Fire 강제 종료 
	UE_LOG(LogTemp, Warning, TEXT("Stop"));

	bContinueFire = false;
	PauseFire();

}

void AWeapon::Reload()
{
	if(CanReload())
	{

		PauseFire();
		UE_LOG(LogTemp, Warning, TEXT("Reload"));
		WeaponState = EWeaponState::Reloading;
		OnReload.Broadcast(WeaponState);
		GetWorldTimerManager().SetTimer(ReloadTimerHandle, this, &ThisClass::FinishReload, WeaponData->ReloadTime, false);
	}
}

void AWeapon::FinishReload()
{
	if (WeaponState != EWeaponState::Reloading) return;
	int32 TempAmmo = WeaponData->MaxAmmo - CurrentAmmo;
	UE_LOG(LogTemp, Warning, TEXT("Finished Reload1"));

	CurrentAmmo += FMath::Min(TempAmmo, ReserveAmmo);
	ReserveAmmo -= FMath::Min(TempAmmo, ReserveAmmo);
	OnAmmoChanged.Broadcast(CurrentAmmo, ReserveAmmo);

	WeaponState = EWeaponState::Unoccupied;
	UE_LOG(LogTemp, Warning, TEXT("Reload2"));

	OnReload.Broadcast(WeaponState);
	if (bContinueFire)
	{
		StartFire();
	}
}

void AWeapon::WeaponSwap()
{
	StopFire();
	GetWorldTimerManager().ClearTimer(ReloadTimerHandle);
	WeaponState = EWeaponState::Unoccupied;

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
	if (!IsValid(MuzzlePoint)) return;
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

	if (bHit)
	{
		IHitInterface* HitInterface = Cast<IHitInterface>(HitResult.GetActor());
		FDamageInfo DamageInfo;
		DamageInfo.Damage = WeaponData->Damage;
		DamageInfo.Instigator = WeaponOwner;
		DamageInfo.DamageCauser = this;
		DamageInfo.EventLocation = WeaponOwner->GetActorLocation();
		DamageInfo.HitLocation = HitResult.ImpactPoint;
		DamageInfo.Victim = HitResult.GetActor();
		if (HitInterface)
		{
			HitInterface->Hit(DamageInfo);
		}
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
