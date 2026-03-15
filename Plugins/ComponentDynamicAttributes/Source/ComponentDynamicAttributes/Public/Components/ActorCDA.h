// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "DataAsset/AttributesDataAssetCDA.h"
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

	// Array of data assets used to initialize attributes.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	TArray<TObjectPtr<UAttributesDataAssetCDA>> AttributesData;

	// Runtime attribute storage for fast iteration.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	TArray<FAttributeRuntimeDataCDA> Attributes;

	// Index lookup for attributes by gameplay tag.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	TMap<FGameplayTag, int32> AttributeIndex;

	// Event broadcast when an attribute's value changes.
	UPROPERTY(BlueprintAssignable, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	FOnAttributeChangedCDA OnAttributeChangedCDA;

	/**
	 * Get the runtime data for an attribute.
	 * @param Tag The gameplay tag of the attribute.
	 * @return The attribute's runtime data, or default if not found.
	 */
	UFUNCTION(BlueprintPure, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	FAttributeRuntimeDataCDA GetAttribute(FGameplayTag Tag);

	/**
	 * Get only the current value of an attribute.
	 * @param Tag The gameplay tag of the attribute.
	 * @return The current value, or 0.0f if not found.
	 */
	UFUNCTION(BlueprintPure, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	float GetCurrentValue(FGameplayTag Tag);

	/**
	 * Set an attribute's runtime data.
	 * @param Tag The gameplay tag of the attribute.
	 * @param NewAttribute The new runtime data to set.
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void SetAttribute(FGameplayTag Tag, const FAttributeRuntimeDataCDA& NewAttribute);

	/**
	 * Check if an attribute exists.
	 * @param Tag The gameplay tag of the attribute.
	 * @return True if the attribute exists.
	 */
	UFUNCTION(BlueprintPure, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	bool HasAttribute(FGameplayTag Tag) const;

	/**
	 * Remove an attribute.
	 * @param Tag The gameplay tag of the attribute.
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void RemoveAttribute(FGameplayTag Tag);

	// Remove all attributes.
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void RemoveAllAttributes();

	/**
	 * Edit an attribute's current value with an operation.
	 * @param Tag The gameplay tag of the attribute.
	 * @param Operation The operation to perform.
	 * @param Value The value to apply.
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void EditCurrentValue(FGameplayTag Tag, EAttributeOperationCDA Operation, float Value);

	/**
	 * Edit an attribute's base value with an operation.
	 * @param Tag The gameplay tag of the attribute.
	 * @param Operation The operation to perform.
	 * @param Value The value to apply.
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void EditBaseValue(FGameplayTag Tag, EAttributeOperationCDA Operation, float Value);

	/**
	 * Edit an attribute's minimum value with an operation.
	 * @param Tag The gameplay tag of the attribute.
	 * @param Operation The operation to perform.
	 * @param Value The value to apply.
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void EditMinValue(FGameplayTag Tag, EAttributeOperationCDA Operation, float Value);

	/**
	 * Edit an attribute's maximum value with an operation.
	 * @param Tag The gameplay tag of the attribute.
	 * @param Operation The operation to perform.
	 * @param Value The value to apply.
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void EditMaxValue(FGameplayTag Tag, EAttributeOperationCDA Operation, float Value);

	/**
	 * Add a modifier to an attribute.
	 * @param Tag The gameplay tag of the attribute.
	 * @param Modifier The modifier to add.
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void AddModifier(FGameplayTag Tag, const FAttributeModifierCDA& Modifier);

	/**
	 * Remove a specific modifier from an attribute.
	 * @param Tag The gameplay tag of the attribute.
	 * @param Modifier The modifier to remove.
	 * @return True if the modifier was found and removed.
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	bool RemoveModifier(FGameplayTag Tag, const FAttributeModifierCDA& Modifier);

	/**
	 * Remove all modifiers from a source.
	 * @param Source The source tag of modifiers to remove.
	 */
	UFUNCTION(BlueprintCallable, Category = "Dynamic Attributes", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	void RemoveModifiersFromSource(FGameplayTag Source);

	/**
	 * Get an attribute's base, min, and max values from its level table.
	 * @param Tag The gameplay tag of the attribute.
	 * @param Level The level to query.
	 * @param OutBaseValue The base value at the specified level.
	 * @param OutMinValue The minimum value at the specified level.
	 * @param OutMaxValue The maximum value at the specified level.
	 * @return True if the row was found.
	 */
	UFUNCTION(BlueprintPure, Category = "Dynamic Attributes | Scaling", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	bool GetAttributeValuesFromLevelTable(FGameplayTag Tag, int32 Level, float& OutBaseValue, float& OutMinValue, float& OutMaxValue) const;

	/**
	 * Get an attribute's value from its curve table.
	 * @param Tag The gameplay tag of the attribute.
	 * @param Level The level to evaluate.
	 * @return The interpolated value at the specified level.
	 */
	UFUNCTION(BlueprintPure, Category = "Dynamic Attributes | Scaling", meta = (Keywords = "CDA, Component Dynamic Attributes"))
	float GetAttributeValueFromCurve(FGameplayTag Tag, int32 Level) const;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	// Called when the component is initialized
	virtual void InitializeComponent() override;

private:
	// Initialize attributes from data assets.
	void InitializeAttributes();

	// Try to get the index of an attribute by tag.
	bool TryGetAttributeIndex(FGameplayTag Tag, int32& OutIndex) const;

	// Get the definition of an attribute.
	const FAttributeDefinitionCDA* GetAttributeDefinition(FGameplayTag Tag) const;

	// Add an attribute definition.
	void AddAttributeDefinition(const FAttributeDefinitionCDA& Definition);

	// Remove an attribute by index.
	void RemoveAttributeByIndex(int32 Index);

	// Recalculate an attribute if needed.
	void RecalculateAttributeIfNeeded(FGameplayTag Tag, int32 Index);

	// Apply an operation to a float value.
	void ApplyOperation(float& TargetValue, EAttributeOperationCDA Operation, float Value) const;

	// Broadcast value change if different.
	void BroadcastIfValueChanged(FGameplayTag Tag, float OldValue, float NewValue);

	// Storage for attribute definitions.
	UPROPERTY()
	TArray<FAttributeDefinitionCDA> AttributeDefinitions;

};
