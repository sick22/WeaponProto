// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/HealthComponent.h"

// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;

}



void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
}

void UHealthComponent::Death(const FDamageInfo& DamageInfo)
{
	OnDeath.Broadcast(DamageInfo);
}

void UHealthComponent::OnHealthChanged(const FDamageInfo& DamageInfo)
{
	if (CurrentHealth <= 0) return;

	CurrentHealth = FMath::Clamp(CurrentHealth - DamageInfo.Damage ,0.f,  MaxHealth);
	if (CurrentHealth <= 0) Death(DamageInfo);

	HealthChanged.Broadcast(MaxHealth, CurrentHealth);
}