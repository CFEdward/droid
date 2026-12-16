// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "D_GameplayAbility.generated.h"

/** Base class for the C++ abilities in the project. Adds an optional on screen debug message on activation. */
UCLASS()
class DROID_API UD_GameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	
	/** Enables debug output for this ability. Also read by child Blueprints to toggle their own debug output */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Droid|Debug")
	bool bDrawDebugs{ false };
	
protected:
	
	/** Runs the Blueprint activation logic (through Super), then prints the ability name if bDrawDebugs is set */
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
};
