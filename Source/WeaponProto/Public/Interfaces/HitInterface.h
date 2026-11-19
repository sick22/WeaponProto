// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "HitInterface.generated.h"

USTRUCT(BlueprintType)
struct FDamageInfo
{
	GENERATED_BODY()

public:

	float Damage = 0.f;
	UPROPERTY()
	TObjectPtr<AActor> DamageCauser;
	UPROPERTY()
	TObjectPtr<APawn> Instigator;

};

UINTERFACE(MinimalAPI)
class UHitInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class WEAPONPROTO_API IHitInterface
{
	GENERATED_BODY()

public:
	virtual void Hit(const FDamageInfo& DamageInfo) = 0;
};
