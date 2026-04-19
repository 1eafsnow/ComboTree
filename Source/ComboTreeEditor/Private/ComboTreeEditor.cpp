#include "ComboTreeEditor.h"
#include "ComboTree/Public/ComboTree.h"
#include "ComboTree/Public/ComboGraph.h"
#include "ComboTree/Public/ComboGraphNode.h"
#include "PropertyEditorModule.h"
#include "Widgets/Docking/SDockTab.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "EditorStyleSet.h"

// 初始化静态常量
const FName FComboTreeEditor::EditorName(TEXT("ComboTreeEditor"));
const FName FComboTreeEditor::DetailsViewTabName(TEXT("ComboTreeEditor_Details"));
const FName FComboTreeEditor::GraphEditorTabName(TEXT("ComboTreeEditor_Graph"));

#define LOCTEXT_NAMESPACE "ComboTreeEditor"

FComboTreeEditor::FComboTreeEditor()
{
    // 构造函数初始化
    // 注意：大部分初始化工作在InitEditor中完成
}

void FComboTreeEditor::InitEditor(
    EToolkitMode::Type Mode,
    const TSharedPtr<class IToolkitHost>& InitToolkitHost,
    UComboGraph* InComboGraph)
{
    // 设置默认布局 - 三面板布局
    const TSharedRef<FTabManager::FLayout> Layout = FTabManager::NewLayout("ComboTreeEditor_Layout")
        ->AddArea
        (
            FTabManager::NewPrimaryArea()->SetOrientation(Orient_Vertical)
            ->Split
            (
                FTabManager::NewSplitter()->SetOrientation(Orient_Horizontal)
                ->Split
                (
                    FTabManager::NewStack()
                    ->SetSizeCoefficient(0.8f) // 属性面板占30%宽度
                    ->AddTab(GraphEditorTabName, ETabState::OpenedTab)
                )
                ->Split
                (
                    FTabManager::NewStack()
                    ->SetSizeCoefficient(0.2f) // 右侧面板占70%宽度
                    ->AddTab(DetailsViewTabName, ETabState::OpenedTab)
                )
            )
        );

    // 初始化资产编辑器
    const bool bCreateDefaultToolbar = true;
    const bool bCreateDefaultMenu = true;

    FAssetEditorToolkit::InitAssetEditor(
        Mode,                        // 编辑器模式
        InitToolkitHost,             // 主编辑器引用
        EditorName,                  // 编辑器名称
        Layout,                      // 布局配置
        bCreateDefaultMenu,          // 创建默认菜单
        bCreateDefaultToolbar,       // 创建默认工具栏
        InComboGraph                 // 编辑的对象
    );

}

void FComboTreeEditor::RegisterTabSpawners(const TSharedRef<FTabManager>& InTabManager)
{
    TSharedRef<FWorkspaceItem> MenuGroup = TabManager->AddLocalWorkspaceMenuCategory(LOCTEXT("MenuGroup", "Editor"));
    // 先调用父类实现
    FAssetEditorToolkit::RegisterTabSpawners(InTabManager);

    // 注册属性标签页
    InTabManager->RegisterTabSpawner(DetailsViewTabName, FOnSpawnTab::CreateRaw(this, &FComboTreeEditor::SpawnDetailsViewTab))
        .SetDisplayName(LOCTEXT("DetailsViewTab", "Details")).SetGroup(MenuGroup);

    InTabManager->RegisterTabSpawner(GraphEditorTabName, FOnSpawnTab::CreateRaw(this, &FComboTreeEditor::SpawnGraphEditorTab))
        .SetDisplayName(LOCTEXT("GraphEditorTab", "Graph")).SetGroup(MenuGroup);
}

void FComboTreeEditor::UnregisterTabSpawners(const TSharedRef<FTabManager>& InTabManager)
{
    FAssetEditorToolkit::UnregisterTabSpawners(InTabManager);
    InTabManager->UnregisterTabSpawner(DetailsViewTabName);
    InTabManager->UnregisterTabSpawner(GraphEditorTabName);
}

TSharedRef<SDockTab> FComboTreeEditor::SpawnDetailsViewTab(const FSpawnTabArgs& Args)
{
    // 初始化属性面板
    FPropertyEditorModule& PropertyModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");

    // 配置属性视图参数
    FDetailsViewArgs DetailsArgs;
    DetailsArgs.bAllowSearch = true;          // 启用搜索功能
    DetailsArgs.NameAreaSettings = FDetailsViewArgs::HideNameArea; // 隐藏名称区域
    DetailsArgs.bHideSelectionTip = true;     // 隐藏选择提示

    // 创建属性视图
    DetailsView = PropertyModule.CreateDetailView(DetailsArgs);
    DetailsView->SetObject(GetEditingObject());    // 设置要编辑的对象
    
    return SNew(SDockTab)
        .Label(LOCTEXT("PropertiesTab_Title", "Details"))
        [
            DetailsView.ToSharedRef() // 嵌入属性视图
        ];
}

TSharedRef<SDockTab> FComboTreeEditor::SpawnGraphEditorTab(const FSpawnTabArgs& Args)
{
    SGraphEditor::FGraphEditorEvents InEvents;
    InEvents.OnSelectionChanged = SGraphEditor::FOnSelectionChanged::CreateSP(this, &FComboTreeEditor::OnSelectedNodesChanged);
    
    GraphEditor = SNew(SGraphEditor).GraphToEdit(Cast<UEdGraph>(GetEditingObject())).GraphEvents(InEvents);

    return SNew(SDockTab)
        [
            GraphEditor.ToSharedRef()
        ];
}

void FComboTreeEditor::OnSelectedNodesChanged(const TSet<UObject*>& NewSelection)
{
    TArray<UObject*> Selection;

    for (UObject* SelectionEntry : NewSelection)
    {
        Selection.Add(SelectionEntry);
    }
    if (Selection.Num() == 0)
    {
        DetailsView->SetObject(GetEditingObject());
    }
    else
    {
        DetailsView->SetObjects(Selection);
        UComboGraphNode* GraphNode = Cast<UComboGraphNode>(Selection[0]);
        DetailsView->SetObject(Cast<UObject>(GraphNode));
    }
}

#undef LOCTEXT_NAMESPACE