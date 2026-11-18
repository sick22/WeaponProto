// Fill out your copyright notice in the Description page of Project Settings.


#include "Dummy/Barrel.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneComponent.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "Kismet/KismetSystemLibrary.h"
#include "DrawDebugHelpers.h"
#include "TimerManager.h"


ABarrel::ABarrel()
{
	PrimaryActorTick.bCanEverTick = false;

	BarrelRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(BarrelRoot);
	BarrelMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BarrelMesh"));
	BarrelMesh->SetupAttachment(BarrelRoot);

}

void ABarrel::BeginPlay()
{
	Super::BeginPlay();
	
}

void ABarrel::Hit(const FDamageInfo& DamageInfo)
{
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Black, FString::Printf(TEXT("Barrel : %f"), DamageInfo.Damage));
	}
	if (DamageInfo.Damage > TriggerDamage && bExplore == true)
	{
		bExplore = false;
		GetWorldTimerManager().SetTimer
		(
			ExploreTimerHandle,
			[this, DamageInfo]() 
			{
				Boom(DamageInfo);
			}, 
			ExploreDelay, false
		);
	}
}

void ABarrel::Boom(const FDamageInfo& DamageInfo)
{
	
	TArray<FOverlapResult> OutOverlaps;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	GetWorld()->OverlapMultiByChannel
	(
		OutOverlaps,
		GetActorLocation(),
		FQuat::Identity,
		ECollisionChannel::ECC_Visibility,
		FCollisionShape::MakeSphere(DamageRadius),
		Params
	);
	
	DrawDebugSphere(GetWorld(), GetActorLocation(), DamageRadius, 32 , FColor::Purple, false, 5.f);

	//중복 제거 및 인터페이스 전송
	FDamageInfo NewDamageInfo;
	NewDamageInfo.Damage = BaseDamage;
	NewDamageInfo.Instigator = DamageInfo.Instigator;
	NewDamageInfo.DamageCauser = this;

	for (const FOverlapResult& Result : OutOverlaps)
	{
		AActor* HitActor = Result.GetActor();
		IDamageable* Damageable = Cast<IDamageable>(HitActor);
		if (Damageable)
		{
			Damageable->Hit(NewDamageInfo);
		}
	}
}
