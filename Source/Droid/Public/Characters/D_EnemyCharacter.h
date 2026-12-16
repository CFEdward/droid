// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "D_BaseCharacter.h"
#include "D_EnemyCharacter.generated.h"

class UAttributeSet;

/**
 * AI controlled character that owns its Ability System Component and Attribute Set
 *
 * Unlike players, enemies don't need their ability state to outlive the pawn, so the ASC is on the character itself,
 * which is both the owner and the avatar. The AI settings below are read by the enemy abilities in Blueprint
 */
UCLASS()
class DROID_API AD_EnemyCharacter : public AD_BaseCharacter
{
	GENERATED_BODY()

public:

	AD_EnemyCharacter();
	
	/** Initializes the ASC on server and clients, then grants abilities and initializes attributes on the server */
	virtual void BeginPlay() override;
	
	FORCEINLINE virtual UAttributeSet* GetAttributeSet() const override { return AttributeSet; }
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	/**
	 * Stops AI movement and sets bIsBeingLaunched until the character lands. Used when launching the enemy (e.g. knockback).
	 * Called on the server, as clients don't have the AI Controller needed to stop the movement and detect the landing
	 */
	void StopMovementUntilLanded();
	
	/** How close the enemy moves to its target */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Droid|AI")
	float AcceptanceRadius{ 500.f };
	
	/** Lower limit in seconds of the random delay before attacking,  */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Droid|AI")
	float MinAttackDelay{ .1f };
	
	/** Upper limit in seconds of the random delay before attacking */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Droid|AI")
	float MaxAttackDelay{ .5f };
	
	/** True from the moment the enemy is launched until it lands */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Droid|AI")
	bool bIsBeingLaunched{ false };

	/** Maximum distance at which the enemy can find a target */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Droid|AI")
	float SearchRange{ 1000.f };
	
protected:
	
	/** Also stops AI movement */
	virtual void HandleDeath() override;
	
private:
	
	/**
	 * Bound to LandedDelegate by StopMovementUntilLanded. Clears bIsBeingLaunched and sends DTags.Events.Enemy.EndAttack
	 * to itself, which the enemy's search ability waits for
	 */
	UFUNCTION()
	void EnableMovementOnLanded(const FHitResult& HitResult);

	/** Owned by the enemy */
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	/** Registered automatically with the ASC because it's a subobject of the same actor */
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;
};
