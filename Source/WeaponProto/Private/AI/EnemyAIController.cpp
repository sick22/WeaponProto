// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/EnemyAIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BrainComponent.h"
#include "Component/HealthComponent.h"
#include "Perception/AIPerceptionComponent.h"
#include "Perception/AISenseConfig_Sight.h"
#include "Perception/AISenseConfig_Damage.h"
#include "BehaviorTree/BehaviorTree.h"

AEnemyAIController::AEnemyAIController()
{
	PerceptionComponent = CreateDefaultSubobject<UAIPerceptionComponent>(TEXT("PerceptionComponent"));
	SightConfig = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SightConfig"));
	DamageConfig = CreateDefaultSubobject<UAISenseConfig_Damage>(TEXT("DamageConfig"));

	if (IsValid(PerceptionComponent) && IsValid(SightConfig) && IsValid(DamageConfig))
	{
		SightConfig->SightRadius = 1500.f;
		SightConfig->LoseSightRadius = 1800.f;
		SightConfig->PeripheralVisionAngleDegrees = 60.f;
		SightConfig->DetectionByAffiliation.bDetectEnemies = true;
		SightConfig->DetectionByAffiliation.bDetectNeutrals = true;
		SightConfig->DetectionByAffiliation.bDetectFriendlies = true;
		DamageConfig->SetMaxAge(3.f);

		PerceptionComponent->ConfigureSense(*SightConfig);
		PerceptionComponent->SetDominantSense(SightConfig->GetSenseImplementation());
		PerceptionComponent->ConfigureSense(*DamageConfig);
	}

}

void AEnemyAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (!IsValid(PerceptionComponent)) return;
	PerceptionComponent->OnTargetPerceptionUpdated.AddUniqueDynamic(this, &ThisClass::OnTargetPerceptionUpdated);

	if(!IsValid(BTAsset)) return;
	RunBehaviorTree(BTAsset);
}

void AEnemyAIController::OnUnPossess()
{
	if (IsValid(PerceptionComponent))
	{
		PerceptionComponent->OnTargetPerceptionUpdated.RemoveDynamic(this, &ThisClass::OnTargetPerceptionUpdated);
	}

	ClearBTTask();

	Super::OnUnPossess();
}

void AEnemyAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	APawn* CombatTarget = Cast<APawn>(Actor);

	if (!IsValid(CombatTarget) || !IsValid(GetBlackboardComponent()) || !CombatTarget->IsPlayerControlled()) return;
	UHealthComponent* HealthComponent = CombatTarget->FindComponentByClass<UHealthComponent>();

	if (Stimulus.WasSuccessfullySensed())
	{
		HealthComponent->OnDeath.AddDynamic(this, &ThisClass::Death);
		GetBlackboardComponent()->SetValueAsObject(CombatTargetKeyName, CombatTarget);
		SetFocus(CombatTarget);
	}
	else 
	{
		TArray<AActor*> OutActors;
		PerceptionComponent->GetCurrentlyPerceivedActors(nullptr, OutActors);
		if (!OutActors.Contains(CombatTarget))
		{
			HealthComponent->OnDeath.RemoveDynamic(this, &ThisClass::Death);
			GetBlackboardComponent()->ClearValue(CombatTargetKeyName);
			ClearFocus(EAIFocusPriority::Gameplay);
		}
	}

}

void AEnemyAIController::ClearBTTask()
{
	if (!IsValid(GetBrainComponent())) return;
	GetBrainComponent()->StopLogic(TEXT("Death"));
	ClearFocus(EAIFocusPriority::Gameplay);
}

void AEnemyAIController::Death(const FDamageInfo& DamageInfo)
{
	if (!IsValid(GetBlackboardComponent())) return;
	GetBlackboardComponent()->ClearValue(CombatTargetKeyName);
	ClearFocus(EAIFocusPriority::Gameplay);
	if (!IsValid(DamageInfo.Victim)) return;
	PerceptionComponent->ForgetActor(DamageInfo.Victim);
}