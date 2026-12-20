// Copyright Epic Games, Inc. All rights reserved.

#include "FactionsSubsystem.h"

namespace
{
    UFactionsSubsystem* GCurrentSubsystem = nullptr;

    ETeamAttitude::Type FactionsAttitudeSolver(FGenericTeamId A, FGenericTeamId B)
    {
        const UFactionsSubsystem* Subsystem = UFactionsSubsystem::Get();
        if (!Subsystem)
        {
            return ETeamAttitude::Neutral;
        }

        int32 AI = A.GetId();
        int32 BI = B.GetId();
        int32 Att = Subsystem->GetAttitude(AI, BI);

        switch (Att)
        {
            case 0:
                return ETeamAttitude::Neutral;
            case 1:
                return ETeamAttitude::Friendly;
            default:
                return ETeamAttitude::Hostile;
        }
    }
}

UFactionsSubsystem* UFactionsSubsystem::Get()
{
    return GCurrentSubsystem;
}

void UFactionsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    // Load faction IDs from settings
    const UFactionsSettings* Settings = UFactionsSettings::GetDefault<UFactionsSettings>();
    if (Settings)
    {
        for (int32 I = 0; I < Settings->Factions.Num(); ++I)
        {
            FactionIDs.Add(I);
        }
    }

    // Install the attitude solver so FGenericTeamId::GetAttitude uses our relation data
    FGenericTeamId::FAttitudeSolverFunction Solver = &FactionsAttitudeSolver;
    FGenericTeamId::SetAttitudeSolver(Solver);

    GCurrentSubsystem = this;
}

void UFactionsSubsystem::CreateFaction(int32 NewId)
{
    if (!IsFaction(NewId))
    {
        FactionIDs.Add(NewId);
    }
}

TArray<int32> UFactionsSubsystem::GetFactionIDs() const
{
    return FactionIDs;
}

bool UFactionsSubsystem::IsFaction(int32 Id) const
{
    return TArrayContains(FactionIDs, Id);
}

FText UFactionsSubsystem::GetFactionDisplayName(int32 FactionID) const
{
    if (IsFaction(FactionID))
    {
        if (const UFactionsSettings* Settings = UFactionsSettings::GetDefault<UFactionsSettings>())
        {
            if (Settings->Factions.IsValidIndex(FactionID))
            {
                return Settings->Factions[FactionID];
            }
        }
    }
    return FText::GetEmpty();
}

void UFactionsSubsystem::SetRelation(int32 From, int32 To, int32 Attitude)
{
    for (FFactionRelation& Relation : Relations.Relations)
    {
        if (Relation.From == From && Relation.To == To)
        {
            Relation.Attitude = Attitude;
            return;
        }
    }

    FFactionRelation NewRelation;
    NewRelation.From = From;
    NewRelation.To = To;
    NewRelation.Attitude = Attitude;
    Relations.Relations.Add(NewRelation);
}

int32 UFactionsSubsystem::GetAttitude(int32 From, int32 To) const
{
    for (const FFactionRelation& Relation : Relations.Relations)
    {
        if (Relation.From == From && Relation.To == To)
        {
            return Relation.Attitude;
        }
    }
    return 0;
}
