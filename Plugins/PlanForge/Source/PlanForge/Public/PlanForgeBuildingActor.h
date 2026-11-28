#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Components/ChildActorComponent.h"
#include "PlanForgeBuildingActor.generated.h"

class UPlanForgeFloorPlan;
class UPlanForgeBuildingModule;
class UInstancedStaticMeshComponent;

/**
 * 把 UPlanForgeFloorPlan 拖入场景时生成的建筑 Actor。
 * 全部使用模块资产中的 StaticMesh 通过 UInstancedStaticMeshComponent 实例化；
 * 不使用 ProceduralMeshComponent。
 */
UCLASS(BlueprintType)
class PLANFORGE_API APlanForgeBuildingActor : public AActor
{
    GENERATED_BODY()

public:
    APlanForgeBuildingActor();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "PlanForge") TObjectPtr<USceneComponent> Root;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Building") TObjectPtr<UPlanForgeFloorPlan> FloorPlan;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Building") TObjectPtr<UPlanForgeBuildingModule> ModuleAsset;

    /** 覆盖平面图高度；<=0 时使用 FloorPlan->Height。 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Building", meta = (ClampMin = "0.0")) double HeightOverride = 0;

    UFUNCTION(BlueprintCallable, Category = "PlanForge") void RebuildBuilding();

    virtual void OnConstruction(const FTransform& Transform) override;
#if WITH_EDITOR
    virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

private:
    UPROPERTY() TArray<TObjectPtr<UInstancedStaticMeshComponent>> GeneratedComponents;
    UPROPERTY() TArray<TObjectPtr<UChildActorComponent>> GeneratedBlueprints;

    /** 单调递增，保证每次重建的组件名唯一，避免与已销毁对象重名。 */
    int32 BuildSerial = 0;

    double GetLayerZOffset(const FString& LayerKey) const;
    FVector2D GetLayerAnchor(const FString& LayerKey) const;
    FName GetObjectKey(EPlanForgeObjectType Type) const;
};
