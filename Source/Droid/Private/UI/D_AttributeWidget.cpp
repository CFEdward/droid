// Copyright Eduard Ciofu


#include "UI/D_AttributeWidget.h"

void UD_AttributeWidget::OnAttributeChange(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair, const UD_AttributeSet* AttributeSet)
{
	const float AttributeValue = Pair.Key.GetNumericValue(AttributeSet);
	const float MaxAttributeValue = Pair.Value.GetNumericValue(AttributeSet);

	BP_OnAttributeChange(AttributeValue, MaxAttributeValue);

	// After the BP event, so its visibility changes can't override this
	if (bHideWhenFull)
	{
		const bool bIsFull = AttributeValue >= MaxAttributeValue;
		SetVisibility(bIsFull ? ESlateVisibility::Collapsed : ESlateVisibility::HitTestInvisible);
	}
}

bool UD_AttributeWidget::MatchesAttributes(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const
{
	return Attribute == Pair.Key && MaxAttribute == Pair.Value;
}
