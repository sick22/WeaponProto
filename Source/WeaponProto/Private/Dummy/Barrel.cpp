// Fill out your copyright notice in the Description page of Project Settings.


#include "Dummy/Barrel.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "TimerManager.h"

ABarrel::ABarrel()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ABarrel::BeginPlay()
{
	Super::BeginPlay();

}



void ABarrel::Explode(FDamageInfo DamageInfo)
{
	UWorld* World = GetWorld();
	
	if (!IsValid(World)) return;

	TArray<FOverlapResult> OutOverlaps;
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	World->OverlapMultiByChannel
	(
		OutOverlaps,
		GetActorLocation(),
		FQuat::Identity,
		ECollisionChannel::ECC_Visibility,
		FCollisionShape::MakeSphere(ExplosionRadius),
		Params
	);

	DrawDebugSphere(World, GetActorLocation(), ExplosionRadius, 32, FColor::Purple, false, 5.f);

	FDamageInfo NewDamageInfo;
	NewDamageInfo.Damage = ExplosionDamage;
	NewDamageInfo.Instigator = DamageInfo.Instigator;
	NewDamageInfo.DamageCauser = this;

	TSet<AActor*> DamagedActors;
	for (const FOverlapResult& Result : OutOverlaps)
	{
		AActor* HitActor = Result.GetActor();
		if (!IsValid(HitActor) || DamagedActors.Contains(HitActor)) continue;

		if (IHitInterface* HitInterface = Cast<IHitInterface>(HitActor))
		{
			DamagedActors.Add(HitActor);
			HitInterface->Hit(NewDamageInfo);
		}
	}

	Destroy();
}

void ABarrel::Death(const FDamageInfo& DamageInfo)
{
	GetWorldTimerManager().SetTimer
	(
		ExplodeTimerHandle,
		FTimerDelegate::CreateUObject(this, &ThisClass::Explode, DamageInfo), // 뎅글링 레퍼런스 Explode params 체크하기
		ExplodeDelay,
		false
	);
}
