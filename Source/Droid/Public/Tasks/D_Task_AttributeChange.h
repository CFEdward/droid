// Copyright Eduard Ciofu

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "D_Task_AttributeChange.generated.h"

struct FOnAttributeChangeData;

/** Blueprint version of the ASC's attribute change delegate */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnAttributeChanged, FGameplayAttribute, Attribute, float, NewValue, float, OldValue);

/**
 * Async Blueprint node that fires every time an attribute changes, until it's ended
 *
 * ExposedAsyncProxy adds the AsyncTask output pin to the node. Keeps a reference to it and calls EndTask when the listener
 * goes away (e.g. in OnEndAbility), as the task doesn't end by itself
 */
UCLASS(BlueprintType, meta = (ExposedAsyncProxy = AsyncTask))
class DROID_API UD_Task_AttributeChange : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()
	
public:
	
	/**
	 * Starts listening for changes of an attribute. Doesn't fire for the current value, only for later changes
	 *
	 * @param AbilitySystemComponent	ASC that has the attribute
	 * @param Attribute					Attribute to listen for
	 * @return							The task, or null if the ASC isn't valid
	 */
	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly = "true"))
	static UD_Task_AttributeChange* ListenForAttributeChange(UAbilitySystemComponent* AbilitySystemComponent, FGameplayAttribute Attribute);
	
	/** Bound to the ASC, forwards the change to OnAttributeChanged */
	void AttributeChanged(const FOnAttributeChangeData& Data);
	
	/** Stops listening and lets the task be garbage collected */
	UFUNCTION(BlueprintCallable)
	void EndTask();
	
	/** Execution pin of the node, fired on every change */
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChanged OnAttributeChanged;
	
private:
	
	/** Weak, so the task doesn't keep the ASC alive */
	TWeakObjectPtr<UAbilitySystemComponent> ASC;
	FGameplayAttribute AttributeToListenFor;
};
