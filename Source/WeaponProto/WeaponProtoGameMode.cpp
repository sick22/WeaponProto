// Copyright Epic Games, Inc. All Rights Reserved.

#include "WeaponProtoGameMode.h"
#include "TimerManager.h"
#include "WeaponProtoGameState.h"
#include "Subsystems/WaveSubsystem.h"
#include "Data/WaveData.h"
#include "WeaponProtoTypes.h"

AWeaponProtoGameMode::AWeaponProtoGameMode()
{
	GameStateClass = AWeaponProtoGameState::StaticClass();
}

void AWeaponProtoGameMode::InitGameState()
{
	Super::InitGameState();

	ProtoGameState = GetGameState<AWeaponProtoGameState>();
	if (!ProtoGameState.IsValid()) return;
	ProtoGameState->SetMatchState(EMatchState::InProgress);
	ProtoGameState->SetRemainingLives(MaxLives);
}

void AWeaponProtoGameMode::StartPlay()
{
	Super::StartPlay();
	if (IsValid(WaveDataAsset) && ProtoGameState.IsValid())
	{
		ProtoGameState->SetMaxWave(WaveDataAsset->GetTotalWaveCount());
		CurrentWaveIndex = 0;
	}
	StartNextWave();
}

void AWeaponProtoGameMode::StartNextWave()
{
	if (!ProtoGameState.IsValid() || !IsValid(WaveDataAsset))return;
	
	const FWaveInfo* WaveInfo = WaveDataAsset->GetWaveInfo(CurrentWaveIndex);

	if (!WaveInfo) return;
	UE_LOG(LogTemp, Log, TEXT("Start"));
	MaxEnemies = WaveInfo->EnemyCount;
	ProtoGameState->SetMaxEnemies(MaxEnemies);
	ProtoGameState->SetCurrentWave(CurrentWaveIndex);
	ProtoGameState->SetDeadEnemies(0);
	if (UWaveSubsystem* WaveSub = UWorld::GetSubsystem<UWaveSubsystem>(GetWorld()))
	{
		WaveSub->NextWave(*WaveInfo);
	}
}

void AWeaponProtoGameMode::WaveClear()
{
	if (!ProtoGameState.IsValid() || !IsValid(WaveDataAsset))return;
	CurrentWaveIndex++;

	const FWaveInfo* WaveInfo = WaveDataAsset->GetWaveInfo(CurrentWaveIndex);
	UE_LOG(LogTemp, Log, TEXT("Clear"));

	if (!WaveInfo)
	{
		UE_LOG(LogTemp, Log, TEXT("Victory"));

		ProtoGameState->SetMatchState(EMatchState::Victory);
		GetWorldTimerManager().ClearTimer(RespawnTimerHandle);
		return;
	}
	ProtoGameState->SetCurrentWave(CurrentWaveIndex);
	GetWorldTimerManager().SetTimer(WaveDelayTimerHandle, this, &ThisClass::StartNextWave, WaveInfo->WaveDelay, false);
}

void AWeaponProtoGameMode::OnPlayerDied(AController* TargetController, const FDamageInfo& DamageInfo)
{
	if (!IsMatchInProgress() || !IsValid(TargetController)) return;

	ProtoGameState->SetRemainingLives(ProtoGameState->GetRemainingLives() - 1);
	if (ProtoGameState->GetRemainingLives() <= 0)
	{
		ProtoGameState->SetMatchState(EMatchState::Defeat);
		GetWorldTimerManager().ClearTimer(RespawnTimerHandle);
		GetWorldTimerManager().ClearTimer(WaveDelayTimerHandle);
	}
	else
	{
		ScheduleRespawn(TargetController);
	}
}

void AWeaponProtoGameMode::OnEnemySpawned()
{
	if (!IsMatchInProgress()) return;
	
}

void AWeaponProtoGameMode::OnEnemyDied()
{
	if (!IsMatchInProgress()) return;

	ProtoGameState->SetDeadEnemies(ProtoGameState->GetDeadEnemies() + 1);
	if (ProtoGameState->GetDeadEnemies() >= MaxEnemies)
	{
		WaveClear();
	}
}

void AWeaponProtoGameMode::ScheduleRespawn(AController* TargetController)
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
	GetWorldTimerManager().SetTimer(RespawnTimerHandle, TimerDelegate, RespawnDelay, false);
}

void AWeaponProtoGameMode::Respawn(AController* TargetController)
{
	if (!IsValid(TargetController) || !ProtoGameState.IsValid() || !IsMatchInProgress()) return;
	if (IsValid(TargetController->GetPawn()))
	{
		TargetController->GetPawn()->DetachFromControllerPendingDestroy();
	}
	AGameModeBase::RestartPlayer(TargetController);
}

bool AWeaponProtoGameMode::IsMatchInProgress() const
{
	return ProtoGameState.IsValid() && ProtoGameState->GetMatchState() == EMatchState::InProgress;

}