// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "D_BaseCharacter.h"
#include "D_PlayerCharacter.generated.h"

class UCameraComponent;
class USpringArmComponent;

/**
 * Player controlled character. Its Ability System Component and Attribute Set live on AD_PlayerState, so that ability
 * state isn't tied to the pawn. The PlayerState is the ASC's owner, this character is the avatar
 *
 * The ASC is only reachable once the PlayerState is available, so it's initialized in two places:
 * PossessedBy on the server and OnRep_PlayerState on clients
 */
UCLASS()
class DROID_API AD_PlayerCharacter : public AD_BaseCharacter
{
	GENERATED_BODY()

public:

	AD_PlayerCharacter();
	
	/** Returns the ASC of the PlayerState. Null until the PlayerState is available */
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
	
	/** Returns the Attribute Set of the PlayerState. Null until the PlayerState is available */
	virtual UAttributeSet* GetAttributeSet() const override;
	
	/** Server side ASC setup: actor info, startup abilities, attributes and health binding */
	virtual void PossessedBy(AController* NewController) override;
	
	/** Client side ASC setup: actor info and health binding. Abilities and attribute values replicate from the server */
	virtual void OnRep_PlayerState() override;
	
private:

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<USpringArmComponent> CameraBoom;
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<UCameraComponent> FollowCamera;
};
