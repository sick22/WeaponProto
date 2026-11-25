// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CombatComponent.generated.h"

class AWeapon;
class ACharacter;
class UEnhancedInputComponent;
class UInputAction;
class UWeaponWidget;
class UWeaponData;

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WEAPONPROTO_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UCombatComponent();

	void SetupInputComponent(UEnhancedInputComponent* EnhancedInput);

	void StartFire();
	void StopFire();
	void Reload();

protected:

	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	void WeaponSwap();

	void BindWeaponDelegate();

	void UnbindWeaponDelegate();

	UPROPERTY(EditDefaultsOnly, Category = "Weapon|Data")
	TArray<TObjectPtr<UWeaponData>> WeaponDataList;

	UPROPERTY(VisibleInstanceOnly)
	TArray<TObjectPtr<AWeapon>> WeaponInventory;

	UPROPERTY()
	TWeakObjectPtr<ACharacter> OwningCharacter;

	UPROPERTY(EditDefaultsOnly, Category = "InputAction")
	TObjectPtr<UInputAction> FireAction;

	UPROPERTY(EditDefaultsOnly, Category = "InputAction")
	TObjectPtr<UInputAction> ReloadAction;

	UPROPERTY(EditDefaultsOnly, Category = "InputAction")
	TObjectPtr<UInputAction> SwapAction;

	UPROPERTY(VisibleInstanceOnly, Category = "Weapon")
	TWeakObjectPtr<AWeapon> CurrentWeapon;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "HUD")
	TObjectPtr<UWeaponWidget> WeaponWidget;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	FName WeaponSocketName = FName(TEXT("hand_r"));

	void SetupHUD();
	void ClearHUD();
private:
	AWeapon* SpawnWeapon() const;

	void SpawnInventory();

	void Equip(int32 Index);

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TSubclassOf<AWeapon> WeaponClass;

	UPROPERTY(EditDefaultsOnly, Category = "HUD")
	TSubclassOf<UWeaponWidget> HUDWidgetClass;

	UPROPERTY()
	int32 WeaponNum = 0;
};
