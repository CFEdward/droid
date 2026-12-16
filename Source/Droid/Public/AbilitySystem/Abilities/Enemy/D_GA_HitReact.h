// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/D_GameplayAbility.h"
#include "D_GA_HitReact.generated.h"

/**
 * Base class for the enemy hit react abilities
 *
 * Computes the vectors needed to find out which side the enemy was hit from. The Blueprint child waits for
 * DTags.Events.Enemy.HitReact, calls CacheHitDirectionVectors with the event's instigator, then uses
 * UD_BlueprintLibrary::GetHitDirection to choose the reaction
 */
UCLASS()
class DROID_API UD_GA_HitReact : public UD_GameplayAbility
{
	GENERATED_BODY()
	
public:
	
	/**
	 * Fills AvatarForward and ToInstigator
	 *
	 * @param Instigator	Actor that caused the hit. Must be valid
	 */
	UFUNCTION(BlueprintCallable, Category = "Droid|Abilities")
	void CacheHitDirectionVectors(AActor* Instigator);
	
	/** Forward vector of the avatar (the enemy that was hit) at the time of the hit */
	UPROPERTY(BlueprintReadOnly, Category = "Droid|Abilities")
	FVector AvatarForward;
	
	/** Normalized direction from the avatar to the instigator at the time of the hit */
	UPROPERTY(BlueprintReadOnly, Category = "Droid|Abilities")
	FVector ToInstigator;
};
