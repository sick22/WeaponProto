// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "Data/WaveData"
#include "WaveSubsystem.generated.h"

/**
 * 
 */
class AEnemySpawnPoint;
class AEnemy;
struct FWaveInfo;

UCLASS()
class WEAPONPROTO_API UWaveSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	//Subsystem
	virtual bool DoesSupportWorldType(const EWorldType::Type WorldType) const override;
	//LifeTime
	virtual void Deinitialize() override;
	//Wave & Spawn
	void SpawnEnemy();
	void NextWave(const FWaveInfo& InWaveInfo);
	//SpanwPoint
	void RegisterSpawnPoint(AEnemySpawnPoint* InSpawnPoint);
	void DeregisterSpawnPoint(AEnemySpawnPoint* InSpawnPoint);
	const AEnemySpawnPoint* RandomSpawnPoint();

private:
	UPROPERTY()
	FWaveInfo WaveInfo;
	int32 EnemyCountToSpawn = 0;
	TArray<TWeakObjectPtr<AEnemySpawnPoint>> EnemySpawnPoints;
	FTimerHandle SpawnTimerHandle;
};
