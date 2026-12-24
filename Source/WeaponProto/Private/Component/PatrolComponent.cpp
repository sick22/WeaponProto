// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/PatrolComponent.h"
#include "NavigationSystem.h"

// Sets default values for this component's properties
UPatrolComponent::UPatrolComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UPatrolComponent::GetPatrolPoint(FVector& OutLocation)
{
	if (PatrolPoints.Num() >= 2)
	{
		if (PatrolPoint.IsValid())
		{
			int32 Index = FMath::RandRange(0, PatrolPoints.Num() - 1);
			AActor* TempActor = PatrolPoints[Index];

		
			if (TempActor == PatrolPoint)
			{
				// 0과 최대값을 제외한 수를 더한뒤 최대값으로 나누면 자신이 안나옴
				Index = (Index + FMath::RandRange(1, PatrolPoints.Num() - 1)) % PatrolPoints.Num();
				TempActor = PatrolPoints[Index];
			}
		

			PatrolPoint = TempActor;
			if (!PatrolPoint.IsValid()) return false;
			OutLocation = PatrolPoint->GetActorLocation();
			return true;
		
		}
		else
		{
			int32 Index = FMath::RandRange(0, PatrolPoints.Num() - 1);
			PatrolPoint = PatrolPoints[Index];
			if (!PatrolPoint.IsValid()) return false;
			OutLocation = PatrolPoint->GetActorLocation();
			return true;
		}
	}
	else
	{
		UNavigationSystemV1* NavSys = UNavigationSystemV1::GetCurrent(GetWorld());
		if (!IsValid(NavSys) || !IsValid(GetOwner()))
		{
			return false;
		}
		const FVector Origin = GetOwner()->GetActorLocation();
		FNavLocation NavLocation;
		if (NavSys->GetRandomReachablePointInRadius(Origin, PatrolRadius, NavLocation))
		{
			OutLocation = NavLocation.Location;
			return true;
		}
	}
		return false;
}

void UPatrolComponent::BeginPlay()
{
	Super::BeginPlay();

}