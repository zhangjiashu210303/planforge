#include "PlanForgeBuildingModule.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/SoftObjectPath.h"

namespace
{
    /** 引擎自带基础立方体：100x100x100cm，pivot 在中心。作为所有模块的默认兜底网格。 */
    TSoftObjectPtr<UStaticMesh> GetFallbackMesh()
    {
        return TSoftObjectPtr<UStaticMesh>(FSoftObjectPath(TEXT("/Engine/BasicShapes/Cube.Cube")));
    }
}

UPlanForgeBuildingModule::UPlanForgeBuildingModule()
{
    struct FDef { const TCHAR* Key; const TCHAR* Name; double Base; };
    const FDef Defs[] = {
        { TEXT("Wall"),   TEXT("墙体"), 1.0 },
        { TEXT("Door"),   TEXT("门"),   1.0 },
        { TEXT("Window"), TEXT("窗"),   1.0 },
        { TEXT("Column"), TEXT("柱"),   1.0 },
        { TEXT("Sofa"),   TEXT("沙发"), 1.0 },
        { TEXT("Bed"),    TEXT("床"),   1.0 },
        { TEXT("Table"),  TEXT("桌椅"), 1.0 }
    };
    for (const FDef& D : Defs)
    {
        FPlanForgeModuleEntry E;
        E.Key = D.Key;
        E.DisplayName = D.Name;
        E.BaseLength = D.Base;
        E.StaticMesh = GetFallbackMesh();   // 默认绑定 Cube，保证拖入即可拼搭
        E.BaseSize = FVector(100, 100, 100);
        Entries.Add(E);
    }
}

const FPlanForgeModuleEntry* UPlanForgeBuildingModule::FindEntry(FName Key) const
{
    for (const FPlanForgeModuleEntry& E : Entries)
    {
        if (E.Key == Key)
        {
            return &E;
        }
    }
    return nullptr;
}

int32 UPlanForgeBuildingModule::AutoRegisterMeshes(const TArray<UStaticMesh*>& Meshes, bool bOverwrite)
{
    int32 Changed = 0;
    for (UStaticMesh* Mesh : Meshes)
    {
        if (!Mesh)
        {
            continue;
        }
        FString Name = Mesh->GetName();
        // SM_PF_Wall -> Wall（剥掉 SM_ 与 PF_ 前缀）
        Name.RemoveFromStart(TEXT("SM_PF_"), ESearchCase::IgnoreCase);
        Name.RemoveFromStart(TEXT("SM_"), ESearchCase::IgnoreCase);
        if (Name.IsEmpty())
        {
            continue;
        }
        const FName Key(*Name);
        if (FPlanForgeModuleEntry* Found = const_cast<FPlanForgeModuleEntry*>(FindEntry(Key)))
        {
            if (bOverwrite && Found->StaticMesh.Get() != Mesh)
            {
                Found->StaticMesh = Mesh;
                ++Changed;
            }
        }
        else
        {
            FPlanForgeModuleEntry E;
            E.Key = Key;
            E.DisplayName = Name;
            E.StaticMesh = Mesh;
            Entries.Add(E);
            ++Changed;
        }
    }
    return Changed;
}

void UPlanForgeBuildingModule::SetMaterialForKey(FName Key, UMaterialInterface* Material)
{
    if (FPlanForgeModuleEntry* Found = const_cast<FPlanForgeModuleEntry*>(FindEntry(Key)))
    {
        Found->Material = Material;
    }
    else
    {
        FPlanForgeModuleEntry E;
        E.Key = Key;
        E.DisplayName = Key.ToString();
        E.Material = Material;
        Entries.Add(E);
    }
}
