#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "PlanForgeTypes.h"
#include "PlanForgeBuildingModule.generated.h"

/** 建筑模块资产：登记静态网格体/蓝图，供平面图拖入场景时实例化。 */
UCLASS(BlueprintType)
class PLANFORGE_API UPlanForgeBuildingModule : public UObject
{
    GENERATED_BODY()

public:
    UPlanForgeBuildingModule();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Module") FString DisplayName = TEXT("默认建筑模块");

    /** 键 -> 网格/蓝图。可在 Details 面板中继续添加新条目。 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Module") TArray<FPlanForgeModuleEntry> Entries;

    const FPlanForgeModuleEntry* FindEntry(FName Key) const;
};
