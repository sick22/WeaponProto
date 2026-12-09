// Copyright Epic Games, Inc. All Rights Reserved.

#include "WeaponProtoGameMode.h"
#include "TimerManager.h"
#include "WeaponProtoGameState.h"
#include "WeaponProtoTypes.h"

AWeaponProtoGameMode::AWeaponProtoGameMode()
{
	GameStateClass = AWeaponProtoGameState::StaticClass();
}

void AWeaponProtoGameMode::InitGameState()
{
	Super::InitGameState();

	if (!IsValid(GetGameState<AWeaponProtoGameState>())) return;
	ProtoGameState = GetGameState<AWeaponProtoGameState>();
	if (!ProtoGameState.IsValid()) return;
	ProtoGameState->SetMatchState(EMatchState::InProgress);
	ProtoGameState->SetRemainingLives(RemainingLives);
}

void AWeaponProtoGameMode::OnPlayerDied(AController* TargetController, const FDamageInfo& DamageInfo)
{
	if (!IsValid(TargetController) || !ProtoGameState.IsValid()) return;

	if (ProtoGameState->GetMatchState() == EMatchState::InProgress)
	{
		int32 Lives = ProtoGameState->GetRemainingLives();
		ProtoGameState->SetRemainingLives(FMath::Max(0, Lives - 1));
		if (Lives - 1 <= 0)
		{
			ProtoGameState->SetMatchState(EMatchState::Defeat);
		}
		else
		{
			FTimerDelegate TimerDelegate = FTimerDelegate::CreateWeakLambda
				(
					this,
					[this, WeakTarget = TWeakObjectPtr<AController>(TargetController)]()
					{
						if (WeakTarget.IsValid())
						{
							Respawn(WeakTarget.Get());
						}
					}
				);

				GetWorldTimerManager().SetTimer(RespawnTimerHandle,TimerDelegate, RespawnDelay, false);
		}
	}

}

void AWeaponProtoGameMode::OnEnemySpawned()
{
	if (!ProtoGameState.IsValid()) return;

	if (ProtoGameState->GetMatchState() == EMatchState::InProgress)
	{
		int32 Enemis = ProtoGameState->GetRemainingEnemies();
		ProtoGameState->SetRemainingEnemies(Enemis + 1);
	}

}

void AWeaponProtoGameMode::OnEnemyDied()
{
	if (!ProtoGameState.IsValid()) return;

	if (ProtoGameState->GetMatchState() == EMatchState::InProgress)
	{
		int32 Enemis = ProtoGameState->GetRemainingEnemies();
		ProtoGameState->SetRemainingEnemies(FMath::Max(0, Enemis - 1));
		if (Enemis - 1 <= 0)
		{
			ProtoGameState->SetMatchState(EMatchState::Victory);
			GetWorldTimerManager().ClearTimer(RespawnTimerHandle);
		}

	}
}

void AWeaponProtoGameMode::Respawn(AController* TargetController)
{
	if (!IsValid(TargetController) || ProtoGameState->GetMatchState() != EMatchState::InProgress) return;
	if (IsValid(TargetController->GetPawn()))
	{
		TargetController->GetPawn()->DetachFromControllerPendingDestroy();
	}
	AGameModeBase::RestartPlayer(TargetController);
}

