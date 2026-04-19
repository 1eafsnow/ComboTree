// Fill out your copyright notice in the Description page of Project Settings.


#include "ComboTree.h"
#include "ComboNode.h"
#include "ComboGraph.h"
#include "ComboGraphNode.h"

#define LOCTEXT_NAMESPACE "FComboTree"

UComboTree::UComboTree() : UObject::UObject()
{
	RootNode = CreateDefaultSubobject<UComboNode>(TEXT("Root Node"));
	ActiveNode = RootNode;
}

UComboNode* UComboTree::CreateComboNode(UComboNode* ParentNode, FString Link)
{
	UComboNode* Node = NewObject<UComboNode>();
	ParentNode->ChildNodes.Add(Link, Node);
	return Node;
}

bool UComboTree::Next(FString Link)
{
	if (ActiveNode == nullptr)
	{
		return false;
	}
	UComboNode** Combo = ActiveNode->ChildNodes.Find(Link);
	if (Combo)
	{
		ActiveNode = *Combo;
		return true;
	}
	Combo = RootNode->ChildNodes.Find(Link);
	if (Combo)
	{		
		ActiveNode = *Combo;
		return true;
	}
	return false;
}

void UComboTree::Init(UComboGraph* ComboGraph)
{
	UComboGraphNode* RootGraphNode = ComboGraph->RootNode;
	InitNode(RootNode, RootGraphNode);
}

void UComboTree::InitNode(UComboNode* ParentNode, UComboGraphNode* GraphNode)
{
	for (auto& Pin : GraphNode->FindPin(FString("Out"))->LinkedTo)
	{
		UComboGraphNode* ChildGraphNode = Cast<UComboGraphNode>(Pin->GetOwningNode());
		UComboNode* ChildNode = CreateComboNode(ParentNode, ChildGraphNode->Link.ToString());
		ChildNode->Montage = ChildGraphNode->Montage;
		/*
		FString Str;
		Str.Append(ChildGraphNode->Link.ToString());
		Str.Append(": ");
		Str.Append(ChildGraphNode->Montage->GetName());
		GEngine->AddOnScreenDebugMessage(-1, 10.0f, FColor::Red, Str);
		*/
		InitNode(ChildNode, ChildGraphNode);
	}
}

void UComboTree::Reset()
{
	ActiveNode = RootNode;
}

#undef LOCTEXT_NAMESPACE