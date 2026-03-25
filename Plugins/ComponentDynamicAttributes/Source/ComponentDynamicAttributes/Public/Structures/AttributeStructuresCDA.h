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
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Operation applied by this modifier (Add, Multiply, Override)"))
	EAttributeModifierTypeCDA Type = EAttributeModifierTypeCDA::Add;

	// The value to apply based on the modifier type.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Numeric operand used by the modifier"))
	float Value = 0.0f;

	// The source of this modifier, used for removal by source.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Source tag used to identify and remove modifiers from a given source"))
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
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Current runtime value of the attribute (after modifiers)") )
	float CurrentValue = 0.0f;

	// The base value of the attribute before modifiers are applied.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Base value used as the starting point for modifier application") )
	float BaseValue = 0.0f;

	// The minimum allowed value for this attribute.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Minimum clamp for the attribute's value") )
	float MinValue = 0.0f;

	// The maximum allowed value for this attribute (hard cap).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Maximum clamp for the attribute's value (hard cap)") )
	float MaxValue = 100.0f;

	// The cached maximum value after modifiers are applied.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Attribute", meta = (ToolTip = "Cached computed maximum after applying modifiers") )
	float CachedMaxValue = 0.0f;

	// Active modifiers applied to this attribute.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "List of active modifiers affecting this attribute") )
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
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Gameplay tag used to identify this attribute") )
	FGameplayTag AttributeTag;

	// The default base value for this attribute.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Default base value used at initialization") )
	float BaseValue = 0.0f;

	// The minimum allowed value for this attribute.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Minimum clamp for this attribute") )
	float MinValue = 0.0f;

	// The maximum allowed value for this attribute (hard cap).
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Maximum clamp for this attribute (hard cap)") )
	float MaxValue = 100.0f;

	// Optional data table for level-based scaling of this attribute.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute|Scaling", meta = (ToolTip = "Data table mapping level -> base/min/max values") )
	TObjectPtr<UDataTable> LevelTable = nullptr;

	// Optional curve table for continuous scaling of this attribute.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute|Scaling", meta = (ToolTip = "Curve table used for continuous scaling by level") )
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
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Row level for level-based scaling") )
	int32 Level = 1;

	// The base value of the attribute at this level.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Base value for this level") )
	float BaseValue = 0.0f;

	// The minimum allowed value at this level.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Minimum at this level") )
	float MinValue = 0.0f;

	// The maximum allowed value at this level.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Maximum at this level") )
	float MaxValue = 100.0f;
};
