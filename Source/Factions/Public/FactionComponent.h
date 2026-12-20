// Copyright Epic Games, Inc. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GenericTeamAgentInterface.h"

UCLASS()
class FACTIONS_API UFactionComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    /** Set the faction ID on the owning actor, if it supports the team interface. */
    UFUNCTION(BlueprintCallable, Category="Factions")
    void SetFactionID(int32 NewId);
};
