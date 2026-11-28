#include "PlanForgeAssetActions.h"
#include "PlanForgeFloorPlan.h"
#include "PlanForgeBuildingModule.h"
#include "SPlanForgeEditorWidget.h"
#include "AssetToolsModule.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/SWindow.h"
#include "PropertyEditorModule.h"
#include "IDetailsView.h"

UClass* FPlanForgeFloorPlanActions::GetSupportedClass() const
{
    return UPlanForgeFloorPlan::StaticClass();
}

uint32 FPlanForgeFloorPlanActions::GetCategories()
{
    return EAssetTypeCategories::Misc;
}

void FPlanForgeFloorPlanActions::OpenAssetEditor(const TArray<UObject*>& InObjects, TSharedPtr<IToolkitHost> EditWithinLevelEditor)
{
    for (UObject* Obj : InObjects)
    {
        UPlanForgeFloorPlan* Asset = Cast<UPlanForgeFloorPlan>(Obj);
        if (!Asset) continue;
        const FString Title = FString::Printf(TEXT("PlanForge - %s"), *Asset->GetName());
        TSharedRef<SWindow> Window = SNew(SWindow)
            .Title(FText::FromString(Title))
            .ClientSize(FVector2D(1400, 900))
            .SupportsMaximize(true)
            [
                SNew(SPlanForgeEditorWidget).Asset(Asset)
            ];
        FSlateApplication::Get().AddWindow(Window);
    }
}

UClass* FPlanForgeBuildingModuleActions::GetSupportedClass() const
{
    return UPlanForgeBuildingModule::StaticClass();
}

uint32 FPlanForgeBuildingModuleActions::GetCategories()
{
    return EAssetTypeCategories::Misc;
}

void FPlanForgeBuildingModuleActions::OpenAssetEditor(const TArray<UObject*>& InObjects, TSharedPtr<IToolkitHost> EditWithinLevelEditor)
{
    FPropertyEditorModule& PropertyModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>(TEXT("PropertyEditor"));
    FDetailsViewArgs Args;
    Args.bAllowSearch = true;
    Args.NameAreaSettings = FDetailsViewArgs::HideNameArea;

    for (UObject* Obj : InObjects)
    {
        UPlanForgeBuildingModule* Asset = Cast<UPlanForgeBuildingModule>(Obj);
        if (!Asset) continue;
        TSharedPtr<IDetailsView> Details = PropertyModule.CreateDetailView(Args);
        Details->SetObject(Asset);
        const FString Title = FString::Printf(TEXT("建筑模块 - %s"), *Asset->GetName());
        TSharedRef<SWindow> Window = SNew(SWindow)
            .Title(FText::FromString(Title))
            .ClientSize(FVector2D(700, 800))
            [
                Details.ToSharedRef()
            ];
        FSlateApplication::Get().AddWindow(Window);
    }
}
