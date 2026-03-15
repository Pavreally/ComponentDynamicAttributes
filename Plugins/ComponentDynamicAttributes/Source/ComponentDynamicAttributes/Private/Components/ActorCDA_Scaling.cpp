// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/ActorCDA.h"
#include "ComponentDynamicAttributes.h"

bool UActorCDA::GetAttributeValuesFromLevelTable(FGameplayTag Tag, int32 Level, float& OutBaseValue, float& OutMinValue, float& OutMaxValue) const
{
	OutBaseValue = 0.0f;
	OutMinValue = 0.0f;
	OutMaxValue = 0.0f;

	const FAttributeDefinitionCDA* Definition = GetAttributeDefinition(Tag);
	if (!Definition)
	{
		UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::GetAttributeValuesFromLevelTable - Attribute definition not found: %s"), *Tag.ToString());
		return false;
	}

	if (!Definition->LevelTable)
	{
		UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::GetAttributeValuesFromLevelTable - No LevelTable set for: %s"), *Tag.ToString());
		return false;
	}

	if (Definition->LevelTable->GetRowStruct() != FAttributeLevelRowCDA::StaticStruct())
	{
		UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::GetAttributeValuesFromLevelTable - Invalid row struct for: %s"), *Tag.ToString());
		return false;
	}

	const FName RowName = FName(*FString::FromInt(Level));
	const FAttributeLevelRowCDA* Row = Definition->LevelTable->FindRow<FAttributeLevelRowCDA>(RowName, TEXT("ActorCDA::GetAttributeValuesFromLevelTable"));
	if (!Row)
	{
		UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::GetAttributeValuesFromLevelTable - Level %d not found for: %s"), Level, *Tag.ToString());
		return false;
	}

	OutBaseValue = Row->BaseValue;
	OutMinValue = Row->MinValue;
	OutMaxValue = Row->MaxValue;
	return true;
}

float UActorCDA::GetAttributeValueFromCurve(FGameplayTag Tag, int32 Level) const
{
	const FAttributeDefinitionCDA* Definition = GetAttributeDefinition(Tag);
	if (!Definition)
	{
		UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::GetAttributeValueFromCurve - Attribute definition not found: %s"), *Tag.ToString());
		return 0.0f;
	}

	if (!Definition->CurveTable)
	{
		UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::GetAttributeValueFromCurve - No CurveTable set for: %s"), *Tag.ToString());
		return 0.0f;
	}

	const FRealCurve* Curve = Definition->CurveTable->FindCurve(Tag.GetTagName(), TEXT("ActorCDA::GetAttributeValueFromCurve"));
	if (!Curve)
	{
		UE_LOG(LogComponentDynamicAttributes, Warning, TEXT("ActorCDA::GetAttributeValueFromCurve - Curve not found for: %s"), *Tag.ToString());
		return 0.0f;
	}

	return Curve->Eval(static_cast<float>(Level));
}
