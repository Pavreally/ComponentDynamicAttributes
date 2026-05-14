// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/ActorCDA.h"
#include "ComponentDynamicAttributes.h"

void UActorCDA::InitializeAttributes()
{
	// Rebuild runtime attributes from configured assets/collections.
	RebuildAttributesFromAssets();
}

void UActorCDA::AddAttributeDefinition(const FAttributeDefinitionCDA& Definition)
{
	if (!Definition.AttributeTag.IsValid())
	{
		UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::AddAttributeDefinition - Invalid GameplayTag."));
		return;
	}
	// Delegate to the unified registration pipeline. Do not manipulate runtime arrays here.
	FAttributeRuntimeDataCDA RuntimeData;
	RuntimeData.BaseValue = Definition.BaseValue;
	RuntimeData.MinValue = Definition.MinValue;
	RuntimeData.MaxValue = Definition.MaxValue;
	RuntimeData.CachedMaxValue = FMath::Clamp(Definition.BaseValue, Definition.MinValue, Definition.MaxValue);
	RuntimeData.CurrentValue = RuntimeData.CachedMaxValue;
	RuntimeData.Modifiers.Reset();
	RuntimeData.bNeedsRecalculation = false;

	if (!RegisterAttributeInternal(Definition.AttributeTag, RuntimeData, Definition, false))
	{
		UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::AddAttributeDefinition - Duplicate GameplayTag found: %s. Skipping."), *Definition.AttributeTag.ToString());
	}
}

void UActorCDA::RebuildAttributesFromAssets()
{
	AttributeIndex.Reset();
	Attributes.Reset();
	AttributeDefinitions.Reset();

	// Count total definitions to reserve arrays
	int32 TotalDefinitions = 0;

	for (const TObjectPtr<UAttributesCollectionDataAssetCDA>& Collection : RegisteredAttributeCollections)
	{
		if (!IsValid(Collection))
		{
			continue;
		}

		for (const TObjectPtr<UAttributesDataAssetCDA>& Asset : Collection->AttributeAssets)
		{
			if (IsValid(Asset))
			{
				TotalDefinitions += Asset->Attributes.Num();
			}
		}
	}

	for (const TObjectPtr<UAttributesDataAssetCDA>& DataAsset : RegisteredAttributeAssets)
	{
		if (IsValid(DataAsset))
		{
			TotalDefinitions += DataAsset->Attributes.Num();
		}
	}

	Attributes.Reserve(TotalDefinitions);
	AttributeDefinitions.Reserve(TotalDefinitions);

	// Register collections first
	for (const TObjectPtr<UAttributesCollectionDataAssetCDA>& Collection : RegisteredAttributeCollections)
	{
		if (!IsValid(Collection))
		{
			continue;
		}

		RegisterAttributesFromCollection(Collection, false);
	}

	// Then register single assets
	for (const TObjectPtr<UAttributesDataAssetCDA>& DataAsset : RegisteredAttributeAssets)
	{
		if (!IsValid(DataAsset))
		{
			UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::RebuildAttributesFromAssets - Invalid AttributesDataAsset."));
			continue;
		}

		RegisterAttributesFromDataAsset(DataAsset, false);
	}
}

void UActorCDA::RegisterAttributesFromDataAsset(UAttributesDataAssetCDA* DataAsset, bool bOverrideExisting)
{
	if (!IsValid(DataAsset))
	{
		return;
	}

	for (const FAttributeDefinitionCDA& Definition : DataAsset->Attributes)
	{
		FAttributeRuntimeDataCDA RuntimeData;

		RuntimeData.BaseValue = Definition.BaseValue;
		RuntimeData.MinValue = Definition.MinValue;
		RuntimeData.MaxValue = Definition.MaxValue;

		RuntimeData.CachedMaxValue = FMath::Clamp(Definition.BaseValue, Definition.MinValue, Definition.MaxValue);
		RuntimeData.CurrentValue = RuntimeData.CachedMaxValue;

		RegisterAttributeInternal(Definition.AttributeTag, RuntimeData, Definition, bOverrideExisting);
	}
}

void UActorCDA::RegisterAttributesFromCollection(UAttributesCollectionDataAssetCDA* Collection, bool bOverrideExisting)
{
	if (!IsValid(Collection))
	{
		return;
	}

	for (const TObjectPtr<UAttributesDataAssetCDA>& Asset : Collection->AttributeAssets)
	{
		if (!IsValid(Asset))
		{
			continue;
		}

		RegisterAttributesFromDataAsset(Asset.Get(), bOverrideExisting);
	}
}
