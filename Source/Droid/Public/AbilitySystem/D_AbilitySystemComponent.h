// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "D_AbilitySystemComponent.generated.h"

/**
 * Project Ability System Component (ASC), used by both players and enemies
 *
 * Adds two things on top of the engine ASC:
 *  - Abilities with the DTags.DAbilities.ActivateOnGiven asset tag activate themselves as soon as they are granted
 *    This is how passive "listener" abilities (wait for an event, wait for health change etc.) are started
 *  - Blueprint helpers for changing the level of an ability that has already been granted.
 *
 * Where it lives: on the PlayerState for players, on the Character itself for enemies
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class DROID_API UD_AbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

protected:
	
	/** Called on the server when an ability is granted, and on the owning client when the granted spec replicates. Auto activates tagged abilities */
	virtual void OnGiveAbility(FGameplayAbilitySpec& AbilitySpec) override;
	
	/** Client only: called whenever the list of granted abilities replicates. Retries auto activation */
	virtual void OnRep_ActivateAbilities() override;
	
	/**
	 * Sets the level of an already granted ability. Server only: does nothing on clients, or if the ability isn't granted
	 * The new level replicates to the owning client
	 *
	 * @param AbilityClass	Exact class the ability was granted with
	 * @param Level			New level
	 */
	UFUNCTION(BlueprintCallable, Category = "Droid|Abilities")
	void SetAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level);
	
	/**
	 * Adds to the level of an already granted ability. Same rules as SetAbilityLevel
	 *
	 * @param AbilityClass	Exact class the ability was granted with
	 * @param Level			Amount to add to the current level (not the target level)
	 */
	UFUNCTION(BlueprintCallable, Category = "Droid|Abilities")
	void AddToAbilityLevel(TSubclassOf<UGameplayAbility> AbilityClass, int32 Level = 1);
	
private:
	
	/** Tries to activate the ability if it has the ActivateOnGiven asset tag */
	void HandleAutoActivatedAbility(const FGameplayAbilitySpec& AbilitySpec);
};
