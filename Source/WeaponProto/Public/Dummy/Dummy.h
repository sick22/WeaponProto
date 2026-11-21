// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interfaces/HitInterface.h"
#include "Dummy.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class UHealthComponent;
class UWidgetComponent;
class UHealthWidget;

UCLASS()
class WEAPONPROTO_API ADummy : public AActor, public IHitInterface
{
	GENERATED_BODY()
	
public:	
	ADummy();
	virtual void Hit(const FDamageInfo& DamageInfo) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> MeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
	TObjectPtr<UHealthComponent> HealthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
	TObjectPtr<UWidgetComponent> WidgetComponent;

	UFUNCTION()
	virtual void Death(const FDamageInfo& DamageInfo);
};
