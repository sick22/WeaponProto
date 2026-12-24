// Fill out your copyright notice in the Description page of Project Settings.


#include "WeaponProtoGameState.h"

void AWeaponProtoGameState::SetMatchState(EMatchState MatchState)
{
	if (CurrentMatchState == MatchState) return;
	CurrentMatchState = MatchState;
	if (CurrentMatchState != EMatchState::InProgress)
	{
		OnMatchStateChanged.Broadcast(CurrentMatchState);
	
	}
}

void AWeaponProtoGameState::SetRemainingLives(int32 Lives)
{
	const int32 CurrentLives = FMath::Max(0, Lives);
	if (RemainingLives == CurrentLives) return;
	RemainingLives = CurrentLives;
	OnRemainingLivesChanged.Broadcast(RemainingLives);
}

void AWeaponProtoGameState::SetDeadEnemies(int32 InCount)
{
	const int32 NewNum = FMath::Max(0, InCount);
	if (DeadEnemies == NewNum) return;
	DeadEnemies = NewNum;
	OnRemainingEnemiesChanged.Broadcast(DeadEnemies, MaxEnemies);
}

void AWeaponProtoGameState::SetMaxEnemies(int32 InCount)
{
	const int32 NewNum = FMath::Max(0, InCount);
	if (MaxEnemies == NewNum) return;
	MaxEnemies = NewNum;
	OnRemainingEnemiesChanged.Broadcast(DeadEnemies, MaxEnemies);
}

void AWeaponProtoGameState::SetMaxWave(int32 InCount)
{
	MaxWave = FMath::Max(0, InCount);
	OnWaveChanged.Broadcast(CurrentWave + 1, MaxWave);
}

void AWeaponProtoGameState::SetCurrentWave(int32 InCount)
{
	const int32 NewNum = FMath::Max(0, InCount);
	if (CurrentWave == NewNum) return;
	CurrentWave = NewNum;
	OnWaveChanged.Broadcast(CurrentWave + 1, MaxWave);
}

void AWeaponProtoGameState::BroadcastMatchInfo()
{
	OnRemainingLivesChanged.Broadcast(RemainingLives);
	OnRemainingEnemiesChanged.Broadcast(DeadEnemies, MaxEnemies);
	OnWaveChanged.Broadcast(CurrentWave + 1, MaxWave);
}
