#include "PlanForgeActorFactory.h"
#include "PlanForgeFloorPlan.h"
#include "PlanForgeBuildingModule.h"
#include "PlanForgeBuildingActor.h"
#include "AssetData.h"

UPlanForgeActorFactory::UPlanForgeActorFactory()
{
    DisplayName = FText::FromString(TEXT("PlanForge 建筑"));
    NewActorClass = APlanForgeBuildingActor::StaticClass();
}

bool UPlanForgeActorFactory::CanCreateActorFrom(const FAssetData& AssetData, FText& OutErrorMsg)
{
    if (!AssetData.IsValid())
    {
        OutErrorMsg = FText::FromString(TEXT("无效资产"));
        return false;
    }
    return AssetData.IsInstanceOf(UPlanForgeFloorPlan::StaticClass());
}

AActor* UPlanForgeActorFactory::GetDefaultActor(const FAssetData& AssetData)
{
    return APlanForgeBuildingActor::StaticClass()->GetDefaultObject<AActor>();
}

bool UPlanForgeActorFactory::PostSpawnActor(UObject* Asset, AActor* NewActor)
{
    UPlanForgeFloorPlan* FloorPlan = Cast<UPlanForgeFloorPlan>(Asset);
    APlanForgeBuildingActor* Building = Cast<APlanForgeBuildingActor>(NewActor);
    if (!FloorPlan || !Building)
    {
        return false;
    }
    Building->FloorPlan = FloorPlan;
    UPlanForgeBuildingModule* Module = FloorPlan->ModuleAsset.LoadSynchronous();
    if (!Module)
    {
        // 平面图未指定模块资产时，创建一个带 Cube 兜底的默认模块，保证拖入即可拼搭。
        Module = NewObject<UPlanForgeBuildingModule>(Building, TEXT("PF_DefaultRuntimeModule"));
    }
    Building->ModuleAsset = Module;
    Building->HeightOverride = FloorPlan->Height;
    Building->RebuildBuilding();
    return true;
}
