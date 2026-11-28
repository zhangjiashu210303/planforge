#include "PlanForgeBuildingModule.h"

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
