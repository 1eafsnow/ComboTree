// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EdGraph/EdGraph.h"
#include "ComboGraph.generated.h"

class UComboGraphNode;

UCLASS(Blueprintable, BlueprintType, meta = (DisplayName = "Combo Graph"))
class COMBOTREE_API UComboGraph : public UEdGraph
{
	GENERATED_BODY()

public:
	UComboGraphNode* RootNode;

	UComboGraph();

	UComboGraphNode* CreateGraphNode(const FVector2D NodeLocation);
	UComboGraphNode* CreateGraphNode(UEdGraphPin* FromPin, const FVector2D NodeLocation);
	
};
