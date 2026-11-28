#include "PlanForgeEditorModule.h"
#include "PlanForgeAssetActions.h"
#include "PlanForgeActorFactory.h"
#include "PlanForgeFactories.h"
#include "AssetToolsModule.h"
#include "IAssetTools.h"

#define LOCTEXT_NAMESPACE "FPlanForgeEditorModule"

void FPlanForgeEditorModule::StartupModule()
{
    FloorPlanActions = MakeShared<FPlanForgeFloorPlanActions>();
    ModuleActions = MakeShared<FPlanForgeBuildingModuleActions>();

    if (FAssetToolsModule* AssetToolsModule = FModuleManager::GetModulePtr<FAssetToolsModule>(TEXT("AssetTools")))
    {
        IAssetTools& AssetTools = AssetToolsModule->Get();
        AssetTools.RegisterAssetTypeActions(FloorPlanActions.ToSharedRef());
        AssetTools.RegisterAssetTypeActions(ModuleActions.ToSharedRef());
    }
    // UActorFactory 子类会被 AssetSelection 自动发现，无需手动注册。
}

void FPlanForgeEditorModule::ShutdownModule()
{
    if (FAssetToolsModule* AssetToolsModule = FModuleManager::GetModulePtr<FAssetToolsModule>(TEXT("AssetTools")))
    {
        if (FloorPlanActions.IsValid()) AssetToolsModule->Get().UnregisterAssetTypeActions(FloorPlanActions.ToSharedRef());
        if (ModuleActions.IsValid()) AssetToolsModule->Get().UnregisterAssetTypeActions(ModuleActions.ToSharedRef());
    }
    FloorPlanActions.Reset();
    ModuleActions.Reset();
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FPlanForgeEditorModule, PlanForgeEditor)
