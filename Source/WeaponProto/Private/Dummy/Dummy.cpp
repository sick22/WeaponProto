// Fill out your copyright notice in the Description page of Project Settings.


#include "Dummy/Dummy.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"

// Sets default values
ADummy::ADummy()
{
	PrimaryActorTick.bCanEverTick = false;

	DummyRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(DummyRoot);
	DummyMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DummyMesh"));
	DummyMesh->SetupAttachment(DummyRoot);
}

void ADummy::BeginPlay()
{
	Super::BeginPlay();
	
}

void ADummy::Hit(const FDamageInfo& DamageInfo)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Black, FString::Printf(TEXT("Damage : %f"), DamageInfo.Damage));
	}
}
