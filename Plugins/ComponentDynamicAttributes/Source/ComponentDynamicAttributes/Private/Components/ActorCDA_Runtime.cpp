// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/ActorCDA.h"
#include "ComponentDynamicAttributes.h"

FAttributeRuntimeDataCDA UActorCDA::GetAttribute(FGameplayTag Tag)
{
	int32 Index = INDEX_NONE;
	if (!TryGetAttributeIndex(Tag, Index))
	{
		return FAttributeRuntimeDataCDA{};
	}

	RecalculateAttributeIfNeeded(Tag, Index);
	return Attributes[Index];
}

float UActorCDA::GetCurrentValue(FGameplayTag Tag)
{
	int32 Index = INDEX_NONE;
	if (!TryGetAttributeIndex(Tag, Index))
	{
		return 0.0f;
	}

	RecalculateAttributeIfNeeded(Tag, Index);
	return Attributes[Index].CurrentValue;
}

void UActorCDA::RegisterAttribute(FGameplayTag Tag, const FAttributeRuntimeDataCDA& NewAttribute)
{
	if (!Tag.IsValid())
	{
		UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::RegisterAttribute - Invalid GameplayTag: %s"), *Tag.ToString());
		return;
	}

	int32* FoundIndex = AttributeIndex.Find(Tag);
	if (FoundIndex)
	{
		FAttributeRuntimeDataCDA& Data = Attributes[*FoundIndex];
		const float OldValue = Data.CurrentValue;
		Data = NewAttribute;
		if (Data.CachedMaxValue <= 0.0f)
		{
			Data.CachedMaxValue = FMath::Clamp(Data.BaseValue, Data.MinValue, Data.MaxValue);
		}
		else
		{
			Data.CachedMaxValue = FMath::Clamp(Data.CachedMaxValue, Data.MinValue, Data.MaxValue);
		}
		Data.CurrentValue = FMath::Clamp(Data.CurrentValue, Data.MinValue, Data.CachedMaxValue);

		if (Data.bNeedsRecalculation)
		{
			RecalculateAttributeIfNeeded(Tag, *FoundIndex);
		}
		else
		{
			BroadcastIfValueChanged(Tag, OldValue, Data.CurrentValue);
		}

		if (AttributeDefinitions.IsValidIndex(*FoundIndex))
		{
			FAttributeDefinitionCDA& Definition = AttributeDefinitions[*FoundIndex];
			Definition.AttributeTag = Tag;
			Definition.BaseValue = Data.BaseValue;
			Definition.MinValue = Data.MinValue;
			Definition.MaxValue = Data.MaxValue;
		}
	}
	else
	{
		const int32 NewIndex = Attributes.Add(NewAttribute);
		AttributeIndex.Add(Tag, NewIndex);

		FAttributeDefinitionCDA Definition;
		Definition.AttributeTag = Tag;
		Definition.BaseValue = NewAttribute.BaseValue;
		Definition.MinValue = NewAttribute.MinValue;
		Definition.MaxValue = NewAttribute.MaxValue;
		AttributeDefinitions.Add(Definition);

		FAttributeRuntimeDataCDA& AddedData = Attributes[NewIndex];
		AddedData.CachedMaxValue = FMath::Clamp(AddedData.BaseValue, AddedData.MinValue, AddedData.MaxValue);
		AddedData.CurrentValue = FMath::Clamp(AddedData.CurrentValue, AddedData.MinValue, AddedData.CachedMaxValue);

		if (AddedData.Modifiers.Num() > 0)
		{
			AddedData.bNeedsRecalculation = true;
		}

		if (AddedData.bNeedsRecalculation)
		{
			RecalculateAttributeIfNeeded(Tag, NewIndex);
		}
	}
}

bool UActorCDA::HasAttribute(FGameplayTag Tag) const
{
	return AttributeIndex.Contains(Tag);
}

void UActorCDA::RemoveAttribute(FGameplayTag Tag)
{
	int32 Index = INDEX_NONE;
	if (!TryGetAttributeIndex(Tag, Index))
	{
		UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::RemoveAttribute - GameplayTag not found: %s"), *Tag.ToString());
		return;
	}

	RemoveAttributeByIndex(Index);
}

void UActorCDA::RemoveAttributeByIndex(int32 Index)
{
	if (!Attributes.IsValidIndex(Index) || !AttributeDefinitions.IsValidIndex(Index))
	{
		return;
	}

	const FGameplayTag RemovedTag = AttributeDefinitions[Index].AttributeTag;
	const int32 LastIndex = Attributes.Num() - 1;

	Attributes.RemoveAtSwap(Index);
	AttributeDefinitions.RemoveAtSwap(Index);
	AttributeIndex.Remove(RemovedTag);

	if (Index != LastIndex && AttributeDefinitions.IsValidIndex(Index))
	{
		const FGameplayTag SwappedTag = AttributeDefinitions[Index].AttributeTag;
		AttributeIndex.FindOrAdd(SwappedTag) = Index;
	}
}

void UActorCDA::RemoveAllAttributes()
{
	if (!Attributes.IsEmpty())
	{
		Attributes.Reset();
		AttributeIndex.Reset();
		AttributeDefinitions.Reset();
	}
}
