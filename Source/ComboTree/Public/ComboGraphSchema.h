// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EdGraph/EdGraphSchema.h"
#include "ComboGraphSchema.generated.h"

UCLASS(Blueprintable, BlueprintType, meta = (DisplayName = "Combo Graph Schema"))
class COMBOTREE_API UComboGraphSchema : public UEdGraphSchema
{
	GENERATED_BODY()

protected:

	inline static FName NodeContextMenuSection{ "NodeContextMenuSection" };
	inline static FName PinContextMenuSection{ "PinContextMenuSection" };

public:

	/** Begin UEdGraphSchema Interface */

	// 右键空白处或者拖拽引脚调用函数
	virtual void GetGraphContextActions(FGraphContextMenuBuilder& ContextMenuBuilder) const override;
	// 右键一个节点或者引脚出现的函数
	virtual void GetContextMenuActions(UToolMenu* Menu, UGraphNodeContextMenuContext* Context) const override;

	/** End UEdGraphSchema Interface */
};

USTRUCT()
struct FComboGraphSchemaAction_PrintHello : public FEdGraphSchemaAction
{
	GENERATED_USTRUCT_BODY()

public:

	FComboGraphSchemaAction_PrintHello();

	// 核心函数
	virtual UEdGraphNode* PerformAction(UEdGraph* ParentGraph, UEdGraphPin* FromPin, const FVector2D Location, bool bSelectNewNode) override;
};

USTRUCT()
struct FComboGraphSchemaAction_NewNode : public FEdGraphSchemaAction
{
	GENERATED_USTRUCT_BODY()
public:
	FComboGraphSchemaAction_NewNode();

	virtual UEdGraphNode* PerformAction(UEdGraph* ParentGraph, UEdGraphPin* FromPin, const FVector2D Location, bool bSelectNewNode) override;
};
