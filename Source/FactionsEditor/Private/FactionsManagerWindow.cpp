// Copyright Epic Games, Inc. All rights reserved.

#include "FactionsManagerWindow.h"
#include "SFactionsManagerWidget.h"
#include "Editor/Editor.h"
#include "Widgets/SWindow.h"

void OpenFactionsManager()
{
    const TSharedRef<SWindow> Window = SNew(SWindow)
        .Title(LOCTEXT("FactionsManagerTitle", "Factions Manager"))
        .SizingRule(ESizingRule::Autosized)
        .SupportsMaximize(false)
        .SupportsMinimize(false)
        .Content()
        [
            SNew(SBox)
                .MinDesiredWidth(400.f)
                [
                    SNew(SFactionsManagerWidget)
                ]
        ];

    if (GEditor)
    {
        GEditor->EditorAddModalWindow(Window);
    }
}
