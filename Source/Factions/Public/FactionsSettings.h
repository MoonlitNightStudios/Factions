// Copyright Moonlit Night Studios Ltd. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "FactionsSettings.generated.h"


UCLASS(Config=MidnightEngine, DefaultConfig)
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
			if (FactionID == 255)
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

	//Name of the team with ID 255 (no team)
	UPROPERTY(EditDefaultsOnly, config, Category = "Factions")
	FText NoTeamFactionDisplayName;
};
