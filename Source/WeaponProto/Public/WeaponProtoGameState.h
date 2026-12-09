// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "WeaponProtoTypes.h"
#include "WeaponProtoGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMatchStateChange, EMatchState, CurrentMatchState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FEnemiesChanged, int32, RemainingEnemis);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FLivesChanged, int32, RemainingLives);

UCLASS()
class WEAPONPROTO_API AWeaponProtoGameState : public AGameStateBase
{
	GENERATED_BODY()
	
public:
	FORCEINLINE EMatchState GetMatchState() const { return CurrentMatchState; }
	FORCEINLINE int32 GetRemainingLives() const { return RemainingLives; }
	FORCEINLINE int32 GetRemainingEnemies() const { return RemainingEnemies; }

	void SetMatchState(EMatchState MatchState);
	void SetRemainingLives(int32 Lives);
	void SetRemainingEnemies(int32 Enemies);

	//Delegates
	UPROPERTY(BlueprintAssignable)
	FMatchStateChanged OnMatchStateChanged;

	UPROPERTY(BlueprintAssignable)
	FEnemiesChanged OnRemainingEnemiesChanged;

	UPROPERTY(BlueprintAssignable)
	FLivesChanged OnRemainingLivesChanged;

	void BroadcastMatchInfo();
protected:

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	EMatchState CurrentMatchState = EMatchState::InProgress;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	int32 RemainingLives = 0;

	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly)
	int32 RemainingEnemies = 0;

};
