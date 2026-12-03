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
	FVector HitLocation = FVector::ZeroVector;
	UPROPERTY()
	FVector EventLocation = FVector::ZeroVector;
	UPROPERTY()
	TObjectPtr<AActor> Victim;

};