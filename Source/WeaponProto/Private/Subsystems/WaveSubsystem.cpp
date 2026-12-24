// Fill out your copyright notice in the Description page of Project Settings.


#include "Subsystems/WaveSubsystem.h"
#include "Enemies/Enemy.h"
#include "Enemies/EnemySpawnPoint.h"
#include "TimerManager.h"

bool UWaveSubsystem::DoesSupportWorldType(const EWorldType::Type WorldType) const
{
	return WorldType == EWorldType::Game || WorldType == EWorldType::PIE;
}

void UWaveSubsystem::Deinitialize()
{
	EnemySpawnPoints.Empty();
	if (IsValid(GetWorld()))
	{
		GetWorld()->GetTimerManager().ClearTimer(SpawnTimerHandle);
	}
	Super::Deinitialize();
}

void UWaveSubsystem::NextWave(const FWaveInfo& InWaveInfo)
{
	if (!IsValid(GetWorld())) return;
	WaveInfo = InWaveInfo;
	EnemyCountToSpawn = WaveInfo.EnemyCount;

	GetWorld()->GetTimerManager().SetTimer(SpawnTimerHandle, this,  &ThisClass::SpawnEnemy, WaveInfo.SpawnInterval, true, 0.f);
}

void UWaveSubsystem::SpawnEnemy()
{
	if (!IsValid(GetWorld())) return;
	UWorld* World = GetWorld();

	if (!IsValid(WaveInfo.EnemyClass) || EnemyCountToSpawn <= 0 )
	{
		World->GetTimerManager().ClearTimer(SpawnTimerHandle);
		return;
	}

	const AEnemySpawnPoint* SpawnPoint = RandomSpawnPoint();
	if (!IsValid(SpawnPoint)) return;
	FTransform SpawnPointTrans = SpawnPoint->GetActorTransform();
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AEnemy* SpawnedEnemy = World->SpawnActor<AEnemy>(WaveInfo.EnemyClass, SpawnPointTrans, SpawnParams);
	if (IsValid(SpawnedEnemy))
	{
		EnemyCountToSpawn--;
		if(EnemyCountToSpawn <= 0) World->GetTimerManager().ClearTimer(SpawnTimerHandle);
	}
}

void UWaveSubsystem::RegisterSpawnPoint(AEnemySpawnPoint* InSpawnPoint)
{
	if (!IsValid(InSpawnPoint)) return;
	EnemySpawnPoints.AddUnique(InSpawnPoint);
}

void UWaveSubsystem::DeregisterSpawnPoint(AEnemySpawnPoint* InSpawnPoint)
{
	EnemySpawnPoints.Remove(InSpawnPoint);
}

const AEnemySpawnPoint* UWaveSubsystem::RandomSpawnPoint()
{
	if (EnemySpawnPoints.IsEmpty()) return nullptr;
	
	int32 Index = FMath::RandRange(0, EnemySpawnPoints.Num() - 1);

	return EnemySpawnPoints[Index].Get();
}
