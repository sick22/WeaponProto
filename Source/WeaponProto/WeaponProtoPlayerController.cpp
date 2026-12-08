// Copyright Epic Games, Inc. All Rights Reserved.


#include "WeaponProtoPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "WeaponProto.h"
#include "Component/HealthComponent.h"
#include "Component/CombatComponent.h"
#include "UI/PlayerHUDWidget.h"
#include "UI/HealthWidget.h"
#include "UI/WeaponWidget.h"
#include "Interfaces/GameRulesInterface.h"
#include "Widgets/Input/SVirtualJoystick.h"

void AWeaponProtoPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// only spawn touch controls on local player controllers
	if (IsLocalPlayerController())
	{
		InitHUD();

		if (ShouldUseTouchControls())
		{
			MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

			if (MobileControlsWidget)
			{
				// add the controls to the player screen
				MobileControlsWidget->AddToPlayerScreen(0);

			}
			else 
			{

				UE_LOG(LogWeaponProto, Error, TEXT("Could not spawn mobile controls widget."));
			}
		}
	}
}

void AWeaponProtoPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	AddDefaultIMC();
}

void AWeaponProtoPlayerController::OnPossess(APawn* aPawn)
{
	Super::OnPossess(aPawn);
	AddDefaultIMC();
	if (!IsValid(aPawn)) return;
	HealthComponent = aPawn->FindComponentByClass<UHealthComponent>();
	CombatComponent = aPawn->FindComponentByClass<UCombatComponent>();
	if (HealthComponent.IsValid())
	{
		HealthComponent->OnDeath.AddUniqueDynamic(this, &ThisClass::Death);
		
	}
	InitHUD();
	BindPawnDelegates();

}

void AWeaponProtoPlayerController::OnUnPossess()
{
	if (HealthComponent.IsValid())
	{
		HealthComponent->OnDeath.RemoveDynamic(this, &ThisClass::Death);
	}
		
	UnbindPawnDelegates();
	Super::OnUnPossess();
}

void AWeaponProtoPlayerController::AddDefaultIMC()
{
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				if (IsValid(CurrentContext))
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}

			// only add these IMCs if we're not using mobile touch input
			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					if (IsValid(CurrentContext))
					{
						Subsystem->AddMappingContext(CurrentContext, 0);
					}
				}
			}
		}
	}
}

void AWeaponProtoPlayerController::RemoveDefaultIMC()
{
	if (IsLocalPlayerController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				if (IsValid(CurrentContext))
				{
					Subsystem->RemoveMappingContext(CurrentContext);
				}
			}

		}
	}
}

void AWeaponProtoPlayerController::InitHUD()
{
	if (IsValid(HUDWidget) || !IsValid(HUDWidgetClass)) return;
	HUDWidget = CreateWidget<UPlayerHUDWidget>(GetWorld(), HUDWidgetClass);
	if (IsValid(HUDWidget))
	{
		HUDWidget->AddToViewport();
	}
	
}

void AWeaponProtoPlayerController::BindPawnDelegates()
{
	if (IsValid(HUDWidget) )
	{
		if (HealthComponent.IsValid() && IsValid(HUDWidget->GetHealthWidget()))
		{
			HealthComponent->OnHealthChanged.AddUniqueDynamic(HUDWidget->GetHealthWidget(), &UHealthWidget::OnHealthChanged);
			HealthComponent->BroadcastHealth();
		}
		if (CombatComponent.IsValid() && IsValid(HUDWidget->GetWeaponWidget()))
		{
			CombatComponent->OnAmmoChanged.AddUniqueDynamic(HUDWidget->GetWeaponWidget(), &UWeaponWidget::OnAmmoChanged);
			CombatComponent->OnReload.AddUniqueDynamic(HUDWidget->GetWeaponWidget(), &UWeaponWidget::OnReloading);
			CombatComponent->BroadcastAmmoChanged();
			CombatComponent->BroadcastStateChanged();
		}
	}
}

void AWeaponProtoPlayerController::UnbindPawnDelegates()
{
	if (IsValid(HUDWidget) )
	{
		if (HealthComponent.IsValid() && IsValid(HUDWidget->GetHealthWidget()))
		{
			HealthComponent->OnHealthChanged.RemoveDynamic(HUDWidget->GetHealthWidget(), &UHealthWidget::OnHealthChanged);
			HealthComponent.Reset();
		}
		if (CombatComponent.IsValid() && IsValid(HUDWidget->GetWeaponWidget()))
		{
			CombatComponent->OnAmmoChanged.RemoveDynamic(HUDWidget->GetWeaponWidget(), &UWeaponWidget::OnAmmoChanged);
			CombatComponent->OnReload.RemoveDynamic(HUDWidget->GetWeaponWidget(), &UWeaponWidget::OnReloading);
			CombatComponent.Reset();
		}
	}
}

void AWeaponProtoPlayerController::Death(const FDamageInfo& DamageInfo)
{
	RemoveDefaultIMC();

	if (!IsValid(GetWorld())) return;
	IGameRulesInterface* GameRulesInterface = Cast<IGameRulesInterface>(GetWorld()->GetAuthGameMode());
	if (GameRulesInterface)
	{
		GameRulesInterface->OnPlayerDied(this, DamageInfo);
	}
}

bool AWeaponProtoPlayerController::ShouldUseTouchControls() const
{
	// are we on a mobile platform? Should we force touch?
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}