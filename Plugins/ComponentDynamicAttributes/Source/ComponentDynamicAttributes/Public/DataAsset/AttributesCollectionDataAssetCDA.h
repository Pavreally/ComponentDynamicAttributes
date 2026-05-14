// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "AttributesDataAssetCDA.h"
#include "AttributesCollectionDataAssetCDA.generated.h"

/**
 * Data asset containing a collection of Attribute Data Assets.
 */
UCLASS()
class COMPONENTDYNAMICATTRIBUTES_API UAttributesCollectionDataAssetCDA : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	TArray<TObjectPtr<UAttributesDataAssetCDA>> AttributeAssets;
};
