// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataTable.h"
#include "Engine/CurveTable.h"
#include "AttributeStructuresCDA.generated.h"

/**
 * Defines the type of attribute modifier operation.
 */
UENUM(BlueprintType)
enum class EAttributeModifierTypeCDA : uint8
{
	// Adds a flat value to the base value.
	Add,
	// Multiplies the result by a factor.
	Multiply,
	// Overrides the final value completely.
	Override
};

/**
 * Defines the type of attribute operation for editing values.
 */
UENUM(BlueprintType)
enum class EAttributeOperationCDA : uint8
{
	// Adds to the current value.
	Add,
	// Subtracts from the current value.
	Subtract,
	// Multiplies the current value.
	Multiply,
	// Divides the current value.
	Divide,
	// Sets the value directly.
	Set
};

/**
 * Represents a modifier that can be applied to an attribute.
 * Modifiers are processed in order: Add, Multiply, Override.
 */
USTRUCT(BlueprintType)
struct FAttributeModifierCDA
{
	GENERATED_BODY()

public:
	// The type of modification to apply.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	EAttributeModifierTypeCDA Type = EAttributeModifierTypeCDA::Add;

	// The value to apply based on the modifier type.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	float Value = 0.0f;

	// The source of this modifier, used for removal by source.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayTag Source;

	// Equality operator for modifier comparison.
	bool operator==(const FAttributeModifierCDA& Other) const
	{
		return Type == Other.Type && FMath::IsNearlyEqual(Value, Other.Value) && Source == Other.Source;
	}
};

/**
 * Runtime data for an attribute, containing current state and modifiers.
 * This struct holds the live state of an attribute during gameplay.
 */
USTRUCT(BlueprintType)
struct FAttributeRuntimeDataCDA
{
	GENERATED_BODY()

public:
	// The current value of the attribute, clamped between MinValue and CachedMaxValue.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	float CurrentValue = 0.0f;

	// The base value of the attribute before modifiers are applied.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	float BaseValue = 0.0f;

	// The minimum allowed value for this attribute.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	float MinValue = 0.0f;

	// The maximum allowed value for this attribute (hard cap).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	float MaxValue = 100.0f;

	// The cached maximum value after modifiers are applied.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Attribute")
	float CachedMaxValue = 0.0f;

	// Active modifiers applied to this attribute.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	TArray<FAttributeModifierCDA> Modifiers;

	// Internal flag indicating if the attribute needs recalculation.
	UPROPERTY()
	bool bNeedsRecalculation = true;
};

/**
 * Static definition of an attribute, used for initialization from data assets.
 * Contains the base configuration and scaling information.
 */
USTRUCT(BlueprintType)
struct FAttributeDefinitionCDA
{
	GENERATED_BODY()

public:
	// The gameplay tag that uniquely identifies this attribute.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	FGameplayTag AttributeTag;

	// The default base value for this attribute.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	float BaseValue = 0.0f;

	// The minimum allowed value for this attribute.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	float MinValue = 0.0f;

	// The maximum allowed value for this attribute (hard cap).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	float MaxValue = 100.0f;

	// Optional data table for level-based scaling of this attribute.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute|Scaling")
	TObjectPtr<UDataTable> LevelTable = nullptr;

	// Optional curve table for continuous scaling of this attribute.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute|Scaling")
	TObjectPtr<UCurveTable> CurveTable = nullptr;
};

/**
 * Row structure for level-based attribute scaling in data tables.
 */
USTRUCT(BlueprintType)
struct FAttributeLevelRowCDA : public FTableRowBase
{
	GENERATED_BODY()

public:
	// The level at which this value applies.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	int32 Level = 1;

	// The base value of the attribute at this level.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	float BaseValue = 0.0f;

	// The minimum allowed value at this level.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	float MinValue = 0.0f;

	// The maximum allowed value at this level.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute")
	float MaxValue = 100.0f;
};
