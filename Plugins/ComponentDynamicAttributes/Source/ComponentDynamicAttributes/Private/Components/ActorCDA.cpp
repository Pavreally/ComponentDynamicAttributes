// Copyright Epic Games, Inc. All Rights Reserved.

#include "Components/ActorCDA.h"
#include "ComponentDynamicAttributes.h"

UActorCDA::UActorCDA()
{
	PrimaryComponentTick.bCanEverTick = false;
	bWantsInitializeComponent = true;
}

void UActorCDA::InitializeComponent()
{
	Super::InitializeComponent();

	// Initialize attributes from data assets at the beginning of the game.
	InitializeAttributes();
}

void UActorCDA::BeginPlay()
{
	Super::BeginPlay();
}
