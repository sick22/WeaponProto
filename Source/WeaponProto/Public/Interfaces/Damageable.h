// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "Damageable.generated.h"

USTRUCT(BlueprintType)
struct FDamageInfo
{
	GENERATED_BODY()

	float Damage;
	AActor* DamageCauser;
	APawn* Instigator;

};

UINTERFACE(MinimalAPI)
class UDamageable : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class WEAPONPROTO_API IDamageable
{
	GENERATED_BODY()

public:
	virtual void Hit(const FDamageInfo& DamageInfo) = 0;
};
