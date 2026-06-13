// Copyright Epic Games, Inc. All Rights Reserved.

#include "FactionsEditor.h"

#include "TeamIDCustomization.h"

#define LOCTEXT_NAMESPACE "FFactionsEditorModule"

void FFactionsEditorModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	FPropertyEditorModule& PropertyModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
	PropertyModule.RegisterCustomPropertyTypeLayout("GenericTeamId", FOnGetPropertyTypeCustomizationInstance::CreateStatic(&FTeamIDCustomization::MakeInstance));
}

void FFactionsEditorModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
	FPropertyEditorModule& PropertyModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
	PropertyModule.UnregisterCustomPropertyTypeLayout("GenericTeamId");
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FFactionsEditorModule, FactionsEditor)