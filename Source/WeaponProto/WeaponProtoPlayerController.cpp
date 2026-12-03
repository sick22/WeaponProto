// Copyright Epic Games, Inc. All Rights Reserved.


#include "WeaponProtoPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Blueprint/UserWidget.h"
#include "WeaponProto.h"
#include "Component/HealthComponent.h"
#include "Widgets/Input/SVirtualJoystick.h"

void AWeaponProtoPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// only spawn touch controls on local player controllers
	if (IsLocalPlayerController() && ShouldUseTouchControls())
	{
		// spawn the mobile controls widget
		MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

		if (MobileControlsWidget)
		{
			// add the controls to the player screen
			MobileControlsWidget->AddToPlayerScreen(0);

		} else {

			UE_LOG(LogWeaponProto, Error, TEXT("Could not spawn mobile controls widget."));

		}

	}
}

void AWeaponProtoPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
}

void AWeaponProtoPlayerController::OnPossess(APawn* aPawn)
{
	Super::OnPossess(aPawn);
	if (!IsValid(aPawn)) return;
	HealthComponent = aPawn->FindComponentByClass<UHealthComponent>();
	if (!HealthComponent.IsValid()) return;
	HealthComponent->OnDeath.AddUniqueDynamic(this, &ThisClass::RemoveDefaultIMC);
}

void AWeaponProtoPlayerController::OnUnPossess()
{
	if (HealthComponent.IsValid())
	{
		HealthComponent->OnDeath.RemoveDynamic(this, &ThisClass::RemoveDefaultIMC);
		HealthComponent.Reset();
	}
	Super::OnUnPossess();
}

void AWeaponProtoPlayerController::RemoveDefaultIMC(const FDamageInfo& DamageInfo)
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

void AWeaponProtoPlayerController::AddDefaultIMC(const FDamageInfo& DamageInfo)
{
	if (IsLocalPlayerController())
	{
		// Add Input Mapping Contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}
		}
	}
}

bool AWeaponProtoPlayerController::ShouldUseTouchControls() const
{
	// are we on a mobile platform? Should we force touch?
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}
