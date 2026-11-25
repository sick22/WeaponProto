// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "Perception/AIPerceptionTypes.h"
#include "EnemyAIController.generated.h"

class UPatrolComponent;
class UAIPerceptionComponent;
class UAISenseConfig_Sight;

UENUM(BlueprintType)
enum class EAIState : uint8
{
	Idle UMETA(DisplayName = "Idle"),
	Patrol UMETA(DisplayName = "Patrol"),
	Chasing UMETA(DisplayName = "Chasing"),
};

UCLASS()
class WEAPONPROTO_API AEnemyAIController : public AAIController
{
	GENERATED_BODY()

public:
	AEnemyAIController();

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;
	void Patrol();
	void Chase(AActor* Target);
	virtual void OnMoveCompleted(FAIRequestID RequestID, const FPathFollowingResult& Result) override;

	UFUNCTION()
	void OnTargetPerceptionUpdated(AActor* Actor, FAIStimulus Stimulus);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UAIPerceptionComponent> AIPerception;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UAISenseConfig_Sight> SightConfig;

	UPROPERTY()
	TObjectPtr<APawn> OwningPawn;

	UPROPERTY(VisibleInstanceOnly)
	TObjectPtr<APawn> CombatTarget;

	UPROPERTY(VisibleAnywhere, Category = "AI|State")
	EAIState AIState = EAIState::Idle;

	FTimerHandle PatrollingTimerHandle;
private:

	UPROPERTY()
	TObjectPtr<UPatrolComponent> PatrolComponent;

	UPROPERTY(VisibleDefaultsOnly)
	TObjectPtr<AActor> PatrolTarget;

	UPROPERTY()
	TArray<TObjectPtr<AActor>> PatrolPoints;
};
