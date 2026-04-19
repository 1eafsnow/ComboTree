// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "ComboTreeFactory.generated.h"

UCLASS()
class COMBOTREEEDITOR_API UComboTreeFactory : public UFactory
{
	GENERATED_BODY()

public:
    UComboTreeFactory();

    //~ Begin UFactory Interface
    virtual UObject* FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName,
        EObjectFlags Flags, UObject* Context,
        FFeedbackContext* Warn) override;

    virtual bool ShouldShowInNewMenu() const override;
    //~ End UFactory Interface
};
