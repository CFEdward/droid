// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "D_AttributeSet.generated.h"

/** Fired once the attributes hold their starting values and are safe to read */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FAttributesInitialized);

/**
 * Attributes shared by players and enemies: Health and Mana, each with a Max version
 *
 * Every attribute follows the same pattern:
 *  - a replicated FGameplayAttributeData property
 *  - an OnRep function which tells the ASC about the replicated value, so that prediction and change delegates work on clients
 *  - ATTRIBUTE_ACCESSORS_BASIC, which generates GetXAttribute(), GetX(), SetX() and InitX()
 *
 * When adding an attribute, also have to register it in GetLifetimeReplicatedProps and set its value in the initialize/reset effects
 *
 * Starting values come from a Gameplay Effect (see AD_BaseCharacter::InitializeAttributes), not from this class
 * Values are not clamped here, so nothing in C++ stops Health from going below 0 or above MaxHealth
 */
UCLASS()
class DROID_API UD_AttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
public:
	
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	/**
	 * Called after an instant (or periodic) effect changed the base value of an attribute
	 * Sends DTags.Events.KillScored to the instigator of the effect when Health reaches 0
	 */
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
	
	/**
	 * Marks the attributes as initialized and notifies listeners. Called on the server right after the initialize effect was applied
	 * Clients are notified through OnRep_AttributesInitialized. Only the first call has an effect
	 */
	void PostAttributesInitialized();
	
	/**
	 * Broadcast on server and clients when attributes are initialized.
	 * Check bAttributesInitialized before binding: if it's already true, this won't fire again
	 */
	UPROPERTY(BlueprintAssignable)
	FAttributesInitialized OnAttributesInitialized;
	
	/** True once the starting values have been applied */
	UPROPERTY(ReplicatedUsing = OnRep_AttributesInitialized)
	bool bAttributesInitialized{ false };
	UFUNCTION()
	void OnRep_AttributesInitialized();
	
	/** Current health */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health)
	FGameplayAttributeData Health;
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldValue);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Health);
	
	/** Maximum health, displayed together with Health in the UI */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;
	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, MaxHealth);
	
	/** Current mana, spent through the cost effects of abilities */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Mana)
	FGameplayAttributeData Mana;
	UFUNCTION()
	void OnRep_Mana(const FGameplayAttributeData& OldValue);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, Mana);
	
	/** Maximum mana, displayed together with Mana in the UI */
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxMana)
	FGameplayAttributeData MaxMana;
	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldValue);
	ATTRIBUTE_ACCESSORS_BASIC(ThisClass, MaxMana);
};
