// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Interfaces/GameRulesInterface.h"
#include "WeaponProtoGameMode.generated.h"

class AWeaponProtoGameState;
class UWaveData;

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
	virtual void StartPlay() override;
	void StartNextWave();
	void WaveClear();
	void ScheduleRespawn(AController* TargetController);

	UPROPERTY(EditDefaultsOnly)
	float RespawnDelay = 3.f;

	UPROPERTY(EditDefaultsOnly, Category = "Stats")
	int32 MaxLives = 3;

	int32 CurrentWaveIndex = INDEX_NONE;
	int32 MaxEnemies = 0;

	UPROPERTY()
	TWeakObjectPtr<AWeaponProtoGameState> ProtoGameState;

	UPROPERTY(EditDefaultsOnly, Category = "DataAsset")
	TObjectPtr<UWaveData> WaveDataAsset;

	FTimerHandle RespawnTimerHandle;
	FTimerHandle WaveDelayTimerHandle;
	bool IsMatchInProgress() const;
};



