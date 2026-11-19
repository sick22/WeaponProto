// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Dummy/Dummy.h"
#include "Barrel.generated.h"

UCLASS()
class WEAPONPROTO_API ABarrel : public ADummy
{
	GENERATED_BODY()
	
public:	
	ABarrel();

protected:
	virtual void BeginPlay() override;
	void Explode(const FDamageInfo& DamageInfo);
	
	UPROPERTY(EditAnywhere, Category = "Stats")
	float ExplosionRadius = 500.f;

	UPROPERTY(EditAnywhere, Category = "Stats")
	float ExplosionDamage = 50.f;

	UPROPERTY(EditAnywhere, Category = "Stats")
	float ExplodeDelay = 2.f;

	FTimerHandle ExplodeTimerHandle;

	virtual void Death(const FDamageInfo& DamageInfo) override;
};
