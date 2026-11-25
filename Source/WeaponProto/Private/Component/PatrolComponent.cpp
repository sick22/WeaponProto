// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/PatrolComponent.h"

// Sets default values for this component's properties
UPatrolComponent::UPatrolComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UPatrolComponent::GetPatrolPoint(FVector& OutLocation)
{
	if (PatrolPoints.Num() <= 1) return false;

	if (IsValid(PatrolPoint))
	{
		int32 Index = FMath::RandRange(0, PatrolPoints.Num() - 1);
		AActor* TempActor = PatrolPoints[Index];

		while (1)
		{
			if (TempActor != PatrolPoint) break;
			Index = FMath::RandRange(0, PatrolPoints.Num() - 1);
			TempActor = PatrolPoints[Index];
		}

		PatrolPoint = TempActor;
		OutLocation = PatrolPoint->GetActorLocation();
		return true;
		
	}
	else
	{
		int32 Index = FMath::RandRange(0, PatrolPoints.Num() - 1);
		PatrolPoint = PatrolPoints[Index];
		OutLocation = PatrolPoint->GetActorLocation();
		return true;
	}
}


void UPatrolComponent::BeginPlay()
{
	Super::BeginPlay();

}