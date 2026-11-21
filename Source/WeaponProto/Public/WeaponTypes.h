#pragma once

#include "CoreMinimal.h"
#include "WeaponTypes.generated.h"

UENUM(BlueprintType)
enum class EWeaponState : uint8
{
	Unoccupied UMETA(DisplayName = "Unoccupied"),
	Firing UMETA(DisplayName = "Firing"),
	Reloading UMETA(DisplayName = "Reloading")
};

USTRUCT(BlueprintType)
struct FDamageInfo
{
	GENERATED_BODY()

public:

	UPROPERTY()
	float Damage = 0.f;
	UPROPERTY()
	TObjectPtr<AActor> DamageCauser;
	UPROPERTY()
	TObjectPtr<APawn> Instigator;
	UPROPERTY()
	TObjectPtr<APawn> Victim;

};