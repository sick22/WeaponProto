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

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WEAPONPROTO_API UCombatComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UCombatComponent();

	void SetupInputComponent(UEnhancedInputComponent* EnhancedInput);

protected:
	virtual void BeginPlay() override;

	void StartFire();

	void StopFire();

	void Reload();

	void Swap();

	UPROPERTY()
	TObjectPtr<ACharacter> OwningCharacter;

	UPROPERTY(EditDefaultsOnly, Category = "InputAction")
	TObjectPtr<UInputAction> FireAction;

	UPROPERTY(EditDefaultsOnly, Category = "InputAction")
	TObjectPtr<UInputAction> ReloadAction;

	UPROPERTY(EditDefaultsOnly, Category = "InputAction")
	TObjectPtr<UInputAction> SwapAction;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Weapon")
	TObjectPtr<AWeapon> CurrentWeapon;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "HUD")
	TObjectPtr<UWeaponWidget> WeaponWidget;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon")
	FName WeaponSocketName = FName(TEXT("hand_r"));

	void SetupHUD();
private:
	void SpawnWeapon();

	UPROPERTY(EditDefaultsOnly, Category = "Weapon")
	TSubclassOf<AWeapon> WeaponClass;

	UPROPERTY(EditDefaultsOnly, Category = "HUD")
	TSubclassOf<UWeaponWidget> HUDWidgetClass;

};
