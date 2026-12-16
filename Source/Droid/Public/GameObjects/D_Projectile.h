// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "D_Projectile.generated.h"

class UGameplayEffect;
class UProjectileMovementComponent;

/**
 * Replicated projectile that damages the first living player it overlaps, then destroys itself
 * Set its Owner to the attacker when spawning: the owner is passed as the instigator of the damage event
 */
UCLASS()
class DROID_API AD_Projectile : public AActor
{
	GENERATED_BODY()

public:

	AD_Projectile();
	
	/** Plays the impact effects for any overlapped actor, on every machine. Damage is only applied on the server, and only to living players */
	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	
	/** Damage dealt on hit, as a positive number. Passed to DamageEffect as a Set By Caller magnitude */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Droid|Damage", meta = (ExposeOnSpawn, ClampMin = "0.0"))
	float Damage{ 10.f };
	
protected:
	
	/** Implemented in Blueprint to play the cosmetic effects of an impact */
	UFUNCTION(BlueprintImplementableEvent, Category = "Droid|Projectile")
	void SpawnImpactEffects();
	
private:
	
	UPROPERTY(VisibleAnywhere, Category = "Droid|Projectile")
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;

	/** Instant effect that applies the damage. Its Health modifier must use Set By Caller with the DTags.SetByCaller.Projectile tag */
	UPROPERTY(EditDefaultsOnly, Category = "Droid|Damage")
	TSubclassOf<UGameplayEffect> DamageEffect;
};
