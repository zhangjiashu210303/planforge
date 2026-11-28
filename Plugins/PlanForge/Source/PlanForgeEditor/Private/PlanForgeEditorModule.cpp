#include "PlanForgeEditorModule.h"
#include "PlanForgeAssetActions.h"
#include "PlanForgeActorFactory.h"
#include "PlanForgeFactories.h"
#include "PlanForgeStyle.h"
#include "AssetToolsModule.h"
#include "IAssetTools.h"
#include "EditorModeRegistry.h"
#include "Styling/SlateIcon.h"
#include "WallBuilderEditorMode.h"
#include "WallBuilderEditorModeCommands.h"

#define LOCTEXT_NAMESPACE "FPlanForgeEditorModule"

void FPlanForgeEditorModule::StartupModule()
{
    // 注册自定义 Slate 样式集（图标 brush）
    FPlanForgeStyle::Initialize();

    FloorPlanActions = MakeShared<FPlanForgeFloorPlanActions>();
    ModuleActions = MakeShared<FPlanForgeBuildingModuleActions>();

    if (FAssetToolsModule* AssetToolsModule = FModuleManager::GetModulePtr<FAssetToolsModule>(TEXT("AssetTools")))
    {
        IAssetTools& AssetTools = AssetToolsModule->Get();
        AssetTools.RegisterAssetTypeActions(FloorPlanActions.ToSharedRef());
        AssetTools.RegisterAssetTypeActions(ModuleActions.ToSharedRef());
    }
    // UActorFactory 子类会被 AssetSelection 自动发现，无需手动注册。

    // === WallBuilder 编辑器模式（合并进 PlanForge） ===
    FWallBuilderEditorModeCommands::Register();
    FEditorModeRegistry::Get().RegisterMode<UWallBuilderEditorMode>(
        UWallBuilderEditorMode::EM_WallBuilderEditorModeId,
        LOCTEXT("WallBuilderMode", "WallBuilder"),
        FSlateIcon(FPlanForgeStyle::GetStyleSetName(), "PlanForge.WallTool"),
        true);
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

    // === WallBuilder 清理 ===
    FEditorModeRegistry::Get().UnregisterMode(UWallBuilderEditorMode::EM_WallBuilderEditorModeId);
    FWallBuilderEditorModeCommands::Unregister();

    // 注销自定义 Slate 样式集
    FPlanForgeStyle::Shutdown();
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FPlanForgeEditorModule, PlanForgeEditor)
