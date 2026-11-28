#include "PlanForgeBuildingModule.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"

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
