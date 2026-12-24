// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "WaveData.generated.h"

/**
 * 
 */
class AEnemy;

USTRUCT(BlueprintType)
struct FWaveInfo
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Wave")
	TSubclassOf<AEnemy> EnemyClass = nullptr;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Wave", meta = (ClampMin = "1"))
	int32 EnemyCount = 5;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Wave", meta = (ClampMin = "0.1"))
	float SpawnInterval = 1.5f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Wave", meta = (ClampMin = "0.0"))
	float WaveDelay = 5.f;
};

UCLASS()
class WEAPONPROTO_API UWaveData : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Wave")
	TArray<FWaveInfo> Waves;

	FORCEINLINE int32 GetTotalWaveCount() const { return Waves.Num(); }
	FORCEINLINE const FWaveInfo* GetWaveInfo(int32 WaveIndex) const { return Waves.IsValidIndex(WaveIndex) ? &Waves[WaveIndex] : nullptr; }
};
