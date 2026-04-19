#pragma once
#include "AssetTypeActions_Base.h"

class FComboTreeActions : public FAssetTypeActions_Base
{
public:
    explicit FComboTreeActions(EAssetTypeCategories::Type InAssetCategory);

    //~ Begin IAssetTypeActions Interface

    // 返回资产显示名称
    virtual FText GetName() const override;

    // 返回资产颜色(用于内容浏览器中的图标颜色)
    virtual FColor GetTypeColor() const override;

    // 返回支持的资产类
    virtual UClass* GetSupportedClass() const override;

    // 打开资产编辑器(双击或右键打开时调用)
    virtual void OpenAssetEditor(const TArray<UObject*>& InObjects, TSharedPtr<class IToolkitHost> EditWithinLevelEditor) override;

    // 返回资产分类(用于内容浏览器过滤)
    virtual uint32 GetCategories() override;

    //~ End IAssetTypeActions Interface

private:
    EAssetTypeCategories::Type AssetCategory;
};