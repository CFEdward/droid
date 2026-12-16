// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "D_BlueprintLibrary.generated.h"

struct FGameplayTag;
struct FGameplayEventData;
class UGameplayEffect;

/** Side of the target that was hit, from the target's point of view. */
UENUM(BlueprintType)
enum class EHitDirection : uint8
{
	Left,
	Right,
	Front,
	Back
};

/** Result of UD_BlueprintLibrary::FindClosestActorWithTag. */
USTRUCT(BlueprintType)
struct FClosestActorWithTagResult
{
	GENERATED_BODY()
	
	/** Closest actor, or null if none was found. */
	UPROPERTY(BlueprintReadWrite)
	TWeakObjectPtr<AActor> Actor;
	
	/** Distance to the actor. Only meaningful if Actor is valid. */
	UPROPERTY(BlueprintReadWrite)
	float Distance{ 0.f };
};

/** Functions shared by the gameplay abilities: hit detection, hit direction, targeting, damage and knockback. */
UCLASS()
class DROID_API UD_BlueprintLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	
	/**
	 * Finds the living characters inside of a sphere placed relative to the avatar. The avatar itself is ignored.
	 *
	 * @param AvatarActor				Actor performing the attack
	 * @param HitBoxRadius				Radius of the sphere
	 * @param HitBoxForwardOffset		Distance from the avatar along its forward vector
	 * @param HitBoxElevationOffset	Distance from the avatar along the world up vector
	 * @param bDrawDebugs				Draws the sphere and marks everything it overlapped
	 * @return							Characters hit, without duplicates. Not filtered by team
	 */
	UFUNCTION(BlueprintCallable, Category = "Droid|Abilities")
	static TArray<AActor*> HitBoxOverlapTest(AActor* AvatarActor, float HitBoxRadius, float HitBoxForwardOffset = 0.f, float HitBoxElevationOffset = 0.f, bool bDrawDebugs = false);
	
	/** Draws the hit box in red and a green sphere above every overlapped actor, for 3 seconds. */
	static void DrawHitBoxOverlapDebugs(const UObject* WorldContextObject, const TArray<FOverlapResult>& OverlapResults, const FVector& HitBoxLocation, float HitBoxRadius);
	
	/**
	 * Finds which side of the target faces the instigator.
	 * Front and Back each cover 60 degrees to either side of the forward/backward axis, Left and Right cover what's in between.
	 *
	 * @param TargetForward	Forward vector of the target, normalized
	 * @param ToInstigator		Direction from the target to the instigator, normalized
	 */
	UFUNCTION(BlueprintPure)
	static EHitDirection GetHitDirection(const FVector& TargetForward, const FVector& ToInstigator);
	
	/** Converts a hit direction to a name, e.g. to use as a montage section name. */
	UFUNCTION(BlueprintPure)
	static FName GetHitDirectionName(const EHitDirection& HitDirection);
	
	/**
	 * Finds the closest living character with an actor tag (not a Gameplay Tag).
	 * Iterates over all actors in the world, so avoid calling it every frame.
	 *
	 * @param Avatar		Only used to get the world, isn't excluded from the search
	 * @param Origin		Location to measure distances from
	 * @param Tag			Actor tag to look for, e.g. DroidTags::Player
	 * @param SearchRange	Characters further away than this are ignored
	 */
	UFUNCTION(BlueprintCallable)
	static FClosestActorWithTagResult FindClosestActorWithTag(AActor* Avatar, const FVector& Origin, const FName& Tag, float SearchRange);
	
	/**
	 * Damages a character and notifies it with a Gameplay Event. Despite the name, it works on any living AD_BaseCharacter.
	 * Call it on the server.
	 *
	 * The event is sent before the damage is applied. Unless overridden, it's DTags.Events.Player.Death if the damage is enough
	 * to kill the target, and DTags.Events.Player.HitReact otherwise.
	 *
	 * The effect is created by the target's own ASC, so the target also counts as the effect's instigator. The attacker is only
	 * known through Payload.Instigator, and won't receive DTags.Events.KillScored for kills made with this function.
	 *
	 * @param Target					Character to damage
	 * @param DamageEffect				Effect to apply. Its Health modifier must use Set By Caller with DataTag
	 * @param Payload					Event data. OptionalObject is overwritten with OptionalParticleSystem
	 * @param DataTag					Set By Caller tag that the effect reads the damage from
	 * @param Damage					Positive amount, it's negated before being passed to the effect
	 * @param EventTagOverride			Event to send instead of HitReact/Death. Pass DTags.None (not an empty tag) for no override
	 * @param OptionalParticleSystem	Particle system for the receiver to use, sent as Payload.OptionalObject
	 */
	UFUNCTION(BlueprintCallable)
	static void SendDamageEventToPlayer(AActor* Target, const TSubclassOf<UGameplayEffect>& DamageEffect, UPARAM(ref) FGameplayEventData& Payload, const FGameplayTag& DataTag, float Damage, const FGameplayTag& EventTagOverride, UObject* OptionalParticleSystem = nullptr);
	
	/** Calls SendDamageEventToPlayer for each target, with the same parameters. */
	UFUNCTION(BlueprintCallable)
	static void SendDamageEventToPlayers(TArray<AActor*> Targets, const TSubclassOf<UGameplayEffect>& DamageEffect, UPARAM(ref) FGameplayEventData& Payload, const FGameplayTag& DataTag, float Damage, const FGameplayTag& EventTagOverride, UObject* OptionalParticleSystem = nullptr);
	
	/**
	 * Launches characters up and away from the avatar. The force is LaunchForceMagnitude up to InnerRadius, then decreases
	 * linearly to 0 at OuterRadius. Enemies also stop moving until they land. Call it on the server.
	 *
	 * Stops and returns an empty array as soon as it finds an actor that isn't a Character, the ones before it are still launched.
	 *
	 * @param AvatarActor				Center of the knockback
	 * @param HitActors				Characters to launch
	 * @param InnerRadius				Distance up to which the full force is applied
	 * @param OuterRadius				Distance beyond which characters aren't affected
	 * @param LaunchForceMagnitude		Launch speed at full force
	 * @param RotationAngle			Launch angle above the ground, in degrees
	 * @param bDrawDebugs				Prints the force and draws the launch direction
	 * @return							HitActors unchanged, including the ones that were out of range
	 */
	UFUNCTION(BlueprintCallable, Category = "Droid|Abilities")
	static TArray<AActor*> ApplyKnockback(AActor* AvatarActor, const TArray<AActor*>& HitActors, float InnerRadius, float OuterRadius, float LaunchForceMagnitude, float RotationAngle = 45.f, bool bDrawDebugs = false);
};
