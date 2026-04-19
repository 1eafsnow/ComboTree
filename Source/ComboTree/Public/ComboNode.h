// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "ComboNode.generated.h"

UCLASS(Blueprintable, BlueprintType, meta = (DisplayName = "Combo Node"))
class COMBOTREE_API UComboNode : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName Name;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName Link;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimMontage* Montage;

	UComboNode* ParentNode;
	TMap<FString, UComboNode*> ChildNodes;

	UComboNode();
	virtual void PostInitProperties() override;
};
