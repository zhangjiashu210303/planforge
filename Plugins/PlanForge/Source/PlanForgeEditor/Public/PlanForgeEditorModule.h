#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FPlanForgeFloorPlanActions;
class FPlanForgeBuildingModuleActions;

class FPlanForgeEditorModule : public IModuleInterface
{
public:
    virtual void StartupModule() override;
    virtual void ShutdownModule() override;

private:
    TSharedPtr<FPlanForgeFloorPlanActions> FloorPlanActions;
    TSharedPtr<FPlanForgeBuildingModuleActions> ModuleActions;
};
