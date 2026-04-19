// Fill out your copyright notice in the Description page of Project Settings.


#include "ComboGraphSchema.h"
#include "ComboGraph.h"
#include "ComboGraphNode.h"
#include "Framework/Commands/GenericCommands.h"

#define LOCTEXT_NAMESPACE "FComboTree"

void UComboGraphSchema::GetGraphContextActions(FGraphContextMenuBuilder& ContextMenuBuilder) const
{

	const TSharedPtr<FComboGraphSchemaAction_PrintHello> Action = MakeShareable(new FComboGraphSchemaAction_PrintHello);
	ContextMenuBuilder.AddAction(Action);

	const TSharedPtr<FComboGraphSchemaAction_NewNode> CreateNodeAction = MakeShareable(new FComboGraphSchemaAction_NewNode);
	ContextMenuBuilder.AddAction(CreateNodeAction);

	Super::GetGraphContextActions(ContextMenuBuilder);
}

void UComboGraphSchema::GetContextMenuActions(UToolMenu* Menu, UGraphNodeContextMenuContext* Context) const
{
	if (Context->Node)
	{
		FToolMenuSection& Section = Menu->AddSection(NodeContextMenuSection, LOCTEXT("NodeContextMenuSection", "Node Menu"));
		Section.AddMenuEntry(FGenericCommands::Get().Copy);
		Section.AddMenuEntry(FGenericCommands::Get().Cut);
		Section.AddMenuEntry(FGenericCommands::Get().Paste);
		Section.AddMenuEntry(FGenericCommands::Get().Delete);
	}
	if (Context->Pin)
	{
		FToolMenuSection& Section = Menu->AddSection(PinContextMenuSection, LOCTEXT("PinContextMenuSection", "Pin Menu"));
		Section.AddMenuEntry(FGenericCommands::Get().Delete);
	}
	Super::GetContextMenuActions(Menu, Context);
}

FComboGraphSchemaAction_PrintHello::FComboGraphSchemaAction_PrintHello() :FEdGraphSchemaAction(
	LOCTEXT("SpecialActionsCategory", "Special Actions Category"),
	LOCTEXT("PrintHelloAction", "Print Hello Action"),
	LOCTEXT("PrintHelloTooltip", "Print Hello Tooltip"),
	0
)
{

}

UEdGraphNode* FComboGraphSchemaAction_PrintHello::PerformAction(UEdGraph* ParentGraph, UEdGraphPin* FromPin,
	const FVector2D Location, bool bSelectNewNode)
{
	if (FromPin)
	{
		FMessageDialog::Open(EAppMsgType::Ok, LOCTEXT("PrintActionWithPin", "Hello World£¬With Node"));
	}
	else
	{
		FMessageDialog::Open(EAppMsgType::Ok, LOCTEXT("PrintActionWithoutPin", "Hello World"));
	}
	return nullptr;
}

FComboGraphSchemaAction_NewNode::FComboGraphSchemaAction_NewNode() :FEdGraphSchemaAction(
	LOCTEXT("CreateNodeCategory", "Create Node Category"),
	LOCTEXT("CreateOutNodeAction", "Create Out Node Action"),
	LOCTEXT("CreateOutNodeTooltip", "Create Out Node Tooltip"),
	0
)
{

}

UEdGraphNode* FComboGraphSchemaAction_NewNode::PerformAction(UEdGraph* ParentGraph, UEdGraphPin* FromPin,
	const FVector2D Location, bool bSelectNewNode)
{
	if (FromPin)
	{
		UComboGraph* Graph = Cast<UComboGraph>(ParentGraph);
		UComboGraphNode* GraphNode = Graph->CreateGraphNode(FromPin, Location);
	}
	else
	{
		FMessageDialog::Open(EAppMsgType::Ok, LOCTEXT("PrintActionWithoutPin", "No Pin"));
	}

	return nullptr;
}

#undef LOCTEXT_NAMESPACE
