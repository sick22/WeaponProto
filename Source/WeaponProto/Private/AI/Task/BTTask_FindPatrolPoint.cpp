// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Task/BTTask_FindPatrolPoint.h"
#include "AIController.h"
#include "Component/PatrolComponent.h"
#include "BehaviorTree/BlackboardComponent.h"

UBTTask_FindPatrolPoint::UBTTask_FindPatrolPoint()
{
	BlackboardKey.AddVectorFilter(this, GET_MEMBER_NAME_CHECKED(UBTTask_FindPatrolPoint, BlackboardKey));
}

EBTNodeResult::Type UBTTask_FindPatrolPoint::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (!IsValid(OwnerComp.GetAIOwner())) return EBTNodeResult::Failed;
	APawn* Owner = OwnerComp.GetAIOwner()->GetPawn();
	if (!IsValid(Owner)) return EBTNodeResult::Failed;
	UPatrolComponent* PatrolComponent = Owner->FindComponentByClass<UPatrolComponent>();
	if (!IsValid(PatrolComponent)) return EBTNodeResult::Failed;

	FVector PatrolPoint;
	if (PatrolComponent->GetPatrolPoint(PatrolPoint))
	{
		UBlackboardComponent* BlackboardComponent = OwnerComp.GetBlackboardComponent();
		if(!IsValid(BlackboardComponent)) return EBTNodeResult::Failed;
		BlackboardComponent->SetValueAsVector(GetSelectedBlackboardKey(), PatrolPoint);
		return EBTNodeResult::Succeeded;
	}
	else
	{
		return EBTNodeResult::Failed;
	}
}
