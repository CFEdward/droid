// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/Character.h"
#include "D_BaseCharacter.generated.h"

namespace DroidTags
{
	/** Actor tag (not a Gameplay Tag) carried by player characters, so that they can be found with FindClosestActorWithTag */
	extern DROID_API const FName Player;
}

struct FOnAttributeChangeData;
class UAttributeSet;
class UGameplayEffect;
class UGameplayAbility;

/**
 * Base class for all characters that use the Gameplay Ability System
 *
 * Contains everything that doesn't depend on where the ASC lives: granting startup abilities, initializing attributes,
 * and the alive/dead state. Child classes own (or point to) the ASC and Attribute Set, and are responsible for:
 *  1. overriding GetAbilitySystemComponent() and GetAttributeSet()
 *  2. calling InitAbilityActorInfo, then broadcasting OnASCInitialized (server and clients)
 *  3. calling GiveStartupAbilities and InitializeAttributes (server only)
 *  4. binding OnHealthChanged to the Health attribute
 *
 * See AD_PlayerCharacter (ASC on the PlayerState) and AD_EnemyCharacter (ASC on the character)
 */
UCLASS(Abstract)
class DROID_API AD_BaseCharacter : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:

	AD_BaseCharacter();
	
	/** Passes the ASC and the Attribute Set of this character */
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FASCInitializedDelegate, UAbilitySystemComponent*, ASC, UAttributeSet*, AS);
	
	/**
	 * Broadcast on server and clients once the ASC has its actor info. Attributes may not have their starting values
	 * yet, using UD_AttributeSet::OnAttributesInitialized for that
	 */
	UPROPERTY(BlueprintAssignable)
	FASCInitializedDelegate OnASCInitialized;
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	
	/** Returns null here, child classes must override it */
	FORCEINLINE virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override { return nullptr; }
	
	/**
	 * Marks the character as alive again. Attributes are not restored, should call BP_ResetAttributes for that.
	 * Must be called on the server, so that the alive state replicates
	 */
	UFUNCTION(BlueprintCallable, Category = "Droid|Death", meta = (DisplalyName = "Handle Respawn"))
	virtual void BP_HandleRespawn();
	
	/** Applies ResetAttributesEffect to this character, e.g. when respawning */
	UFUNCTION(BlueprintCallable, Category = "Droid|Attributes", meta = (DisplayName = "Reset Attributes"))
	void BP_ResetAttributes() const;
	
	/** Returns null here, child classes must override it */
	virtual UAttributeSet* GetAttributeSet() const { return nullptr; }
	FORCEINLINE bool IsAlive() const { return bAlive; }
	FORCEINLINE void SetAlive(const bool bAliveStatus) { bAlive = bAliveStatus; }

protected:

	/** Grants all StartupAbilities at level 1. Server only, as abilities can only be granted by the server */
	void GiveStartupAbilities();
	
	/**
	 * Applies InitializeAttributesEffect, then marks the Attribute Set as initialized. Server only
	 * The ASC must be valid and have its actor info set
	 */
	void InitializeAttributes() const;
	
	/** Bound by child classes to the change delegate of the Health attribute. Calls HandleDeath when Health reaches 0 */
	void OnHealthChanged(const FOnAttributeChangeData& AttributeChangeData);
	
	/**
	 * Marks the character as dead
	 * This only handles the state, the death ability is activated separately in Blueprint
	 */
	virtual void HandleDeath();
	
private:

	/**
	 * Abilities granted when the ASC is initialized.
	 * Those with the DTags.Abilities.ActivateOnGiven asset tag also activate right away
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Droid|Abilities")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;
	
	/** Instant effect which sets the starting value of every attribute */
	UPROPERTY(EditDefaultsOnly, Category = "Droid|Effects")
	TSubclassOf<UGameplayEffect> InitializeAttributesEffect;
	
	/** Instant effect which restores the attributes when respawning. Required if BP_ResetAttributes is used */
	UPROPERTY(EditDefaultsOnly, Category = "Droid|Effects")
	TSubclassOf<UGameplayEffect> ResetAttributesEffect;
	
	/**
	 * Whether the character is alive. Dead characters can't use abilities through input and are ignored by
	 * hit box tests, target searches and damage events
	 */
	UPROPERTY(BlueprintReadOnly, Replicated, meta = (AllowPrivateAccess = "true"))
	bool bAlive{ true };
};
