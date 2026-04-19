#pragma once

#include "Modules/ModuleManager.h"
#include "AssetTypeActions_Base.h"

class FComboTreeEditorModule : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;

private:
    /** 注册自定义资产类型操作 */
    void RegisterAssetTypeActions();

    /** 已注册的资产类型操作集合 */
    TArray<TSharedPtr<FAssetTypeActions_Base>> RegisteredAssetActions;
};