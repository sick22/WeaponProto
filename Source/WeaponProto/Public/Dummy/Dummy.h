// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/HitInterface.h"
#include "Dummy.generated.h"

class USceneComponent;
class UStaticMeshComponent;

UCLASS()
class WEAPONPROTO_API ADummy : public AActor, public IHitInterface
{
	GENERATED_BODY()
	
public:	
	ADummy();
	virtual void Hit(const FDamageInfo& DamageInfo) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<USceneComponent> DummyRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> DummyMesh;
};
