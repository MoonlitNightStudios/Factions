// Copyright 2024 - 2025 Moonlit Night Studios Ltd. All rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Editor/PropertyEditor/Public/IPropertyTypeCustomization.h"

struct FGenericTeamId;
class IPropertyHandle;
struct FDialogueParticipantReference;

/** Customization for the gameplay tag struct */
class FTeamIDCustomization : public IPropertyTypeCustomization
{
public:

	static TSharedRef<IPropertyTypeCustomization> MakeInstance();

	virtual void CustomizeHeader(TSharedRef<class IPropertyHandle> InStructPropertyHandle, class FDetailWidgetRow& HeaderRow, IPropertyTypeCustomizationUtils& StructCustomizationUtils) override;

	//No children
	virtual void CustomizeChildren(TSharedRef<IPropertyHandle> InStructPropertyHandle, class IDetailChildrenBuilder& ChildBuilder, IPropertyTypeCustomizationUtils& StructCustomizationUtils) override {}

private:

	/** Callback function to create content for the combo button. */
	TSharedRef<SWidget> GetTeamIDsList(FGenericTeamId* ID) const;
	FText GetTeamIDText(FGenericTeamId* ID) const;

	TSharedPtr<IPropertyHandle> StructPropertyHandle;
};
