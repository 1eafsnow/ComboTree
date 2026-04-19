// Fill out your copyright notice in the Description page of Project Settings.


#include "ComboGraphNode.h"
#include "Editor/BlueprintGraph/Classes/EdGraphSchema_K2.h"

#define LOCTEXT_NAMESPACE "ComboTree"

void UComboGraphNode::AllocateDefaultPins()
{
	//CreatePin(EGPD_Input, UEdGraphSchema_K2::PC_String, NAME_None, nullptr, TEXT("In"));
	//CreatePin(EGPD_Output, GraphNodePinCategory, GraphNodePinSubCategory, nullptr, TEXT("Out"));
	CreatePin(EGPD_Input, GraphNodePinCategory, GraphNodePinSubCategory, nullptr, TEXT("In"));
	CreatePin(EGPD_Output, GraphNodePinCategory, GraphNodePinSubCategory, nullptr, TEXT("Out"));
}

FText UComboGraphNode::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
	//Super::GetNodeTitle(TitleType);
	return LOCTEXT("ComboGraphNodeTitle", "Combo Graph Node");
}

FLinearColor UComboGraphNode::GetNodeTitleColor() const
{
	return FLinearColor::Green;
}

FText UComboGraphNode::GetTooltipText() const
{
	return LOCTEXT("ComboGraphNodeTooltip", "Combo Graph Node Tooltip");
}

#undef LOCTEXT_NAMESPACE
