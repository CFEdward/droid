// Copyright Eduard Ciofu


#include "Characters/D_EnemyCharacter.h"
#include "AbilitySystem/D_AbilitySystemComponent.h"
#include "AbilitySystem/D_AttributeSet.h"
#include "Runtime/AIModule/Classes/AIController.h"
#include "GameplayTags/D_Tags.h"

AD_EnemyCharacter::AD_EnemyCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	AbilitySystemComponent = CreateDefaultSubobject<UD_AbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	// Minimal: active Gameplay Effects aren't replicated, but tags, cues and attributes still are
	// Enough for AI, since no client owns an enemy and needs to predict its effects
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
	
	AttributeSet = CreateDefaultSubobject<UD_AttributeSet>("AttributeSet");
}

void AD_EnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (!IsValid(GetAbilitySystemComponent())) return;

	// The enemy is both the owner and the avatar. Must be done on server and clients, before anything else uses the ASC
	AbilitySystemComponent->InitAbilityActorInfo(this, this);
	OnASCInitialized.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());
	
	if (!HasAuthority()) return;

	GiveStartupAbilities();
	InitializeAttributes();
	
	// Only bound on the server, clients get the result through the replicated alive state
	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(UD_AttributeSet::GetHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);
}

UAbilitySystemComponent* AD_EnemyCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void AD_EnemyCharacter::StopMovementUntilLanded()
{
	bIsBeingLaunched = true;
	AAIController* AIController = GetController<AAIController>();
	if (!IsValid(AIController)) return;
	AIController->StopMovement();
	
	LandedDelegate.AddUniqueDynamic(this, &ThisClass::EnableMovementOnLanded);
}

void AD_EnemyCharacter::HandleDeath()
{
	Super::HandleDeath();
	
	AAIController* AIController = GetController<AAIController>();
	if (!IsValid(AIController)) return;
	AIController->StopMovement();
}

void AD_EnemyCharacter::EnableMovementOnLanded(const FHitResult& HitResult)
{
	bIsBeingLaunched = false;
	LandedDelegate.RemoveAll(this);
	
	// The launch interrupted whatever the enemy was doing, so let the search ability continue
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this, DTags::Events::Enemy::EndAttack, FGameplayEventData());
}
