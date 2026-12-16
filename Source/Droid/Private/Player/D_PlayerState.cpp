// Copyright Eduard Ciofu


#include "Player/D_PlayerState.h"
#include "AbilitySystem/D_AbilitySystemComponent.h"
#include "AbilitySystem/D_AttributeSet.h"

AD_PlayerState::AD_PlayerState()
{
	// The PlayerState has a low update frequency by default, which would delay attributes, tags and abilities on clients
	SetNetUpdateFrequency(100.f);

	AbilitySystemComponent = CreateDefaultSubobject<UD_AbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	// Mixed: full Gameplay Effect info for the owning client (needed for prediction and for cooldown/cost info),
	// minimal info for everyone else. Requires the Controller as the owner of the ASC's owner, which is true for a PlayerState
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);
	
	AttributeSet = CreateDefaultSubobject<UD_AttributeSet>("AttributeSet");
}

UAbilitySystemComponent* AD_PlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}
