// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "DataAsset/AttributesDataAssetCDA.h"
#include "DataAsset/AttributesCollectionDataAssetCDA.h"
#include "Structures/AttributeStructuresCDA.h"
#include "ActorCDA.generated.h"

/**
 * Delegate for attribute value change notifications.
 * Broadcast when an attribute's current value changes.
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnAttributeChangedCDA, FGameplayTag, AttributeTag, float, OldValue, float, NewValue);

/**
 * Component Dynamic Attributes (CDA) system for Unreal Engine.
 * Provides a flexible way to manage attributes with runtime modifiers and scaling.
 *
 * Attributes are defined in UAttributesDataAssetCDA and initialized at component start.
 * Modifiers can be added to dynamically affect attribute calculations.
 */
UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class COMPONENTDYNAMICATTRIBUTES_API UActorCDA : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UActorCDA();

	// Collections of attribute data assets (applies first).
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	TArray<TObjectPtr<UAttributesCollectionDataAssetCDA>> RegisteredAttributeCollections;

	// Array of data assets used to initialize attributes (applies after collections).
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	TArray<TObjectPtr<UAttributesDataAssetCDA>> RegisteredAttributeAssets;

	// Runtime attribute storage for fast iteration.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	TArray<FAttributeRuntimeDataCDA> Attributes;

	// Index lookup for attributes by gameplay tag.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	TMap<FGameplayTag, int32> AttributeIndex;

	// Event broadcast when an attribute's value changes.
	UPROPERTY(BlueprintAssignable, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	FOnAttributeChangedCDA OnAttributeChangedCDA;

	/**
	 * Get the runtime data for an attribute.
	 *
	 * @param Tag The gameplay tag of the attribute
	 * @return The attribute's runtime data, or a default-initialized struct if not found
	 */
	UFUNCTION(BlueprintPure, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	FAttributeRuntimeDataCDA GetAttribute(FGameplayTag Tag);

	/**
	 * Get only the current value of an attribute.
	 *
	 * @param Tag The gameplay tag of the attribute
	 * @return The current value, or 0.0f if the attribute was not found
	 */
	UFUNCTION(BlueprintPure, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	float GetCurrentValue(FGameplayTag Tag);

	/**
	 * Procedural registration by attribute name (converts to GameplayTag internally).
	 * @param AttributeName Name of the attribute (will be requested as a GameplayTag)
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void RegisterAttribute(FName AttributeName, const FAttributeRuntimeDataCDA &NewAttribute);

	/**
	 * Check if an attribute exists in runtime storage.
	 *
	 * @param Tag The gameplay tag of the attribute
	 * @return true if the attribute exists
	 */
	UFUNCTION(BlueprintPure, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	bool HasAttribute(FGameplayTag Tag) const;

	/**
	 * Remove an attribute from runtime storage.
	 *
	 * @param Tag The gameplay tag of the attribute to remove
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void RemoveAttribute(FGameplayTag Tag);

	/**
	 * Remove all attributes from runtime storage.
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void RemoveAllAttributes();

	/**
	 * Edit an attribute's current value with an operation.
	 *
	 * @param Tag The gameplay tag of the attribute
	 * @param Operation The operation to perform
	 * @param Value The value to apply
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void EditCurrentValue(FGameplayTag Tag, EAttributeOperationCDA Operation, float Value);

	/**
	 * Edit an attribute's base value with an operation.
	 *
	 * @param Tag The gameplay tag of the attribute
	 * @param Operation The operation to perform
	 * @param Value The value to apply
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void EditBaseValue(FGameplayTag Tag, EAttributeOperationCDA Operation, float Value);

	/**
	 * Edit an attribute's minimum value with an operation.
	 *
	 * @param Tag The gameplay tag of the attribute
	 * @param Operation The operation to perform
	 * @param Value The value to apply
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void EditMinValue(FGameplayTag Tag, EAttributeOperationCDA Operation, float Value);

	/**
	 * Edit an attribute's maximum value with an operation.
	 *
	 * @param Tag The gameplay tag of the attribute
	 * @param Operation The operation to perform
	 * @param Value The value to apply
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void EditMaxValue(FGameplayTag Tag, EAttributeOperationCDA Operation, float Value);

	/**
	 * Add a modifier to an attribute.
	 *
	 * @param Tag The gameplay tag of the attribute
	 * @param Modifier The modifier to add
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void AddModifier(FGameplayTag Tag, const FAttributeModifierCDA &Modifier);

	/**
	 * Remove a specific modifier from an attribute.
	 *
	 * @param Tag The gameplay tag of the attribute
	 * @param Modifier The modifier to remove
	 * @return true if the modifier was found and removed
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	bool RemoveModifier(FGameplayTag Tag, const FAttributeModifierCDA &Modifier);

	/**
	 * Remove all modifiers originating from a specific source tag.
	 *
	 * @param Source The source tag whose modifiers will be removed
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void RemoveModifiersFromSource(FGameplayTag Source);

	/** Register attributes from a single DataAsset. */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void RegisterAttributesFromDataAsset(UAttributesDataAssetCDA *DataAsset, bool bOverrideExisting = false);

	/** Register attributes from a collection DataAsset. */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes CDA", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void RegisterAttributesFromCollection(UAttributesCollectionDataAssetCDA *Collection, bool bOverrideExisting = false);

	/** Rebuild runtime attributes from registered assets/collections. Clears runtime state and re-registers. */
	void RebuildAttributesFromAssets();

	/**
	 * Get an attribute's base, min, and max values from its level table.
	 *
	 * @param Tag The gameplay tag of the attribute
	 * @param Level The level to query
	 * @param OutBaseValue The base value at the specified level (output)
	 * @param OutMinValue The minimum value at the specified level (output)
	 * @param OutMaxValue The maximum value at the specified level (output)
	 * @return true if the row was found in the level table
	 */
	UFUNCTION(BlueprintPure, Category = "Dynamic Attributes CDA | Scaling", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	bool GetAttributeValuesFromLevelTable(FGameplayTag Tag, int32 Level, float &OutBaseValue, float &OutMinValue, float &OutMaxValue) const;

	/**
	 * Get an attribute's value from its curve table.
	 *
	 * @param Tag The gameplay tag of the attribute
	 * @param Level The level to evaluate
	 * @return The interpolated value at the specified level
	 */
	UFUNCTION(BlueprintPure, Category = "Dynamic Attributes CDA | Scaling", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	float GetAttributeValueFromCurve(FGameplayTag Tag, int32 Level) const;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	// Called when the component is initialized
	virtual void InitializeComponent() override;

private:
	/**
	 * Initialize attributes from configured data assets and prepare runtime storage.
	 * Called from component initialization path.
	 */
	void InitializeAttributes();

	/**
	 * Try to get the index of an attribute by tag.
	 *
	 * @param Tag The attribute gameplay tag to look up
	 * @param OutIndex Output index if found
	 * @return true if the attribute exists in runtime storage
	 */
	bool TryGetAttributeIndex(FGameplayTag Tag, int32 &OutIndex) const;

	/**
	 * Get the definition of an attribute from cached definitions.
	 *
	 * @param Tag The attribute gameplay tag
	 * @return Pointer to the definition or nullptr if not found
	 */
	const FAttributeDefinitionCDA *GetAttributeDefinition(FGameplayTag Tag) const;

	/**
	 * Add an attribute definition to the internal definition table.
	 *
	 * @param Definition Definition to add
	 */
	void AddAttributeDefinition(const FAttributeDefinitionCDA &Definition);

	/** Internal unified registration pipeline. Returns true if registered. */
	bool RegisterAttributeInternal(
			const FGameplayTag &Tag,
			const FAttributeRuntimeDataCDA &RuntimeData,
			const FAttributeDefinitionCDA &Definition,
			bool bOverrideExisting);

	/**
	 * Remove an attribute by its runtime index.
	 *
	 * @param Index Index of the attribute to remove
	 */
	void RemoveAttributeByIndex(int32 Index);

	/**
	 * Recalculate an attribute's derived values if needed.
	 *
	 * @param Tag Attribute gameplay tag
	 * @param Index Runtime index of the attribute to recalc
	 */
	void RecalculateAttributeIfNeeded(FGameplayTag Tag, int32 Index);

	/**
	 * Apply an operation (add, multiply, set, etc.) to a float target value.
	 *
	 * @param TargetValue Value to modify (in/out)
	 * @param Operation Operation to perform
	 * @param Value Operand value for the operation
	 */
	void ApplyOperation(float &TargetValue, EAttributeOperationCDA Operation, float Value) const;

	/**
	 * Broadcast value change if the value actually changed.
	 *
	 * @param Tag Attribute tag
	 * @param OldValue Previous value
	 * @param NewValue New calculated value
	 */
	void BroadcastIfValueChanged(FGameplayTag Tag, float OldValue, float NewValue);

	/**
	 * Storage for attribute definitions used to initialize runtime attributes.
	 */
	UPROPERTY()
	TArray<FAttributeDefinitionCDA> AttributeDefinitions;
};
