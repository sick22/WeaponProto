// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/Enemy.h"
#include "Components/CapsuleComponent.h"
#include "Component/CombatComponent.h"
#include "Component/HealthComponent.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UI/HealthWidget.h"

AEnemy::AEnemy()
{
	PrimaryActorTick.bCanEverTick = false;

	Combat = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComponent"));
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));

	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComponent"));
	WidgetComponent->SetupAttachment(RootComponent);
}

void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	SetupUI();
	HealthComponent->OnDeath.AddDynamic(this, &ThisClass::Death);
	if (!IsValid(Combat)) return;
	Combat->StartFire();
}

void AEnemy::Hit(const FDamageInfo& DamageInfo)
{
	if (!IsValid(HealthComponent)) return;
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Red, TEXT("HITTSSTSTT"));
	}
	HealthComponent->OnHealthChanged(DamageInfo);
}

void AEnemy::SetupUI()
{
	if (IsValid(WidgetComponent) && IsValid(HealthComponent)) {
		UHealthWidget* HealthWidget = Cast<UHealthWidget>(WidgetComponent->GetWidget());
		if (!IsValid(HealthWidget)) return;
		HealthComponent->HealthChanged.AddDynamic(HealthWidget, &UHealthWidget::OnHealthChanged);
	}
}

void AEnemy::Death(const FDamageInfo& DamageInfo)
{
	Combat->StopFire();
	GetCharacterMovement()->DisableMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetCollisionProfileName(TEXT("Ragdoll"));
	GetMesh()->SetSimulatePhysics(true);

	SetLifeSpan(5.f);
}
