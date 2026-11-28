#pragma once

#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "PlanForgeFactories.generated.h"

UCLASS()
class UPlanForgeFloorPlanFactory : public UFactory
{
    GENERATED_BODY()
public:
    UPlanForgeFloorPlanFactory();
    virtual UObject* FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn) override;
};

UCLASS()
class UPlanForgeBuildingModuleFactory : public UFactory
{
    GENERATED_BODY()
public:
    UPlanForgeBuildingModuleFactory();
    virtual UObject* FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn) override;
};
