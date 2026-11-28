#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "PlanForgeTypes.h"
#include "PlanForgeFloorPlan.generated.h"

/** 双击打开独立编辑器的平面图资产。 */
UCLASS(BlueprintType)
class PLANFORGE_API UPlanForgeFloorPlan : public UObject
{
    GENERATED_BODY()

public:
    UPlanForgeFloorPlan();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Document") FString Title = TEXT("住宅平面图");
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Document") double GridSize = 0.5;

    /** 建筑层高（米）。 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Building", meta = (ClampMin = "0.5", ClampMax = "20.0")) double Height = 3.0;

    /** 多层模式：每个图层按 ZOffset 生成一层。 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Building") bool bMultiLayer = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Building") TArray<FPlanForgeLayer> Layers;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Document") TArray<FPlanForgeObject> Objects;

    /** 引用的建筑模块资产（第二种 UAsset）。 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Building") TSoftObjectPtr<class UPlanForgeBuildingModule> ModuleAsset;

    void AddDefaultLayers();
    FString GetLayerName(const FString& LayerId) const;
};
