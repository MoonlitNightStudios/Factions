// Copyright 2024 - 2025 Moonlit Night Studios Ltd. All rights Reserved.


#include "TeamIDCustomization.h"
#include "DetailWidgetRow.h"
#include "FactionsSettings.h"
#include "GenericTeamAgentInterface.h"

TSharedRef<IPropertyTypeCustomization> FTeamIDCustomization::MakeInstance()
{
	return MakeShareable(new FTeamIDCustomization);
}

void FTeamIDCustomization::CustomizeHeader(TSharedRef<class IPropertyHandle> InStructPropertyHandle, FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& StructCustomizationUtils)
{
	TSharedRef<SVerticalBox> ValueWidget = SNew(SVerticalBox);

	StructPropertyHandle = InStructPropertyHandle;
	if (InStructPropertyHandle->GetNumOuterObjects() == 1)
	{
		TArray<void*> RawData;
		InStructPropertyHandle->AccessRawData(RawData);
		FGenericTeamId* TeamID = (FGenericTeamId*)RawData[0];

		if (TeamID)
		{
			ValueWidget->AddSlot()
				[
					SNew(SComboButton)
						.OnGetMenuContent(this, &FTeamIDCustomization::GetTeamIDsList, TeamID)
						.ContentPadding(FMargin(2.0f, 2.0f))
						.MenuPlacement(MenuPlacement_BelowAnchor)
						.ButtonContent()
						[
							SNew(STextBlock)
								.Text(this, &FTeamIDCustomization::GetTeamIDText, TeamID)
						]
				]
			;
		}
		else
		{
			ValueWidget->AddSlot()
				[
					SNew(STextBlock)
					.Text(NSLOCTEXT("TeamIDCustomization", "TeamIDInvalidText", "Team ID is Null."))
				]
			;
		}
	}

	HeaderRow
		.NameContent()
		[
			InStructPropertyHandle->CreatePropertyNameWidget()
		]
		.ValueContent()
		[
			ValueWidget
		]
		;
}

TSharedRef<SWidget> FTeamIDCustomization::GetTeamIDsList(FGenericTeamId* ID) const
{
	TSharedRef<SVerticalBox> RetVal = SNew(SVerticalBox);

	const TArray<FText>& Factions = UFactionsSettings::Get().GetFactions();
	for (int i=0; i<Factions.Num(); i++)
	{
		RetVal->AddSlot()
			[
				SNew(SButton)
					.OnClicked(FOnClicked::CreateLambda([this, i, Factions, ID]()->FReply
						{
							const FScopedTransaction Transaction(NSLOCTEXT("TeamIDCustomization", "SetTeamID", "TeamIDCustomization: Set Team ID"));
							TArray<UObject*> Outers;
							StructPropertyHandle->GetOuterObjects(Outers);
							for (UObject* Outer : Outers)
							{
								Outer->Modify();
							}
							FGenericTeamId NewID(i);
							FGenericTeamId::StaticStruct()->CopyScriptStruct(ID, &NewID);
							return FReply::Handled();
						}
					))
					.Text(UFactionsSettings::GetFactionDisplayName(i))
			]
			;
	}

	RetVal->AddSlot()
			[
				SNew(SButton)
					.OnClicked(FOnClicked::CreateLambda([this, ID]()->FReply
						{
							const FScopedTransaction Transaction(NSLOCTEXT("TeamIDCustomization", "SetTeamID", "TeamIDCustomization: Set Team ID"));
							TArray<UObject*> Outers;
							StructPropertyHandle->GetOuterObjects(Outers);
							for (UObject* Outer : Outers)
							{
								Outer->Modify();
							}
							FGenericTeamId NewID = FGenericTeamId::EmptyTeamId;
							FGenericTeamId::StaticStruct()->CopyScriptStruct(ID, &NewID);
							return FReply::Handled();
						}
					))
					.Text(UFactionsSettings::GetFactionDisplayName(FGenericTeamId::EmptyTeamId.GetId()))
			]
			;

	return RetVal;
}

FText FTeamIDCustomization::GetTeamIDText(FGenericTeamId* ID) const
{
	if (ID)
	{
		return UFactionsSettings::GetFactionDisplayName(ID->GetId());
	}
	return NSLOCTEXT("TeamIDCustomization", "TeamIDNoneText", "Unknown");
}
