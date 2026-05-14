// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/ActorCDA.h"
#include "ComponentDynamicAttributes.h"

void UActorCDA::EditCurrentValue(FGameplayTag Tag, EAttributeOperationCDA Operation, float Value)
{
	int32 Index = INDEX_NONE;
	if (!TryGetAttributeIndex(Tag, Index))
	{
		return;
	}

	RecalculateAttributeIfNeeded(Tag, Index);
	FAttributeRuntimeDataCDA& Data = Attributes[Index];

	const float OldValue = Data.CurrentValue;
	ApplyOperation(Data.CurrentValue, Operation, Value);
	Data.CurrentValue = FMath::Clamp(Data.CurrentValue, Data.MinValue, Data.CachedMaxValue);
	BroadcastIfValueChanged(Tag, OldValue, Data.CurrentValue);
}

void UActorCDA::EditBaseValue(FGameplayTag Tag, EAttributeOperationCDA Operation, float Value)
{
	int32 Index = INDEX_NONE;
	if (!TryGetAttributeIndex(Tag, Index))
	{
		return;
	}

	FAttributeRuntimeDataCDA& Data = Attributes[Index];
	ApplyOperation(Data.BaseValue, Operation, Value);
	Data.bNeedsRecalculation = true;
	RecalculateAttributeIfNeeded(Tag, Index);

	if (AttributeDefinitions.IsValidIndex(Index))
	{
		AttributeDefinitions[Index].BaseValue = Data.BaseValue;
	}
}

void UActorCDA::EditMinValue(FGameplayTag Tag, EAttributeOperationCDA Operation, float Value)
{
	int32 Index = INDEX_NONE;
	if (!TryGetAttributeIndex(Tag, Index))
	{
		return;
	}

	FAttributeRuntimeDataCDA& Data = Attributes[Index];
	ApplyOperation(Data.MinValue, Operation, Value);

	if (Data.MinValue > Data.MaxValue)
	{
		Data.MaxValue = Data.MinValue;
	}

	Data.bNeedsRecalculation = true;
	RecalculateAttributeIfNeeded(Tag, Index);

	if (AttributeDefinitions.IsValidIndex(Index))
	{
		FAttributeDefinitionCDA& Definition = AttributeDefinitions[Index];
		Definition.MinValue = Data.MinValue;
		Definition.MaxValue = Data.MaxValue;
	}
}

void UActorCDA::EditMaxValue(FGameplayTag Tag, EAttributeOperationCDA Operation, float Value)
{
	int32 Index = INDEX_NONE;
	if (!TryGetAttributeIndex(Tag, Index))
	{
		return;
	}

	FAttributeRuntimeDataCDA& Data = Attributes[Index];
	ApplyOperation(Data.MaxValue, Operation, Value);

	if (Data.MaxValue < Data.MinValue)
	{
		Data.MinValue = Data.MaxValue;
	}

	Data.bNeedsRecalculation = true;
	RecalculateAttributeIfNeeded(Tag, Index);

	if (AttributeDefinitions.IsValidIndex(Index))
	{
		FAttributeDefinitionCDA& Definition = AttributeDefinitions[Index];
		Definition.MinValue = Data.MinValue;
		Definition.MaxValue = Data.MaxValue;
	}
}

void UActorCDA::AddModifier(FGameplayTag Tag, const FAttributeModifierCDA& Modifier)
{
	int32 Index = INDEX_NONE;
	if (!TryGetAttributeIndex(Tag, Index))
	{
		return;
	}

	FAttributeRuntimeDataCDA& Data = Attributes[Index];
	Data.Modifiers.Add(Modifier);
	Data.bNeedsRecalculation = true;
}

bool UActorCDA::RemoveModifier(FGameplayTag Tag, const FAttributeModifierCDA& Modifier)
{
	int32 Index = INDEX_NONE;
	if (!TryGetAttributeIndex(Tag, Index))
	{
		return false;
	}

	FAttributeRuntimeDataCDA& Data = Attributes[Index];
	const int32 RemovedCount = Data.Modifiers.RemoveSingle(Modifier);
	if (RemovedCount > 0)
	{
		Data.bNeedsRecalculation = true;
		return true;
	}

	return false;
}

void UActorCDA::RemoveModifiersFromSource(FGameplayTag Source)
{
	if (!Source.IsValid())
	{
		UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::RemoveModifiersFromSource - Invalid Source tag."));
		return;
	}

	for (FAttributeRuntimeDataCDA& Data : Attributes)
	{
		bool bRemovedAny = false;
		for (int32 ModifierIndex = Data.Modifiers.Num() - 1; ModifierIndex >= 0; --ModifierIndex)
		{
			if (Data.Modifiers[ModifierIndex].Source == Source)
			{
				Data.Modifiers.RemoveAt(ModifierIndex);
				bRemovedAny = true;
			}
		}

		if (bRemovedAny)
		{
			Data.bNeedsRecalculation = true;
		}
	}
}
