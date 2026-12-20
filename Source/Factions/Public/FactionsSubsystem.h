// Copyright Epic Games, Inc. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "FactionsTypes.h"
#include "FactionsSettings.h"
#include "GenericTeamAgentInterface.h"

class FSubsystemCollectionBase;

UCLASS()
class FACTIONS_API UFactionsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:

	static UFactionsSubsystem* Get();

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	void CreateFaction(int32 NewId);
	bool IsFaction(int32 Id) const;
	TArray<int32> GetFactionIDs() const;
	FText GetFactionDisplayName(int32 FactionID) const;
	void SetRelation(int32 From, int32 To, int32 Attitude);
	int32 GetAttitude(int32 From, int32 To) const;

protected:

	TArray<int32> FactionIDs;
	FFactionRelations Relations;
};
