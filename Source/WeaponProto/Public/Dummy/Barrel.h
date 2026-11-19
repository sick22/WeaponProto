// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/HitInterface.h"
#include "Barrel.generated.h"

class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class WEAPONPROTO_API ABarrel : public AActor, public IHitInterface
{
	GENERATED_BODY()
	
public:	
	ABarrel();
	virtual void Hit(const FDamageInfo& DamageInfo) override;

protected:
	virtual void BeginPlay() override;
	void Boom(const FDamageInfo& DamageInfo);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> BarrelRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> BarrelMesh;
	
	UPROPERTY(EditAnywhere, Category = "Stats")
	float DamageRadius = 500.f;

	UPROPERTY(EditAnywhere, Category = "Stats")
	float BaseDamage = 50.f;

	UPROPERTY(EditAnywhere, Category = "Stats")
	float TriggerDamage = 20.f;

	UPROPERTY(EditAnywhere, Category = "Stats")
	float ExploreDelay = 2.f;

	bool bExplore = true;

	FTimerHandle ExploreTimerHandle;

};
