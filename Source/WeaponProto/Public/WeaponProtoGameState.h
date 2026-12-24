// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "WeaponProtoTypes.h"
#include "WeaponProtoGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FEnemiesChanged, int32, DeadEnemies, int32, MaxEnemies);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FWaveChanged, int32, CurrentWave , int32,MaxWave );
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLivesChanged, int32, RemainingLives);

UCLASS()
class WEAPONPROTO_API AWeaponProtoGameState : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	FORCEINLINE EMatchState GetMatchState() const { return CurrentMatchState; }
	FORCEINLINE int32 GetRemainingLives() const { return RemainingLives; }
	FORCEINLINE int32 GetDeadEnemies() const { return DeadEnemies; }

	void SetMatchState(EMatchState MatchState);
	void SetRemainingLives(int32 Lives);
	void SetDeadEnemies(int32 InCount);
	void SetMaxEnemies(int32 InCount);
	void SetMaxWave(int32 InCount);
	void SetCurrentWave(int32 InCount);

	//Delegates
	UPROPERTY(BlueprintAssignable)
	FMatchStateChanged OnMatchStateChanged;

	UPROPERTY(BlueprintAssignable)
	FEnemiesChanged OnRemainingEnemiesChanged;

	UPROPERTY(BlueprintAssignable)
	FWaveChanged OnWaveChanged;

	UPROPERTY(BlueprintAssignable)
	FLivesChanged OnRemainingLivesChanged;


	void BroadcastMatchInfo();
protected:

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	EMatchState CurrentMatchState = EMatchState::InProgress;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	int32 RemainingLives = 0;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	int32 DeadEnemies = 0;

	UPROPERTY(VisibleInstanceOnly)
	int32 MaxEnemies = 0;

	UPROPERTY(VisibleInstanceOnly)
	int32 MaxWave = 0;

	UPROPERTY(VisibleInstanceOnly)
	int32 CurrentWave = 0;
};
