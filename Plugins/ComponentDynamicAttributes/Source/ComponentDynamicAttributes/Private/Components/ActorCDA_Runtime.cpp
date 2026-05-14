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

void UActorCDA::RegisterAttribute(FName AttributeName, const FAttributeRuntimeDataCDA& NewAttribute)
{
	const FGameplayTag Tag = FGameplayTag::RequestGameplayTag(AttributeName);

	// Build a definition using runtime values so RegisterAttributeInternal can keep definitions in sync
	FAttributeDefinitionCDA Definition;
	Definition.AttributeTag = Tag;
	Definition.BaseValue = NewAttribute.BaseValue;
	Definition.MinValue = NewAttribute.MinValue;
	Definition.MaxValue = NewAttribute.MaxValue;

	// Procedural registration should override existing by default (preserve previous behavior)
	RegisterAttributeInternal(Tag, NewAttribute, Definition, true);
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
