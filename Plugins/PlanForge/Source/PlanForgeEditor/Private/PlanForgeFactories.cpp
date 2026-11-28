#include "PlanForgeFactories.h"
#include "PlanForgeFloorPlan.h"
#include "PlanForgeBuildingModule.h"

UPlanForgeFloorPlanFactory::UPlanForgeFloorPlanFactory()
{
    bCreateNew = true;
    bEditAfterNew = true;
    SupportedClass = UPlanForgeFloorPlan::StaticClass();
}

UObject* UPlanForgeFloorPlanFactory::FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
    return NewObject<UPlanForgeFloorPlan>(InParent, Class, Name, Flags | RF_Transactional);
}

UPlanForgeBuildingModuleFactory::UPlanForgeBuildingModuleFactory()
{
    bCreateNew = true;
    bEditAfterNew = true;
    SupportedClass = UPlanForgeBuildingModule::StaticClass();
}

UObject* UPlanForgeBuildingModuleFactory::FactoryCreateNew(UClass* Class, UObject* InParent, FName Name, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn)
{
    return NewObject<UPlanForgeBuildingModule>(InParent, Class, Name, Flags | RF_Transactional);
}
