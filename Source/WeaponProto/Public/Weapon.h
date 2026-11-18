// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WeaponTypes.h"
#include "Weapon.generated.h"

struct FTimerHandle;

UCLASS()
class WEAPONPROTO_API AWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	AWeapon();

	void StartFire();
	void StopFire();
	void Reload();

protected:
	virtual void BeginPlay() override;
	void Fire();
	void FinishReload();
	void LineTrace();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> WeaponRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> WeaponMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> MuzzlePoint;

	/*Fire & Reload*/
	UPROPERTY(VisibleAnywhere, Category = "Weapon|State")
	EWeaponState WeaponState = EWeaponState::Unoccupied;

	UPROPERTY(EditAnywhere, Category = "Weapon|Stats")
	int32 MaxAmmo = 20;

	UPROPERTY(EditAnywhere, Category = "Weapon|Stats")
	int32 ReserveAmmo = 100;

	UPROPERTY(EditAnywhere, Category = "Weapon|Stats")
	float FireRate = 0.2f;

	UPROPERTY(EditAnywhere, Category = "Weapon|Stats")
	float ReloadTime = 1.f;

	UPROPERTY(EditAnywhere, Category = "Weapon|Stats")
	float Damage = 30.f;

	UPROPERTY(VisibleInstanceOnly)
	int32 CurrentAmmo = 0;

	FTimerHandle FireTimerHandle;

	FTimerHandle ReloadTimerHandle;

	/*LineTrace*/
	UPROPERTY(EditAnywhere, Category = "Weapon|Stats")
	float TraceDistance = 5000.f;
};
