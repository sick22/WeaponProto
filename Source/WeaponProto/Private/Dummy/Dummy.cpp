// Fill out your copyright notice in the Description page of Project Settings.


#include "Dummy/Dummy.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Component/HealthComponent.h"

// Sets default values
ADummy::ADummy()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(SceneRoot);

	HealthComponent = CreateDefaultSubobject< UHealthComponent>(TEXT("HealthComponent"));
}

void ADummy::BeginPlay()
{
	Super::BeginPlay();
	HealthComponent->OnDeath.AddDynamic(this, &ThisClass::Death);
}

void ADummy::Death(const FDamageInfo& DamageInfo)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage
		(
			-1, 5.f, FColor::Red,
			FString::Printf(TEXT("Dummy Killed by %s with %s"), *GetNameSafe(DamageInfo.Instigator), *GetNameSafe(DamageInfo.DamageCauser))
		);
	}
	Destroy();
}

void ADummy::Hit(const FDamageInfo& DamageInfo)
{
	HealthComponent->OnHealthChanged(DamageInfo);
}
