#pragma once
#include "Toolkits/AssetEditorToolkit.h"

class UComboTree;
class UComboGraph;
class IDetailsView;

class FComboTreeEditor : public FAssetEditorToolkit
{
public:
    // 标签页标识符
    static const FName EditorName;          // 编辑器标识
    static const FName DetailsViewTabName;     // 属性标签页ID
    static const FName GraphEditorTabName;     // 属性标签页ID

    FComboTreeEditor();
    virtual ~FComboTreeEditor() override = default;

    /**
     * 初始化编辑器
     * @param Mode 编辑器模式
     * @param InitToolkitHost 工具包主机
     * @param InCustomAsset 要编辑的资产
     */
    void InitEditor(EToolkitMode::Type Mode, const TSharedPtr<class IToolkitHost>& InitToolkitHost,
        UComboGraph* InComboGraph);

    // IToolkit interface
    virtual FName GetToolkitFName() const override { return EditorName; }
    virtual FText GetBaseToolkitName() const override { return FText::FromString("Combo Tree Editor"); }
    virtual FString GetWorldCentricTabPrefix() const override { return "ComboTree "; }
    virtual FLinearColor GetWorldCentricTabColorScale() const override { return FLinearColor(0.0f, 0.5f, 1.0f, 0.5f); }

    // FAssetEditorToolkit
    virtual void RegisterTabSpawners(const TSharedRef<FTabManager>& InTabManager) override;
    virtual void UnregisterTabSpawners(const TSharedRef<FTabManager>& InTabManager) override;

private:
    // 标签页生成方法
    TSharedRef<SDockTab> SpawnDetailsViewTab(const FSpawnTabArgs& Args);
    TSharedRef<SDockTab> SpawnGraphEditorTab(const FSpawnTabArgs& Args);

    void OnSelectedNodesChanged(const TSet<UObject*>& NewSelection);

    // 成员变量
    //TObjectPtr<UComboTree> ComboTree; // 当前编辑的资产(弱引用)
    //TObjectPtr<UComboGraph> ComboGraph;
    //UComboTreeGraph* ComboTreeGraph = nullptr;
    //UEdGraph* EdGraph = nullptr;
    TSharedPtr<IDetailsView> DetailsView;    // 属性面板
    TSharedPtr<SGraphEditor> GraphEditor;
};