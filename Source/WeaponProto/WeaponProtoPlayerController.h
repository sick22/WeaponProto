// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "WeaponProtoTypes.h"
#include "WeaponProtoPlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;
class UHealthComponent;
class UCombatComponent;
class UPlayerHUDWidget;
class UMatchResultWidget;
/**
 *  Basic PlayerController class for a third person game
 *  Manages input mappings
 */
UCLASS(abstract)
class AWeaponProtoPlayerController : public APlayerController
{
	GENERATED_BODY()
	
protected:

	UFUNCTION()
	void Death(const FDamageInfo& DamageInfo);

	UFUNCTION()
	void OnMatchStateChanged(EMatchState MatchState);

	void SetUIInputMode(EMatchState MatchState);
	
	UFUNCTION()
	void HandleRestartRequested();

	/** Gameplay initialization */
	virtual void BeginPlay() override;
	/** Input mapping context setup */
	virtual void SetupInputComponent() override;
	virtual void OnPossess(APawn* aPawn) override;
	virtual void OnUnPossess() override;

	//Setup Default IMC for Death
	void AddDefaultIMC();
	void RemoveDefaultIMC();

	// HUD setup
	void InitHUD();
	//Setup Delegates for HUD
	void BindPawnDelegates();
	void UnbindPawnDelegates();
	void BindGameStateDelegates();
	/** Returns true if the player should use UMG touch controls */
	bool ShouldUseTouchControls() const;

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category ="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> MobileExcludedMappingContexts;

	/** Mobile controls widget to spawn */
	UPROPERTY(EditAnywhere, Category="Input|Touch Controls")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	/** HUD **/
	UPROPERTY()
	TObjectPtr<UPlayerHUDWidget> HUDWidget;

	UPROPERTY(EditDefaultsOnly, Category = "UI|HUD")
	TSubclassOf<UPlayerHUDWidget> HUDWidgetClass;

	UPROPERTY()
	TObjectPtr<UMatchResultWidget> MatchResultWidget;

	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UMatchResultWidget> MatchResultWidgetClass;


	//Components for HUD 
	UPROPERTY()
	TWeakObjectPtr<UHealthComponent> HealthComponent;

	UPROPERTY()
	TWeakObjectPtr<UCombatComponent> CombatComponent;

	/** Pointer to the mobile controls widget */
	UPROPERTY()
	TObjectPtr<UUserWidget> MobileControlsWidget;

	/** If true, the player will use UMG touch controls even if not playing on mobile platforms */
	UPROPERTY(EditAnywhere, Config, Category = "Input|Touch Controls")
	bool bForceTouchControls = false;


};
