// Copyright Epic Games, Inc. All rights reserved.

#pragma once

#include "CoreMinimal.h"
#include "Widgets/SWidget.h"
#include "Widgets/Input/SComboBox.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Layout/SGridPanel.h"
#include "Widgets/Layout/SVerticalBox.h"

class SFactionsManagerWidget
{
public:

	SLATE_BEGIN_ARGS(SFactionsManagerWidget)
	{}
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs);

	TSharedPtr<SComboBox<TSharedPtr<FString>>> SourceCombo;
	TSharedPtr<SComboBox<TSharedPtr<FString>>> TargetCombo;
	TSharedPtr<SComboBox<TSharedPtr<FString>>> AttitudeCombo;

	TArray<TSharedPtr<FString>> SourceOptions;
	TArray<TSharedPtr<FString>> TargetOptions;
	TArray<TSharedPtr<FString>> AttitudeOptions;

	TSharedRef<SWidget> OnGenerateSourceOption(TSharedPtr<FString> InOption);
	TSharedRef<SWidget> OnGenerateTargetOption(TSharedPtr<FString> InOption);
	TSharedRef<SWidget> OnGenerateAttitudeOption(TSharedPtr<FString> InOption);
	FText GetSourceComboText() const;
	FText GetTargetComboText() const;
	FText GetAttitudeComboText() const;
	FReply OnSetRelationButtonPressed();
};
