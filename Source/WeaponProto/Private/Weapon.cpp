// Fill out your copyright notice in the Description page of Project Settings.


#include "Weapon.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "TimerManager.h"
#include "DrawDebugHelpers.h"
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
	UWorld* World = GetWorld();
	if (!IsValid(WeaponOwner) && !IsValid(World)) return; 
	

	//Get Target Point
	FVector EyesViewPoint;
	FVector TargetPoint;
	FRotator CameraRotation;
	WeaponOwner->GetController()->GetPlayerViewPoint(EyesViewPoint, CameraRotation);
	FVector Forward = CameraRotation.Vector();
	TargetPoint = EyesViewPoint + Forward * TraceDistance;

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
	FRotator MuzzlePointRotation = MuzzlePoint->GetComponentRotation();
	FVector MuzzleDirection = UKismetMathLibrary::GetForwardVector(MuzzlePointRotation);
	FVector End = TargetResult.ImpactPoint + MuzzleDirection * 1.1f;
	FHitResult HitResult;

	if (!bTarget)
	{
		End = TargetPoint;
	}

	const bool bHit = World->LineTraceSingleByChannel
	(
		HitResult,
		MuzzlePointLocation,
		End,
		ECollisionChannel::ECC_Visibility,
		QueryParams,
		FCollisionResponseParams::DefaultResponseParam
	);

	if (bHit)
	{
		DrawDebugLine
		(
			World,
			MuzzlePointLocation,
			(bHit ? HitResult.ImpactPoint : End),
			FColor::Green,
			true,
			5.f
		);
	}
}
