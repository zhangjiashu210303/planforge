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
    // 前向声明补充（SetMaterialForKey 用到）
    // UMaterialInterface 已由 PlanForgeTypes.h 前向声明
    UPlanForgeBuildingModule();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Module") FString DisplayName = TEXT("默认建筑模块");

    /** 键 -> 网格/蓝图。可在 Details 面板中继续添加新条目。 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Module") TArray<FPlanForgeModuleEntry> Entries;

    const FPlanForgeModuleEntry* FindEntry(FName Key) const;

    /**
     * 按静态网格体名称的语义键批量登记到 Entries。
     * 例如 SM_PF_Wall -> Wall、SM_PF_Sofa -> Sofa。
     * 由导入脚本/编辑器加载好网格后传入，避免运行时依赖 AssetRegistry。
     * @param Meshes       已加载的 StaticMesh（可含 nullptr，自动跳过）
     * @param bOverwrite   已存在的键是否覆盖其 StaticMesh 引用
     * @return 新增或更新的条目数量
     */
    UFUNCTION(BlueprintCallable, Category = "PlanForge|Module")
    int32 AutoRegisterMeshes(const TArray<UStaticMesh*>& Meshes, bool bOverwrite = true);

    /** 为指定键设置材质（软引用），不存在则新建条目。 */
    UFUNCTION(BlueprintCallable, Category = "PlanForge|Module")
    void SetMaterialForKey(FName Key, UMaterialInterface* Material);
};
