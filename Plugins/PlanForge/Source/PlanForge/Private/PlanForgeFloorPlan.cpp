#include "PlanForgeFloorPlan.h"

UPlanForgeFloorPlan::UPlanForgeFloorPlan()
{
    AddDefaultLayers();
}

void UPlanForgeFloorPlan::AddDefaultLayers()
{
    if (Layers.Num() > 0)
    {
        return;
    }

    struct FDef { const TCHAR* Id; const TCHAR* Name; FLinearColor Color; };
    const FDef Defs[] = {
        { TEXT("walls"),       TEXT("墙体"),   FLinearColor(0.86f, 0.90f, 0.94f) },
        { TEXT("openings"),    TEXT("门窗"),   FLinearColor(0.34f, 0.76f, 1.00f) },
        { TEXT("furniture"),   TEXT("家具"),   FLinearColor(0.65f, 0.55f, 0.98f) },
        { TEXT("annotations"), TEXT("标注"),   FLinearColor(1.00f, 0.78f, 0.34f) },
        { TEXT("other"),       TEXT("房间/其他"), FLinearColor(0.49f, 0.88f, 0.63f) }
    };

    for (const FDef& D : Defs)
    {
        FPlanForgeLayer L;
        L.Id = FGuid::NewGuid();
        L.Key = D.Id;
        L.Name = D.Name;
        L.Color = D.Color;
        // 保持同一锚点，多层时自动上下对齐
        L.Anchor = FVector2D::ZeroVector;
        L.ZOffset = 0;
        Layers.Add(L);
    }
}

FString UPlanForgeFloorPlan::GetLayerName(const FString& LayerId) const
{
    // LayerId 在本版本中存的是图层名，也可扩展为 Id 查找
    return LayerId;
}
