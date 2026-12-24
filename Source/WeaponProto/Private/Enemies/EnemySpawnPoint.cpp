// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/EnemySpawnPoint.h"
#include "Subsystems/WaveSubsystem.h"

void AEnemySpawnPoint::BeginPlay()
{
	Super::BeginPlay();
	
	if (UWaveSubsystem* WaveSub = UWorld::GetSubsystem<UWaveSubsystem>(GetWorld()))
	{
		WaveSub->RegisterSpawnPoint(this);
	}
}

void AEnemySpawnPoint::EndPlay(const EEndPlayReason::Type EndPlayReason)
{

	if (UWaveSubsystem* WaveSub = UWorld::GetSubsystem<UWaveSubsystem>(GetWorld()))
	{
		WaveSub->DeregisterSpawnPoint(this);
	}
	Super::EndPlay(EndPlayReason);
}
