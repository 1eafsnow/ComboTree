#include "ComboTreeActions.h"
#include "ComboTreeEditor.h"
#include "ComboTree/Public/ComboTree.h"
#include "ComboTree/Public/ComboGraph.h"


#define LOCTEXT_NAMESPACE "ComboTreeEditor"

FComboTreeActions::FComboTreeActions(EAssetTypeCategories::Type InAssetCategory)
    : AssetCategory(InAssetCategory)
{
}

FText FComboTreeActions::GetName() const
{
    return LOCTEXT("ComboTreeEditor", "Combo Tree");
}

FColor FComboTreeActions::GetTypeColor() const
{
    return FColor(0, 128, 255); // 蓝色
}

UClass* FComboTreeActions::GetSupportedClass() const
{
    return UComboGraph::StaticClass();
}

void FComboTreeActions::OpenAssetEditor(const TArray<UObject*>& InObjects,
    TSharedPtr<class IToolkitHost> EditWithinLevelEditor)
{
    //FAssetTypeActions_Base::OpenAssetEditor(InObjects, EditWithinLevelEditor);
    
    // 确定编辑器模式：
    // - WorldCentric: 嵌入到主编辑器窗口
    // - Standalone: 独立窗口
    const EToolkitMode::Type Mode = EditWithinLevelEditor.IsValid()
        ? EToolkitMode::WorldCentric
        : EToolkitMode::Standalone;

    // 为每个选中的资产创建编辑器实例
    for (auto ObjIt = InObjects.CreateConstIterator(); ObjIt; ++ObjIt)
    {
        if (UComboGraph* ComboGraphAsset = Cast<UComboGraph>(*ObjIt))
        {
            TSharedRef<FComboTreeEditor> NewEditor(new FComboTreeEditor());
            NewEditor->InitEditor(Mode, EditWithinLevelEditor, ComboGraphAsset);
        }
    }    
}

uint32 FComboTreeActions::GetCategories()
{
    // 返回资产分类，用于内容浏览器过滤
    return AssetCategory;
}

#undef LOCTEXT_NAMESPACE