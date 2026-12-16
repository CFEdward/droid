// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/D_GameplayAbility.h"
#include "D_GA_Primary.generated.h"

/**
 * Base class for the player's primary ability
 *
 * Holds the hit box settings, which the Blueprint child uses with UD_BlueprintLibrary::HitBoxOverlapTest,
 * and notifies the actors that were hit. Damage is applied in the Blueprint
 */
UCLASS()
class DROID_API UD_GA_Primary : public UD_GameplayAbility
{
	GENERATED_BODY()
	
public:
	
	/**
	 * Sends DTags.Events.Enemy.HitReact to every actor, with this ability's avatar as the instigator
	 *
	 * @param ActorsHit	Actors to notify. Each of them is expected to have an Ability System Component
	 */
	UFUNCTION(BlueprintCallable, Category = "Droid|Abilities")
	void SendHitReactEventToActors(const TArray<AActor*>& ActorsHit);
	
private:
	
	/** Radius of the spherical hit box */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Droid|Abilities", meta = (AllowPrivateAccess = "true"))
	float HitBoxRadius{ 100.f };
	
	/** How far in front of the avatar the hit box is centered */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Droid|Abilities", meta = (AllowPrivateAccess = "true"))
	float HitBoxForwardOffset{ 200.f };
	
	/** How far above the avatar's location the hit box is centered */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Droid|Abilities", meta = (AllowPrivateAccess = "true"))
	float HitBoxElevationOffset{ 20.f };
};
