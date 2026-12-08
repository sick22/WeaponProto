// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Interfaces/GameRulesInterface.h"
#include "WeaponProtoGameMode.generated.h"

UCLASS(abstract)
class AWeaponProtoGameMode : public AGameModeBase, public IGameRulesInterface
{
	GENERATED_BODY()

public:
	
	/** Constructor */
	AWeaponProtoGameMode();

	virtual void OnPlayerDied(AController* TargetController, const FDamageInfo& DamageInfo) override;

	void Respawn(AController* TargetController);

protected:

	UPROPERTY(EditDefaultsOnly)
	float RespawnDelay = 3.f;

	FTimerHandle RespawnTimerHandle;
};



