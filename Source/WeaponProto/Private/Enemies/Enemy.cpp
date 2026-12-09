// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemies/Enemy.h"
#include "Components/CapsuleComponent.h"
#include "Component/CombatComponent.h"
#include "Component/HealthComponent.h"
#include "Component/PatrolComponent.h"
#include "Components/WidgetComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/AISense_Damage.h"
#include "Interfaces/GameRulesInterface.h"
#include "UI/HealthWidget.h"

AEnemy::AEnemy()
{
	PrimaryActorTick.bCanEverTick = false;

	Combat = CreateDefaultSubobject<UCombatComponent>(TEXT("CombatComponent"));
	HealthComponent = CreateDefaultSubobject<UHealthComponent>(TEXT("HealthComponent"));
	PatrolComponent = CreateDefaultSubobject<UPatrolComponent>(TEXT("PatrolComponent"));

	WidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("WidgetComponent"));
	WidgetComponent->SetupAttachment(RootComponent);
}

void AEnemy::BeginPlay()
{
	Super::BeginPlay();
	
	if (!IsValid(GetWorld())) return;
	IGameRulesInterface* GameRulesInterface = Cast<IGameRulesInterface>(GetWorld()->GetAuthGameMode());
	if (GameRulesInterface)
	{
		GameRulesInterface->OnEnemySpawned();
	}

	SetupUI();
	if (!IsValid(HealthComponent)) return;
	HealthComponent->OnDeath.AddDynamic(this, &ThisClass::Death);
}

void AEnemy::Hit(const FDamageInfo& DamageInfo)
{
	if (!IsValid(HealthComponent)) return;
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 1.f, FColor::Red, TEXT("HITTSSTSTT"));
	}
	HealthComponent->ApplyDamage(DamageInfo);
	
	if (IsValid(GetController()))
	{
		UAISense_Damage::ReportDamageEvent
		(
			GetWorld(),
			this, 
			DamageInfo.Instigator, 
			DamageInfo.Damage, 
			DamageInfo.EventLocation, 
			DamageInfo.HitLocation
		);
	}
}

void AEnemy::SetupUI()
{
	if (IsValid(WidgetComponent) && IsValid(HealthComponent)) {
		UHealthWidget* HealthWidget = Cast<UHealthWidget>(WidgetComponent->GetUserWidgetObject());
		if (!IsValid(HealthWidget)) return;
		HealthComponent->OnHealthChanged.AddDynamic(HealthWidget, &UHealthWidget::OnHealthChanged);
	}
}

void AEnemy::Death(const FDamageInfo& DamageInfo)
{
	if (IsValid(Combat))
	{
 		Combat->StopFire();
	}
	if (IsValid(GetWorld()))
	{
		IGameRulesInterface* GameRulesInterface = Cast<IGameRulesInterface>(GetWorld()->GetAuthGameMode());
		if (GameRulesInterface)
		{
			GameRulesInterface->OnEnemyDied();
		}
	}
	DetachFromControllerPendingDestroy();
	GetCharacterMovement()->DisableMovement();
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GetMesh()->SetCollisionProfileName(TEXT("Ragdoll"));
	GetMesh()->SetSimulatePhysics(true);

	SetLifeSpan(5.f);
}
