// Copyright Epic Games, Inc. All Rights Reserved.

#include "WeaponProtoGameMode.h"
#include "TimerManager.h"
#include "WeaponProtoTypes.h"

AWeaponProtoGameMode::AWeaponProtoGameMode()
{
	// stub
}

void AWeaponProtoGameMode::OnPlayerDied(AController* TargetController, const FDamageInfo& DamageInfo)
{
	if (!IsValid(TargetController)) return;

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

void AWeaponProtoGameMode::Respawn(AController* TargetController)
{
	if (!IsValid(TargetController)) return;
	if (IsValid(TargetController->GetPawn()))
	{
		TargetController->GetPawn()->DetachFromControllerPendingDestroy();
	}
	AGameModeBase::RestartPlayer(TargetController);
}
