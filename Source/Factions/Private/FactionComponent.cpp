// Copyright Epic Games, Inc. All rights reserved.

#include "FactionComponent.h"

void UFactionComponent::SetFactionID(int32 NewId)
{
    if (AActor* Owner = GetOwner())
    {
        if (IGenericTeamAgentInterface* TI = Cast<IGenericTeamAgentInterface>(Owner))
        {
            TI->SetGenericTeamId(FGenericTeamId(NewId));
        }
    }
}
