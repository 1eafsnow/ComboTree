// Copyright Epic Games, Inc. All Rights Reserved.

#include "ComboTreeEditorModule.h"
#include "ComboTreeActions.h"
#include "AssetToolsModule.h"

#define LOCTEXT_NAMESPACE "ComboTreeEditor"

void FComboTreeEditorModule::StartupModule()
{
	// This code will execute after your module is loaded into memory; the exact timing is specified in the .uplugin file per-module
	RegisterAssetTypeActions();
}

void FComboTreeEditorModule::ShutdownModule()
{
	// This function may be called during shutdown to clean up your module.  For modules that support dynamic reloading,
	// we call this function before unloading the module.
    if (FModuleManager::Get().IsModuleLoaded("AssetTools"))
    {
        IAssetTools& AssetTools = FModuleManager::GetModuleChecked<FAssetToolsModule>("AssetTools").Get();
        for (auto& Action : RegisteredAssetActions)
        {
            AssetTools.UnregisterAssetTypeActions(Action.ToSharedRef());
        }
    }
    RegisteredAssetActions.Empty();
}

void FComboTreeEditorModule::RegisterAssetTypeActions()
{
    
    // 加载资产工具模块
    IAssetTools& AssetTools = FModuleManager::LoadModuleChecked<FAssetToolsModule>("AssetTools").Get();

    // 注册自定义资产类别
    EAssetTypeCategories::Type Category = AssetTools.RegisterAdvancedAssetCategory(
        FName(TEXT("ComboTree")),
        LOCTEXT("ComboTreeEditor", "Combo"));
    
    TSharedPtr<FAssetTypeActions_Base> Action = MakeShareable(new FComboTreeActions(Category));   
    AssetTools.RegisterAssetTypeActions(Action.ToSharedRef());    
    RegisteredAssetActions.Add(Action);    
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FComboTreeEditorModule, ComboTreeEditor)