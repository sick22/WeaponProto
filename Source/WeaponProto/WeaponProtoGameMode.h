// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Interfaces/GameRulesInterface.h"
#include "WeaponProtoGameMode.generated.h"

class AWeaponProtoGameState;

UCLASS(abstract)
class AWeaponProtoGameMode : public AGameModeBase, public IGameRulesInterface
{
	GENERATED_BODY()

public:
	
	/** Constructor */
	AWeaponProtoGameMode();

	virtual void OnPlayerDied(AController* TargetController, const FDamageInfo& DamageInfo) override;
	virtual void OnEnemySpawned() override;
	virtual void OnEnemyDied() override;

	void Respawn(AController* TargetController);

protected:

	virtual void InitGameState() override;

	UPROPERTY(EditDefaultsOnly)
	float RespawnDelay = 3.f;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	int32 RemainingLives = 3;

	UPROPERTY()
	TWeakObjectPtr<AWeaponProtoGameState> ProtoGameState;

	FTimerHandle RespawnTimerHandle;
};



