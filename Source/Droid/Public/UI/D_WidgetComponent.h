// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Components/WidgetComponent.h"
#include "D_WidgetComponent.generated.h"

class UAbilitySystemComponent;
class UD_AttributeSet;
class UD_AbilitySystemComponent;
class AD_BaseCharacter;

/**
 * Widget component that connects the attributes of its owner to the UD_AttributeWidgets it displays
 * The owner must be an AD_BaseCharacter
 *
 * The ASC and the attributes may not be ready on BeginPlay (especially on clients), so binding happens in steps:
 *  1. wait for the ASC and Attribute Set to exist		(AD_BaseCharacter::OnASCInitialized)
 *  2. wait for the attributes to have their values		(UD_AttributeSet::OnAttributesInitialized)
 *  3. bind every matching widget to its attribute		(BindToAttributeChanges)
 * Steps that are already done are skipped
 */
UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class DROID_API UD_WidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()
	
public:
	
	virtual void BeginPlay() override;

protected:
	
	/** Attributes to listen to: key = attribute, value = its maximum (e.g. Health -> MaxHealth) */
	UPROPERTY(EditAnywhere)
	TMap<FGameplayAttribute, FGameplayAttribute> AttributeMap;
	
private:
	
	/** Caches the owner, its ASC and its Attribute Set. The last two can still be null at this point */
	void InitAbilitySystemData();
	
	/** Whether both the ASC and the Attribute Set are available */
	bool IsASCInitialized() const;
	
	/** Binds the widgets now if the attributes are initialized, or as soon as they are */
	void InitAttributeDelegate();
	
	/**
	 * Updates the widget with the current values, then again every time the attribute changes
	 * Only changes of the key attribute are tracked: changing just the maximum doesn't update the widget
	 *
	 * @return	False if the widget was bound, true if it was skipped (not a UD_AttributeWidget, or it displays other attributes)
	 */
	bool BindWidgetToAttributeChanges(UWidget* WidgetObject, const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const;

	/** Called when the owner's ASC becomes available after BeginPlay */
	UFUNCTION()
	void OnASCInitialized(UAbilitySystemComponent* ASC, UAttributeSet* AS);
	
	/** Binds the displayed widget and all the widgets in its tree, for every pair in AttributeMap */
	UFUNCTION()
	void BindToAttributeChanges();
	
	/** Weak, because this component doesn't own any of these */
	TWeakObjectPtr<AD_BaseCharacter> DroidCharacter;
	TWeakObjectPtr<UD_AbilitySystemComponent> AbilitySystemComponent;
	TWeakObjectPtr<UD_AttributeSet> AttributeSet;
};
