// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "ComboTree.generated.h"

class UComboNode;
class UComboGraph;
class UComboGraphNode;

UCLASS(Blueprintable, BlueprintType, meta = (DisplayName = "Combo Tree"))
class COMBOTREE_API UComboTree : public UObject
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName Name;

	UComboNode* RootNode;
	UComboNode* ActiveNode;

	UComboTree();

	UComboNode* CreateComboNode(UComboNode* ParentNode, FString Link);

	bool Next(FString Link);

	void Init(UComboGraph* ComboGraph);
	void InitNode(UComboNode* ParentNode, UComboGraphNode* GraphNode);

	void Reset();
};
