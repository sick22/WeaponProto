// Fill out your copyright notice in the Description page of Project Settings.


#include "Dummy/Dummy.h"
#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/SceneComponent.h"
#include "Component/HealthComponent.h"
#include "UI/HealthWidget.h"

// Sets default values
ADummy::ADummy()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	SetRootComponent(SceneRoot);

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(SceneRoot);
	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComponent"));
	WidgetComponent->SetupAttachment(SceneRoot);

	HealthComponent = CreateDefaultSubobject< UHealthComponent>(TEXT("HealthComponent"));
	
}

void ADummy::BeginPlay()
{
	Super::BeginPlay();

	if (IsValid(HealthComponent))
	{
	HealthComponent->OnDeath.AddDynamic(this, &ThisClass::Death);
	}
	UHealthWidget* HealthWidget = Cast<UHealthWidget>(WidgetComponent ->GetUserWidgetObject());
	if (!IsValid(HealthWidget)) return;
	HealthComponent->OnHealthChanged.AddDynamic(HealthWidget, &UHealthWidget::OnHealthChanged);

}

void ADummy::Death(const FDamageInfo& DamageInfo)
{
	Destroy();
}

void ADummy::Hit(const FDamageInfo& DamageInfo)
{
	if (!IsValid(HealthComponent)) return;
	HealthComponent->ApplyDamage(DamageInfo);
}
