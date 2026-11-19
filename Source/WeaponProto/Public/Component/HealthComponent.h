// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Interfaces/HitInterface.h"
#include "HealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FHealthChanged, float, MaxHealth, float, CurrentHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FDeath, const FDamageInfo&, DamageInfo);

UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WEAPONPROTO_API UHealthComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UHealthComponent();

	void OnHealthChanged(const FDamageInfo& DamageInfo);

	UPROPERTY(BlueprintAssignable)
	FHealthChanged HealthChanged;

	UPROPERTY(BlueprintAssignable)
	FDeath OnDeath;
protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Health")
	float MaxHealth = 100;

	UPROPERTY(VisibleAnywhere, Category = "Health")
	float CurrentHealth = 100;

	void Death(const FDamageInfo& DamageInfo);
};
