// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "WeaponProtoTypes.h"
#include "GameRulesInterface.generated.h"

// This class does not need to be modified.
UINTERFACE(MinimalAPI)
class UGameRulesInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class WEAPONPROTO_API IGameRulesInterface
{
	GENERATED_BODY()

public:

	virtual void OnPlayerDied(AController* TargetController ,const FDamageInfo& DamageInfo) = 0;
	virtual void OnEnemyDied() = 0;
	virtual void OnEnemySpawned() = 0;
};
