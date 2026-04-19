// Fill out your copyright notice in the Description page of Project Settings.


#include "ComboTreeFactory.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "ComboTree/Public/ComboTree.h"
#include "ComboTree/Public/ComboGraph.h"
#include "ComboTree/Public/ComboGraphNode.h"
#include "ComboTree/Public/ComboGraphSchema.h"

UComboTreeFactory::UComboTreeFactory()
{
    SupportedClass = UComboGraph::StaticClass();
    bCreateNew = true;    // 允许创建新资产
    bEditAfterNew = true; // 创建后立即编辑
}

UObject* UComboTreeFactory::FactoryCreateNew(UClass* InClass, UObject* InParent,
    FName InName, EObjectFlags Flags,
    UObject* Context, FFeedbackContext* Warn)
{
    // 创建并返回新的CustomAsset实例
    UComboGraph* AssetsObject  = NewObject<UComboGraph>(InParent, InClass, InName, Flags);
    AssetsObject->Schema = UComboGraphSchema::StaticClass();
    //AssetsObject->RootNode = AssetsObject->CreateGraphNode({ 0, 0 });
    //AssetsObject->RootNode->RemovePin(AssetsObject->RootNode->FindPin(FString("In")));
    
    return AssetsObject;
}

bool UComboTreeFactory::ShouldShowInNewMenu() const
{
    return true; // 显示在右键创建菜单中
}