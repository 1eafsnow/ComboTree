// Fill out your copyright notice in the Description page of Project Settings.


#include "ComboGraph.h"
#include "ComboGraphNode.h"

UComboGraph::UComboGraph() : UEdGraph::UEdGraph()
{	
	RootNode = CreateDefaultSubobject<UComboGraphNode>(TEXT("Root Node"));
	RootNode->SetFlags(RF_Transactional);
	RootNode->Rename(nullptr, this, REN_NonTransactional);
	RootNode->CreateNewGuid();
	RootNode->NodePosX = 0;
	RootNode->NodePosY = 0;
	RootNode->AllocateDefaultPins();
	RootNode->RemovePin(RootNode->FindPin(FString("In")));

	AddNode(RootNode);
	Modify();
}

UComboGraphNode* UComboGraph::CreateGraphNode(const FVector2D NodeLocation)
{
	UComboGraphNode* GraphNode = Cast<UComboGraphNode>(CreateNode(UComboGraphNode::StaticClass()));
	GraphNode->SetFlags(RF_Transactional);
	GraphNode->Rename(nullptr, this, REN_NonTransactional);
	GraphNode->CreateNewGuid();
	GraphNode->NodePosX = NodeLocation.X;
	GraphNode->NodePosY = NodeLocation.Y;
	GraphNode->AllocateDefaultPins();

	AddNode(GraphNode);
	Modify();

	return GraphNode;
}

UComboGraphNode* UComboGraph::CreateGraphNode(UEdGraphPin* FromPin, const FVector2D NodeLocation)
{
	UComboGraphNode* ChildNode = CreateGraphNode(NodeLocation);
	//const UEdGraphSchema* GraphSchema = ParentGraph->GetSchema();
	//GraphSchema->TryCreateConnection(FromPin, GraphNode->FindPin(FString("In")));
	FromPin->MakeLinkTo(ChildNode->FindPin(FString("In")));

	return ChildNode;
}
