// Copyright Eduard Ciofu

#include "AbilitySystem/D_AbilitySystemComponent.h"

#include "GameplayTags/D_Tags.h"

void UD_AbilitySystemComponent::OnGiveAbility(FGameplayAbilitySpec& AbilitySpec)
{
	Super::OnGiveAbility(AbilitySpec);
	
	if (!IsValid(AbilitySpec.Ability)) return;
	
	HandleAutoActivatedAbility(AbilitySpec);
}

void UD_AbilitySystemComponent::OnRep_ActivateAbilities()
{
	Super::OnRep_ActivateAbilities();
	
	// On clients, OnGiveAbility can run before the actor info (owner/avatar) is set, in which case the activation fails
	// Trying again here covers that. Abilities that are already running simply refuse the second activation
	// The lock is needed because activating an ability can add/remove abilities while we iterate over them
	ABILITYLIST_SCOPE_LOCK();
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		HandleAutoActivatedAbility(AbilitySpec);
	}
}

void UD_AbilitySystemComponent::SetAbilityLevel(const TSubclassOf<UGameplayAbility> AbilityClass, const int32 Level)
{
	if (IsValid(GetAvatarActor()) && !GetAvatarActor()->HasAuthority()) return;
	
	if (FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromClass(AbilityClass))
	{
		AbilitySpec->Level = Level;
		// Specs live in a fast array, so a change only replicates if the spec is marked dirty
		MarkAbilitySpecDirty(*AbilitySpec);
	}
}

void UD_AbilitySystemComponent::AddToAbilityLevel(const TSubclassOf<UGameplayAbility> AbilityClass, const int32 Level)
{
	if (IsValid(GetAvatarActor()) && !GetAvatarActor()->HasAuthority()) return;
	
	if (FGameplayAbilitySpec* AbilitySpec = FindAbilitySpecFromClass(AbilityClass))
	{
		AbilitySpec->Level += Level;
		// Specs live in a fast array, so a change only replicates if the spec is marked dirty
		MarkAbilitySpecDirty(*AbilitySpec);
	}
}

void UD_AbilitySystemComponent::HandleAutoActivatedAbility(const FGameplayAbilitySpec& AbilitySpec)
{
	for (const FGameplayTag& Tag : AbilitySpec.Ability->GetAssetTags())
	{
		if (Tag.MatchesTagExact(DTags::Abilities::ActivateOnGiven))
		{
			// Respects the ability's Net Execution Policy, so this can be called on both server and client
			TryActivateAbility(AbilitySpec.Handle);
			return;
		}
	}
}
