// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponTypes.h"
#include "Weapon.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FAmmoChanged, int32, CurrentAmmo, int32, ReserveAmmo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAmmoReload, EWeaponState, WeaponState);

struct FTimerHandle;
class UWeaponData;

UCLASS()
class WEAPONPROTO_API AWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	AWeapon();

	void StartFire();
	void StopFire();
	void Reload();
	void WeaponSwap();
	void InitWeaponData(UWeaponData* InData);
	//Delegate
	UPROPERTY(BlueprintAssignable)
	FAmmoChanged OnAmmoChanged;
	
	UPROPERTY(BlueprintAssignable)
	FAmmoReload OnReload;

	FORCEINLINE void BroadcastAmmoChanged() const { OnAmmoChanged.Broadcast(CurrentAmmo, ReserveAmmo); }
	FORCEINLINE void BroadcastStateChanged() const { OnReload.Broadcast(WeaponState); }

protected:
	virtual void BeginPlay() override;
	void Fire();
	void PauseFire();
	void FinishReload();
	bool CanFire() const;
	bool CanReload() const;
	void LineTrace();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> WeaponRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> WeaponMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> MuzzlePoint;

	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Data")
	TObjectPtr<UWeaponData> WeaponData;

	/*Fire & Reload*/
	UPROPERTY(VisibleAnywhere, Category = "Weapon|State")
	EWeaponState WeaponState = EWeaponState::Unoccupied;

	UPROPERTY(VisibleInstanceOnly, Category = "Weapon|Stats")
	int32 ReserveAmmo = 100;

	UPROPERTY(VisibleInstanceOnly)
	int32 CurrentAmmo = 0;

	float LastFireTime = -FLT_MAX;

	bool bContinueFire = false;

	FTimerHandle FireTimerHandle;
	FTimerHandle ReloadTimerHandle;
};
