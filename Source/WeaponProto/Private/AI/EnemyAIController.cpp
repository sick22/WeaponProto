// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/EnemyAIController.h"
#include "Enemies/Enemy.h"
#include "Component/HealthComponent.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BrainComponent.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "NavigationPath.h"

AEnemyAIController::AEnemyAIController()
{
	PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("PerceptionComponent"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));

	if (IsValid(PerceptionComponent) && IsValid(SightConfig))
	{
		SightConfig->SightRadius = 1500.f;
		SightConfig->LoseSightRadius = 1800.f;
		SightConfig->PeripheralVisionAngleDegrees = 60.f;
		SightConfig->DetectionByAffiliation.bDetectEnemies = true;
		SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
		SightConfig->DetectionByAffiliation.bDetectFriendlies = true;

		PerceptionComponent->ConfigureSense(*SightConfig);
		PerceptionComponent->SetDominantSense(SightConfig->GetSenseImplementation());
	}

}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (!IsValid(InPawn)) return;
	HealthComponent = InPawn->FindComponentByClass<UHealthComponent>();
	
	if (!IsValid(HealthComponent) || !IsValid(PerceptionComponent)) return;
	HealthComponent->OnDeath.AddDynamic(this, &ThisClass::Death);
	PerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &ThisClass::OnTargetPerceptionUpdated);

	RunBehaviorTree(BTAsset);
}

void AEnemyAIController::OnUnPossess()
{
	if (IsValid(HealthComponent))
	{
		HealthComponent->OnDeath.RemoveDynamic(this, &ThisClass::Death);
		HealthComponent = nullptr;
	}

	Super::OnUnPossess();
}

void AEnemyAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	APawn* CombatTarget = Cast<APawn>(Actor);
	BlackboardComponent = GetBlackboardComponent();
	if (!IsValid(CombatTarget) || !IsValid(BlackboardComponent) || CombatTarget->IsPlayerControlled()) return;

	if (Stimulus.WasSuccessfullySensed())
	{
		BlackboardComponent->SetValueAsObject(CombatTargetKeyName, CombatTarget);
		SetFocus(CombatTarget);
	}
	else
	{
		BlackboardComponent->ClearValue(CombatTargetKeyName);
		ClearFocus(EAIFocusPriority::Gameplay);
	}
}

void AEnemyAIController::Death(const FDamageInfo& DamageInfo)
{
	GetBrainComponent()->StopLogic(TEXT("Death"));
	ClearFocus(EAIFocusPriority::Gameplay);
}