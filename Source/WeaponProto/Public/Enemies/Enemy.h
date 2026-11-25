// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interfaces/HitInterface.h"
#include "Enemy.generated.h"

class UCombatComponent;
class UHealthComponent;
class UPatrolComponent;
class UWidgetComponent;

UCLASS()
class WEAPONPROTO_API AEnemy : public ACharacter, public IHitInterface
{
	GENERATED_BODY()

public:
	AEnemy();

	virtual void Hit(const FDamageInfo& DamageInfo) override;

protected:
	virtual void BeginPlay() override;

	void SetupUI();

	UFUNCTION()
	void Death(const FDamageInfo& DamageInfo);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UCombatComponent> Combat;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UHealthComponent> HealthComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	TObjectPtr<UPatrolComponent> PatrolComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "UI|Health")
	TObjectPtr<UWidgetComponent> WidgetComponent;
};
