// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WeaponProtoTypes.h"
#include "HitInterface.generated.h"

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
