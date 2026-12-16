// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "D_PlayerController.generated.h"

struct FGameplayTag;
struct FInputActionValue;
class UInputAction;
class UInputMappingContext;

/**
 * Binds Enhanced Input to movement and abilities
 * Abilities are activated by Gameplay Tag, so this class doesn't need to know which ability classes the character has
 */
UCLASS()
class DROID_API AD_PlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	
	virtual void SetupInputComponent() override;
	
private:

	void Jump();
	void StopJumping();
	void Look(const FInputActionValue& Value);
	void Move(const FInputActionValue& Value);

	/** Ability input. Each one activates the ability with the matching DTags.Abilities tag */
	void Primary();
	void Secondary();
	void Tertiary();
	
	/** Whether the controlled pawn is a living AD_BaseCharacter. False if there is no pawn */
	bool IsAlive() const;
	
	/**
	 * Tries to activate all the granted abilities that have the tag in their asset tags. Does nothing if the character is dead
	 * Costs, cooldowns and blocking tags are checked by the ability itself
	 */
	void ActivateAbility(const FGameplayTag& AbilityTag) const;
	
	UPROPERTY(EditDefaultsOnly, Category = "Droid|Input")
	TArray<TObjectPtr<UInputMappingContext>> InputMappingContexts;
	
	UPROPERTY(EditDefaultsOnly, Category = "Droid|Input|Movement")
	TObjectPtr<UInputAction> JumpAction;
	UPROPERTY(EditDefaultsOnly, Category = "Droid|Input|Movement")
	TObjectPtr<UInputAction> LookAction;
	UPROPERTY(EditDefaultsOnly, Category = "Droid|Input|Movement")
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY(EditDefaultsOnly, Category = "Droid|Input|Abilities")
	TObjectPtr<UInputAction> PrimaryAction;
	UPROPERTY(EditDefaultsOnly, Category = "Droid|Input|Abilities")
	TObjectPtr<UInputAction> SecondaryAction;
	UPROPERTY(EditDefaultsOnly, Category = "Droid|Input|Abilities")
	TObjectPtr<UInputAction> TertiaryAction;
};
