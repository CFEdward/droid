// Copyright Eduard Ciofu


#include "Droid/Public/Characters/D_PlayerCharacter.h"
#include "AbilitySystemComponent.h"
#include "AbilitySystem/D_AttributeSet.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Player/D_PlayerState.h"

AD_PlayerCharacter::AD_PlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	GetCapsuleComponent()->InitCapsuleSize(42.f, 96.f);

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 540.f, 0.f);
	GetCharacterMovement()->JumpZVelocity = -500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeed = 500.f;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>("CameraBoom");
	CameraBoom->SetupAttachment(GetRootComponent());
	CameraBoom->TargetArmLength = 600.f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>("FollowCamera");
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
	
	Tags.Add(DroidTags::Player);
}

void AD_PlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);

	if (!IsValid(GetAbilitySystemComponent()) || !HasAuthority()) return;

	// Owner = PlayerState (holds the ASC), Avatar = this character (its physical representation)
	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(), this);
	OnASCInitialized.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());
	// This runs on every possession while the ASC stays on the PlayerState, so possessing again would grant the abilities
	// a second time. The respawn logic avoids this by reusing the same pawn
	GiveStartupAbilities();
	InitializeAttributes();
	
	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(UD_AttributeSet::GetHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);
}

void AD_PlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	if (!IsValid(GetAbilitySystemComponent())) return;

	// Clients have to set the actor info too, the server's call doesn't do it for them
	GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(), this);
	OnASCInitialized.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());
	
	GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(UD_AttributeSet::GetHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);
}

UAbilitySystemComponent* AD_PlayerCharacter::GetAbilitySystemComponent() const
{
	const AD_PlayerState* DPlayerState = Cast<AD_PlayerState>(GetPlayerState());
	if (!IsValid(DPlayerState)) return nullptr;

	return DPlayerState->GetAbilitySystemComponent();
}

UAttributeSet* AD_PlayerCharacter::GetAttributeSet() const
{
	const AD_PlayerState* DPlayerState = Cast<AD_PlayerState>(GetPlayerState());
	if (!IsValid(DPlayerState)) return nullptr;
	
	return DPlayerState->GetAttributeSet();
}
