// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/ActorCDA.h"
#include "ComponentDynamicAttributes.h"

bool UActorCDA::TryGetAttributeIndex(FGameplayTag Tag, int32& OutIndex) const
{
	if (!Tag.IsValid())
	{
		UE_LOG(LogComponentDynamicAttributes, VeryVerbose, TEXT("ActorCDA::TryGetAttributeIndex - Invalid GameplayTag: %s"), *Tag.ToString());
		return false;
	}

	const int32* FoundIndex = AttributeIndex.Find(Tag);
	if (!FoundIndex)
	{
		UE_LOG(LogComponentDynamicAttributes, VeryVerbose, TEXT("ActorCDA::TryGetAttributeIndex - GameplayTag not found: %s"), *Tag.ToString());
		return false;
	}

	if (!Attributes.IsValidIndex(*FoundIndex))
	{
		UE_LOG(LogComponentDynamicAttributes, VeryVerbose, TEXT("ActorCDA::TryGetAttributeIndex - Invalid index for tag: %s"), *Tag.ToString());
		return false;
	}

	OutIndex = *FoundIndex;
	return true;
}

const FAttributeDefinitionCDA* UActorCDA::GetAttributeDefinition(FGameplayTag Tag) const
{
	const int32* FoundIndex = AttributeIndex.Find(Tag);
	if (!FoundIndex)
	{
		return nullptr;
	}

	if (!AttributeDefinitions.IsValidIndex(*FoundIndex))
	{
		return nullptr;
	}

	return &AttributeDefinitions[*FoundIndex];
}

void UActorCDA::RecalculateAttributeIfNeeded(FGameplayTag Tag, int32 Index)
{
	if (!Attributes.IsValidIndex(Index))
	{
		return;
	}

	FAttributeRuntimeDataCDA& Data = Attributes[Index];
	if (!Data.bNeedsRecalculation)
	{
		return;
	}

	const float OldValue = Data.CurrentValue;

	float AddSum = 0.0f;
	float MultiplyProduct = 1.0f;
	bool bHasOverride = false;
	float OverrideValue = 0.0f;

	for (const FAttributeModifierCDA& Modifier : Data.Modifiers)
	{
		switch (Modifier.Type)
		{
		case EAttributeModifierTypeCDA::Add:
			AddSum += Modifier.Value;
			break;
		case EAttributeModifierTypeCDA::Multiply:
			MultiplyProduct *= Modifier.Value;
			break;
		case EAttributeModifierTypeCDA::Override:
			bHasOverride = true;
			OverrideValue = Modifier.Value;
			break;
		default:
			break;
		}
	}

	float FinalValue = (Data.BaseValue + AddSum) * MultiplyProduct;
	if (bHasOverride)
	{
		FinalValue = OverrideValue;
	}

	const float NewMax = FMath::Clamp(FinalValue, Data.MinValue, Data.MaxValue);
	Data.CachedMaxValue = NewMax;
	Data.CurrentValue = FMath::Clamp(Data.CurrentValue, Data.MinValue, Data.CachedMaxValue);
	Data.bNeedsRecalculation = false;

	BroadcastIfValueChanged(Tag, OldValue, Data.CurrentValue);
}

void UActorCDA::ApplyOperation(float& TargetValue, EAttributeOperationCDA Operation, float Value) const
{
	switch (Operation)
	{
	case EAttributeOperationCDA::Add:
		TargetValue += Value;
		break;
	case EAttributeOperationCDA::Subtract:
		TargetValue -= Value;
		break;
	case EAttributeOperationCDA::Multiply:
		TargetValue *= Value;
		break;
	case EAttributeOperationCDA::Divide:
		if (FMath::IsNearlyZero(Value))
		{
			UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::ApplyOperation - Divide by zero."));
			return;
		}
		TargetValue /= Value;
		break;
	case EAttributeOperationCDA::Set:
		TargetValue = Value;
		break;
	default:
		break;
	}
}

void UActorCDA::BroadcastIfValueChanged(FGameplayTag Tag, float OldValue, float NewValue)
{
	if (!FMath::IsNearlyEqual(OldValue, NewValue))
	{
		OnAttributeChangedCDA.Broadcast(Tag, OldValue, NewValue);
	}
}
