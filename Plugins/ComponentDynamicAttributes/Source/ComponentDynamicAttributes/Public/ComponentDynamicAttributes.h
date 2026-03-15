// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "Modules/ModuleManager.h"

/** Log category for ComponentDynamicAttributes plugin */
COMPONENTDYNAMICATTRIBUTES_API DECLARE_LOG_CATEGORY_EXTERN(LogComponentDynamicAttributes, Log, All);

class FComponentDynamicAttributesModule : public IModuleInterface
{
public:

	/** IModuleInterface implementation */
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
