// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/ActorCDA.h"
#include "ComponentDynamicAttributes.h"

void UActorCDA::InitializeAttributes()
{
	AttributeIndex.Reset();
	Attributes.Reset();
	AttributeDefinitions.Reset();

	if (RegisteredAttributeAssets.IsEmpty())
	{
		return;
	}

	int32 TotalDefinitions = 0;
	for (const TObjectPtr<UAttributesDataAssetCDA>& DataAsset : RegisteredAttributeAssets)
	{
		if (IsValid(DataAsset))
		{
			TotalDefinitions += DataAsset->Attributes.Num();
		}
	}

	Attributes.Reserve(TotalDefinitions);
	AttributeDefinitions.Reserve(TotalDefinitions);

	for (const TObjectPtr<UAttributesDataAssetCDA>& DataAsset : RegisteredAttributeAssets)
	{
		if (!IsValid(DataAsset))
		{
			UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::InitializeAttributes - Invalid AttributesDataAsset."));
			continue;
		}

		if (DataAsset->Attributes.IsEmpty())
		{
			continue;
		}

		for (const FAttributeDefinitionCDA& Definition : DataAsset->Attributes)
		{
			AddAttributeDefinition(Definition);
		}
	}
}

void UActorCDA::AddAttributeDefinition(const FAttributeDefinitionCDA& Definition)
{
	if (!Definition.AttributeTag.IsValid())
	{
		UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::AddAttributeDefinition - Invalid GameplayTag."));
		return;
	}

	if (AttributeIndex.Contains(Definition.AttributeTag))
	{
		UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::AddAttributeDefinition - Duplicate GameplayTag found: %s. Skipping."), *Definition.AttributeTag.ToString());
		return;
	}

	const int32 NewIndex = Attributes.AddDefaulted();
	AttributeIndex.Add(Definition.AttributeTag, NewIndex);
	AttributeDefinitions.Add(Definition);

	FAttributeRuntimeDataCDA& RuntimeData = Attributes[NewIndex];
	RuntimeData.BaseValue = Definition.BaseValue;
	RuntimeData.MinValue = Definition.MinValue;
	RuntimeData.MaxValue = Definition.MaxValue;
	RuntimeData.CachedMaxValue = FMath::Clamp(Definition.BaseValue, Definition.MinValue, Definition.MaxValue);
	RuntimeData.CurrentValue = RuntimeData.CachedMaxValue;
	RuntimeData.Modifiers.Reset();
	RuntimeData.bNeedsRecalculation = false;
}
