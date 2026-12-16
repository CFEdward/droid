// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "D_PlayerState.generated.h"

class UAttributeSet;
class UAbilitySystemComponent;

/**
 * Owns the player's Ability System Component and Attribute Set, so they persist independently of the pawn
 * AD_PlayerCharacter is the avatar and forwards its getters to this class
 */
UCLASS()
class DROID_API AD_PlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	
	AD_PlayerState();
	
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	FORCEINLINE UAttributeSet* GetAttributeSet() const { return AttributeSet; }
	
private:

	/** Its actor info is set by AD_PlayerCharacter */
	UPROPERTY(VisibleAnywhere, Category = "Droid|Abilities")
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	/** Registered automatically with the ASC, because it's a subobject of the same actor */
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;
};
