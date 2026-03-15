// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "Structures/AttributeStructuresCDA.h"
#include "AttributesDataAssetCDA.generated.h"

/**
 * Data asset containing static attribute definitions.
 * Used to initialize attributes in the ActorAttributesComponentCDA.
 * Multiple data assets can be combined for complex attribute setups.
 */
UCLASS()
class COMPONENTDYNAMICATTRIBUTES_API UAttributesDataAssetCDA : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	// Array of attribute definitions contained in this data asset.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attributes")
	TArray<FAttributeDefinitionCDA> Attributes;
};
