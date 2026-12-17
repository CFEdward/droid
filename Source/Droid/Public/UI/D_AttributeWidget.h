// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/D_AttributeSet.h"
#include "Blueprint/UserWidget.h"
#include "D_AttributeWidget.generated.h"

/**
 * Base class for widgets that display an attribute together with its maximum, e.g. a health bar
 *
 * The widget doesn't bind to anything by itself,
 * UD_WidgetComponent finds it and calls OnAttributeChange
 */
UCLASS(Abstract)
class DROID_API UD_AttributeWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	
	/**
	 * Reads the current values of both attributes and passes them to BP_OnAttributeChange
	 *
	 * @param Pair			Attribute (key) and its maximum (value)
	 * @param AttributeSet	Set to read the values from
	 */
	void OnAttributeChange(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair, const UD_AttributeSet* AttributeSet);
	
	/** Whether this widget displays exactly this pair of attributes */
	bool MatchesAttributes(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const;
	
	/** Implement to update the visuals. Called once with the initial values, then every time the attribute changes */
	UFUNCTION(BlueprintImplementableEvent, meta = (DisplayName = "On Attribute Change"))
	void BP_OnAttributeChange(float NewValue, float NewMaxValue);
	
	/** Attribute to display. Must match a key in UD_WidgetComponent::AttributeMap */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Droid|Attributes")
	FGameplayAttribute Attribute;
	
	/** Maximum of the attribute. Must match the value for that key in UD_WidgetComponent::AttributeMap */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Droid|Attributes")
	FGameplayAttribute MaxAttribute;

	/** If true, the widget is collapsed while the attribute is at its maximum */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Droid|Attributes")
	bool bHideWhenFull{false};
};
