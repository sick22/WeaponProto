// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PatrolComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class WEAPONPROTO_API UPatrolComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UPatrolComponent();

	bool GetPatrolPoint(FVector& OutLocation);
protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, Category = "Patrol")
	TArray<TObjectPtr<AActor>> PatrolPoints;

	UPROPERTY(VisibleInstanceOnly, Category = "Patrol")
	TWeakObjectPtr<AActor> PatrolPoint;

	UPROPERTY(EditAnywhere, Category = "Patrol")
	float PatrolRadius = 1000.f;
};
