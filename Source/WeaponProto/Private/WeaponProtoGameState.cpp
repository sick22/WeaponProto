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
	if (RemainingLives == Lives) return;
	RemainingLives = Lives;
	OnRemainingLivesChanged.Broadcast(Lives);
}

void AWeaponProtoGameState::SetRemainingEnemies(int32 Enemies)
{
	if (RemainingEnemies == Enemies);
	RemainingEnemies = Enemies;
	OnRemainingEnemiesChanged.Broadcast(Enemies);
}

void AWeaponProtoGameState::BroadcastMatchInfo()
{
	OnRemainingLivesChanged.Broadcast(RemainingLives);
	OnRemainingEnemiesChanged.Broadcast(RemainingEnemies);
}
