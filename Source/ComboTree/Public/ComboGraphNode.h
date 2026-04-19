// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EdGraph/EdGraphNode.h"
#include "ComboGraphNode.generated.h"

class UComboNode;

UCLASS(Blueprintable, BlueprintType, meta = (DisplayName = "Combo Graph Node"))
class COMBOTREE_API UComboGraphNode : public UEdGraphNode
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName Name;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FName Link;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	UAnimMontage* Montage;

	inline static FName GraphNodePinCategory{ "InputPinCategory" };
	inline static FName GraphNodePinSubCategory{ "InputPinSubCategory" };

	/** Begin UEdGraphNode Interface */


	virtual void AllocateDefaultPins() override;

	virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;

	virtual FLinearColor GetNodeTitleColor() const override;

	virtual FText GetTooltipText() const override;
};
