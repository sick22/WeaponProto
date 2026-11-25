// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/Task/BTTask_FireWeapon.h"
#include "AIController.h"
#include "Component/CombatComponent.h"

EBTNodeResult::Type UBTTask_FireWeapon::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (!IsValid(OwnerComp.GetAIOwner())) return EBTNodeResult::Failed;
	APawn* Owner = OwnerComp.GetAIOwner()->GetPawn();
	if (!IsValid(Owner)) return EBTNodeResult::Failed;
	UCombatComponent* CombatComp =  Owner->FindComponentByClass<UCombatComponent>();
	if (!IsValid(CombatComp)) return EBTNodeResult::Failed;

	CombatComp->StartFire();
	return EBTNodeResult::InProgress;

}

EBTNodeResult::Type UBTTask_FireWeapon::AbortTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (!IsValid(OwnerComp.GetAIOwner())) return EBTNodeResult::Aborted;
	APawn* Owner = OwnerComp.GetAIOwner()->GetPawn();
	if (!IsValid(Owner)) return EBTNodeResult::Aborted;
	UCombatComponent* CombatComp = Owner->FindComponentByClass<UCombatComponent>();
	if (!IsValid(CombatComp)) return EBTNodeResult::Aborted;

	CombatComp->StopFire();
	return EBTNodeResult::Aborted;
}
