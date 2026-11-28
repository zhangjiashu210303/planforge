#pragma once

#include "CoreMinimal.h"
#include "Engine/StaticMesh.h"
#include "PlanForgeTypes.generated.h"

class AActor;
class UMaterialInterface;

UENUM(BlueprintType)
enum class EPlanForgeObjectType : uint8
{
    Wall,
    Room,
    Door,
    Window,
    Column,
    Sofa,
    Bed,
    Table,
    Dimension,
    Text
};

/** 与 HTML 版编辑器一一对应的图元。长度单位：米（UE 中缩放为厘米）。 */
USTRUCT(BlueprintType)
struct PLANFORGE_API FPlanForgeObject
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge")
    FGuid Id;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge")
    EPlanForgeObjectType Type = EPlanForgeObjectType::Wall;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge")
    FString Layer = TEXT("walls");

    /** 矩形图元（Room/Column/Sofa/Bed/Table/Door/Window/Text）的左上角坐标，单位米。 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") double X = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") double Y = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") double X1 = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") double Y1 = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") double X2 = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") double Y2 = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") double W = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") double H = 1;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") double Angle = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") double Thickness = 0.24;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") double Width = 0.9;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") double Offset = 0.5;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") double Size = 0.32;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") FString Name;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") FString Text;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") bool bLocked = false;

    /**
     * 对象级材质覆盖：拼搭建筑时优先于模块条目里的默认材质。
     * 留空则回退到 FPlanForgeModuleEntry::Material，再留空则用网格自身材质。
     * 与 HTML 版「每个图元单独配色/材质」一一对应。
     */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Material")
    TSoftObjectPtr<UMaterialInterface> Material;
};

/**
 * 图层。Anchor 是该层的平面锚点（米），多层建筑的所有层使用同一个 XY 锚点上下对齐；
 * ZOffset 是该层相对地面的高度（米）。
 */
USTRUCT(BlueprintType)
struct PLANFORGE_API FPlanForgeLayer
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") FGuid Id;
    /** 与图元 Layer 字段对应的稳定键：walls/openings/furniture/annotations/other */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") FString Key = TEXT("walls");
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") FString Name = TEXT("图层");
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") FLinearColor Color = FLinearColor::White;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") bool bVisible = true;

    /** 上下对齐锚点：所有层保持相同 XY 即可垂直对齐。 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|MultiLayer") FVector2D Anchor = FVector2D::ZeroVector;

    /** 本层高度偏移（米），多层模式下由该值决定楼层。 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|MultiLayer") double ZOffset = 0;
};

/** 建筑模块条目：静态网格体或蓝图二选一。 */
USTRUCT(BlueprintType)
struct PLANFORGE_API FPlanForgeModuleEntry
{
    GENERATED_BODY()

    /** 对应图元类型键：Wall/Door/Window/Column/Sofa/Bed/Table */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") FName Key = TEXT("Wall");
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") FString DisplayName;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") TSoftObjectPtr<UStaticMesh> StaticMesh;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") TSoftClassPtr<AActor> BlueprintClass;

    /**
     * 该模块使用的材质：拼搭建筑时覆盖到生成的静态网格 / 蓝图子 Actor 的网格组件上。
     * 留空则使用网格自身材质（静态网格）或蓝图默认材质。
     */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Material")
    TSoftObjectPtr<UMaterialInterface> Material;

    /** 模块基准长度（米），用于把墙段长度换算为实例缩放。 */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge") double BaseLength = 1.0;

    /**
     * 该网格在 100% 缩放时的实际尺寸（厘米）。拼搭时 目标尺寸/BaseSize 得到实例缩放，
     * 使引擎 Cube(100cm) 与自定义 OBJ(如墙 100x24x300cm) 都能正确缩放。
     * 默认 100cm 立方体；导入脚本会按网格包围盒自动写入。
     */
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PlanForge|Mesh")
    FVector BaseSize = FVector(100, 100, 100);
};
