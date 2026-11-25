// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/PatrolComponent.h"

// Sets default values for this component's properties
UPatrolComponent::UPatrolComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}


void UPatrolComponent::BeginPlay()
{
	Super::BeginPlay();

}