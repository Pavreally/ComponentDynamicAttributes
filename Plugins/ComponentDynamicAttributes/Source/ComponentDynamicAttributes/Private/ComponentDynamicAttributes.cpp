// Copyright Epic Games, Inc. All Rights Reserved.

#include "ComponentDynamicAttributes.h"
#include "GameplayTagsManager.h"
#include "Misc/Paths.h"

#define LOCTEXT_NAMESPACE "FComponentDynamicAttributesModule"

// Define the log category
DEFINE_LOG_CATEGORY(LogComponentDynamicAttributes);

void FComponentDynamicAttributesModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module

	// Adding a path to plugin tags - fixed to use correct plugin directory
	UGameplayTagsManager::Get().AddTagIniSearchPath(
		FPaths::ProjectPluginsDir() / TEXT("ComponentDynamicAttributes/Config/Tags"));
}

void FComponentDynamicAttributesModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FComponentDynamicAttributesModule, ComponentDynamicAttributes)
