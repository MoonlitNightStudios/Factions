// Copyright Epic Games, Inc. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "GenericTeamAgentInterface.h"
#include "FactionsSettings.generated.h"


UCLASS(Config=Game, DefaultConfig)
class FACTIONS_API UFactionsSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:

	virtual FName GetCategoryName() const override final { return TEXT("Midnight Engine"); }

	static UFactionsSettings& Get()
	{
		return *UFactionsSettings::StaticClass()->GetDefaultObject<UFactionsSettings>();
	}

	UFUNCTION(BlueprintCallable, Category="Factions")
	static const FText& GetFactionDisplayName(int FactionID)
	{
		if (const UFactionsSettings* Settings = GetDefault<UFactionsSettings>())
		{
			if (FactionID == FGenericTeamId::EmptyTeamId.GetId())
			{
				return Settings->NoTeamFactionDisplayName;
			}
			if (Settings->Factions.IsValidIndex(FactionID))
			{
				return Settings->Factions[FactionID];
			}
		}

		return FText::GetEmpty();
	}

	const TArray<FText>& GetFactions() const {return Factions;}
	
protected:

	UPROPERTY(EditDefaultsOnly, config, Category = "Factions", meta = (ArrayClamp = 255))
	TArray<FText> Factions;

	//Name of the empty team (FGenericTeamId::EmptyTeamId)
	UPROPERTY(EditDefaultsOnly, config, Category = "Factions")
	FText NoTeamFactionDisplayName;
};
