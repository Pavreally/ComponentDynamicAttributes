// Pavel Gornostaev <https://github.com/Pavreally>

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GameplayTagContainer.h"
#include "Structures/AttributeStructuresCDA.h"

#include "AttributeModifierInterface.generated.h"

/**
 * Defines a request to change an attribute's value, including the attribute to modify, the type of operation, and the value to apply.
 */
USTRUCT(BlueprintType)
struct FAttributeChangeRequestCDA
{
	GENERATED_BODY()

public:
	// The gameplay tag of the attribute to modify.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Gameplay tag of the attribute to modify"))
	FGameplayTag AttributeTag;

	// The type of attribute operation for editing values.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Type of operation to perform on the attribute (Add, Subtract, Multiply, Divide, Set)"))
	EAttributeOperationCDA Operation = EAttributeOperationCDA::Add;

	// The value to apply based on the operation type.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Attribute", meta = (ToolTip = "Numeric operand used by the modifier"))
	float Value = 0.0f;
};

// This class does not need to be modified.
UINTERFACE(BlueprintType)
class COMPONENTDYNAMICATTRIBUTES_API UAttributeModifierInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * Attribute Modifier Interface
 */
class COMPONENTDYNAMICATTRIBUTES_API IAttributeModifierInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category = "Dynamic Attributes CDA")
	bool ModifyAttribute(FAttributeChangeRequestCDA AttributeChangeRequest);
};
