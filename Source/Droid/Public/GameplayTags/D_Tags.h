#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

/**
 * Native Gameplay Tags, for tags that are used from C++. They are defined in D_Tags.cpp
 * Tags that are only used in Blueprint are in Config/DefaultGameplayTags.ini
 *
 * DTags.Abilities		Asset tags that identify abilities, used to activate them by tag
 * DTags.Events			Gameplay Events, sent with SendGameplayEventToActor and received with Wait Gameplay Event
 * DTags.SetByCaller	Keys for the Set By Caller magnitudes of Gameplay Effects
 */
namespace DTags
{
	/** Explicit "no tag" value, e.g. for the EventTagOverride parameter of the damage functions. Not the same as an empty tag */
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(None);
}

namespace DTags::Abilities
{
	/** Abilities with this asset tag activate as soon as they are granted, see UD_AbilitySystemComponent */
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(ActivateOnGiven);
	/** Player abilities (Primary, Secondary, Tertiary), activated from input by AD_PlayerController */
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Primary);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Secondary);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Tertiary);
}

namespace DTags::Events
{
	/** Sent to the instigator of the effect that brought an actor's Health to 0. Payload.Instigator is the actor that was killed */
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(KillScored);
}

namespace DTags::Events::Player
{
	/** Sent to a character that is about to take non lethal damage, see UD_BlueprintLibrary::SendDamageEventToPlayer */
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReact);
	/** Sent to a character that is about to take lethal damage, see UD_BlueprintLibrary::SendDamageEventToPlayer */
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Death);
}

namespace DTags::Events::Enemy
{
	/** Sent to an enemy that was hit by a player. Payload.Instigator is the player character */
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(HitReact);
	/** Sent to an enemy when its attack ended or was interrupted (e.g. landed after a knockback). Its search ability waits for it */
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(EndAttack);
}

namespace DTags::SetByCaller
{
	/** Damage of AD_Projectile */
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(Projectile);
}