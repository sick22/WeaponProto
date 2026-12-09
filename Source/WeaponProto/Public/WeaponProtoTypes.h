#pragma once

#include "CoreMinimal.h"
#include "WeaponProtoTypes.generated.h"

UENUM(BlueprintType)
enum class EMatchState : uint8
{
	InProgress UMETA(DisplayName = "InProgress"),
	Victory UMETA(DisplayName = "Victory"),
	Defeat UMETA(DisplayName = "Defeat")
};

UENUM(BlueprintType)
enum class EWeaponState : uint8
{
	Unoccupied UMETA(DisplayName = "Unoccupied"),
	Firing UMETA(DisplayName = "Firing"),
	Reloading UMETA(DisplayName = "Reloading")
};

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FAmmoChanged, int32, CurrentAmmo, int32, ReserveAmmo);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FAmmoReload, EWeaponState, WeaponState);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMatchStateChanged, EMatchState, MatchState);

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