// Copyright Epic Games, Inc. All rights reserved.

#include "SFactionsManagerWidget.h"
#include "FactionsSubsystem.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Misc/Parse.h"

TSharedRef<SWidget> SFactionsManagerWidget::OnGenerateSourceOption(TSharedPtr<FString> InOption)
{
    if (InOption.IsValid())
    {
        return SNew(STextBlock).Text(*InOption);
    }
    return SNew(STextBlock);
}

TSharedRef<SWidget> SFactionsManagerWidget::OnGenerateTargetOption(TSharedPtr<FString> InOption)
{
    if (InOption.IsValid())
    {
        return SNew(STextBlock).Text(*InOption);
    }
    return SNew(STextBlock);
}

TSharedRef<SWidget> SFactionsManagerWidget::OnGenerateAttitudeOption(TSharedPtr<FString> InOption)
{
    if (InOption.IsValid())
    {
        return SNew(STextBlock).Text(*InOption);
    }
    return SNew(STextBlock);
}

void SFactionsManagerWidget::Construct(const FArguments& InArgs)
{
    // Build the option lists from the faction subsystem.
    TArray<TSharedPtr<FString>> SourceOptions;
    TArray<TSharedPtr<FString>> TargetOptions;
    TArray<TSharedPtr<FString>> AttitudeOptions;

    const UFactionsSubsystem* Subsystem = UFactionsSubsystem::Get();
    if (Subsystem)
    {
        for (int32 Id : Subsystem->GetFactionIDs())
        {
            SourceOptions.Add(MakeShareable(new FString(*FString::Printf(TEXT("%d"), Id))));
            TargetOptions.Add(MakeShareable(new FString(*FString::Printf(TEXT("%d"), Id))));
        }
    }

    AttitudeOptions.Add(MakeShareable(new FString(TEXT("-1"))));
    AttitudeOptions.Add(MakeShareable(new FString(TEXT("0"))));
    AttitudeOptions.Add(MakeShareable(new FString(TEXT("1"))));

    ChildSlot
    [
        SNew(SVerticalBox)
        + SVerticalBox::Slot()
        [
            SNew(SGridPanel)
            + SGridPanel::Slot(0, 0)
            [
                SNew(STextBlock)
                    .Text(LOCTEXT("SourceLabel", "Source:"))
            ]
            + SGridPanel::Slot(1, 0)
            [
                SAssignNew(SourceCombo, SComboBox<TSharedPtr<FString>>)
                    .OptionsSource(&SourceOptions)
                    .OnGenerateWidget(this, &SFactionsManagerWidget::OnGenerateSourceOption)
                    .Content()
                    [
                        SNew(STextBlock)
                            .Text(this, &SFactionsManagerWidget::GetSourceComboText)
                    ]
            ]
            + SGridPanel::Slot(0, 1)
            [
                SNew(STextBlock)
                    .Text(LOCTEXT("TargetLabel", "Target:"))
            ]
            + SGridPanel::Slot(1, 1)
            [
                SAssignNew(TargetCombo, SComboBox<TSharedPtr<FString>>)
                    .OptionsSource(&TargetOptions)
                    .OnGenerateWidget(this, &SFactionsManagerWidget::OnGenerateTargetOption)
                    .Content()
                    [
                        SNew(STextBlock)
                            .Text(this, &SFactionsManagerWidget::GetTargetComboText)
                    ]
            ]
            + SGridPanel::Slot(0, 2)
            [
                SNew(STextBlock)
                    .Text(LOCTEXT("AttitudeLabel", "Attitude:"))
            ]
            + SGridPanel::Slot(1, 2)
            [
                SAssignNew(AttitudeCombo, SComboBox<TSharedPtr<FString>>)
                    .OptionsSource(&AttitudeOptions)
                    .OnGenerateWidget(this, &SFactionsManagerWidget::OnGenerateAttitudeOption)
                    .Content()
                    [
                        SNew(STextBlock)
                            .Text(this, &SFactionsManagerWidget::GetAttitudeComboText)
                    ]
            ]
            + SGridPanel::Slot(0, 3)
            [
                SNew(SButton)
                    .Text(LOCTEXT("SetRelation", "Set Relation"))
                    .OnClicked(this, &SFactionsManagerWidget::OnSetRelationButtonPressed)
            ]
            + SGridPanel::Slot(1, 3)
            [
                SNew(STextBlock)
            ]
        ]
    ];
}

FText SFactionsManagerWidget::GetSourceComboText() const
{
    if (SourceCombo.IsValid())
    {
        TSharedPtr<FString> Selected = SourceCombo->GetSelectedItem();
        if (Selected.IsValid())
        {
            return FText::FromString(*Selected);
        }
    }
    return FText::GetEmpty();
}

FText SFactionsManagerWidget::GetTargetComboText() const
{
    if (TargetCombo.IsValid())
    {
        TSharedPtr<FString> Selected = TargetCombo->GetSelectedItem();
        if (Selected.IsValid())
        {
            return FText::FromString(*Selected);
        }
    }
    return FText::GetEmpty();
}

FText SFactionsManagerWidget::GetAttitudeComboText() const
{
    if (AttitudeCombo.IsValid())
    {
        TSharedPtr<FString> Selected = AttitudeCombo->GetSelectedItem();
        if (Selected.IsValid())
        {
            return FText::FromString(*Selected);
        }
    }
    return FText::GetEmpty();
}

FReply SFactionsManagerWidget::OnSetRelationButtonPressed()
{
    const UFactionsSubsystem* Subsystem = UFactionsSubsystem::Get();
    if (!Subsystem)
    {
        return FReply::Handled();
    }

    TSharedPtr<FString> Source = SourceCombo ? SourceCombo->GetSelectedItem() : nullptr;
    TSharedPtr<FString> Target = TargetCombo ? TargetCombo->GetSelectedItem() : nullptr;
    TSharedPtr<FString> Attitude = AttitudeCombo ? AttitudeCombo->GetSelectedItem() : nullptr;

    if (!Source.IsValid() || !Target.IsValid() || !Attitude.IsValid())
    {
        return FReply::Handled();
    }

    int32 SourceId = 0;
    int32 TargetId = 0;
    int32 AttitudeValue = 0;

    if (FParse::Atoi(*Source, SourceId) != 0 ||
        FParse::Atoi(*Target, TargetId) != 0)
    {
        return FReply::Handled();
    }

    if (Attitude->Equals(TEXT("-1")))
    {
        AttitudeValue = -1;
    }
    else if (Attitude->Equals(TEXT("0")))
    {
        AttitudeValue = 0;
    }
    else if (Attitude->Equals(TEXT("1")))
    {
        AttitudeValue = 1;
    }

    Subsystem->SetRelation(SourceId, TargetId, AttitudeValue);
    return FReply::Handled();
}
