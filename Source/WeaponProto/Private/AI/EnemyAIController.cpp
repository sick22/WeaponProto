// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/EnemyAIController.h"
#include "Component/PatrolComponent.h"
#include "TimerManager.h"
#include "Enemies/Enemy.h"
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

	PerceptionComponent->OnTargetPerceptionUpdated.AddDynamic(this, &ThisClass::OnTargetPerceptionUpdated);

	if (!IsValid(InPawn)) return;
	OwningPawn = InPawn;
	PatrolComponent = OwningPawn->FindComponentByClass<UPatrolComponent>();
	
	if (!IsValid(PatrolComponent)) return;
	PatrolPoints = PatrolComponent->GetPatrolPoints();
	
	if (PatrolPoints.IsEmpty()) return;
	Patrol();
}

void AEnemyAIController::OnUnPossess()
{
	Super::OnUnPossess();
}

void AEnemyAIController::OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus)
{
	CombatTarget = Cast<APawn>(Actor);
	if (!IsValid(CombatTarget) && !CombatTarget->IsPlayerControlled()) return;

	if (Stimulus.WasSuccessfullySensed())
	{
		Chase(CombatTarget);
	}
	else
	{
		Patrol();
	}
}

void AEnemyAIController::Patrol()
{
	int32 TargetNum = FMath::RandRange(0, PatrolPoints.Num()-1);
	AActor* Target = PatrolPoints[TargetNum];
	if (!IsValid(Target)) return;
	if (Target == PatrolTarget) Patrol();
	PatrolTarget = Target;

	AIState = EAIState::Patrol;
	MoveToActor(Target);
}

void AEnemyAIController::Chase(AActor* Target)
{
	if (GetWorldTimerManager().IsTimerActive(PatrollingTimerHandle)) GetWorldTimerManager().ClearTimer(PatrollingTimerHandle);
	AIState = EAIState::Chasing;
	MoveToActor(Target);
}

void AEnemyAIController::OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result)
{
	if (AIState == EAIState::Patrol)
	{
		GetWorldTimerManager().SetTimer
		(
			PatrollingTimerHandle, this,
			&ThisClass::Patrol, 2.f, false
		);
	}
	if (AIState == EAIState::Chasing)
	{
		
	}
}