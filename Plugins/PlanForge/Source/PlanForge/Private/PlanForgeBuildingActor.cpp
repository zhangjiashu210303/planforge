#include "PlanForgeBuildingActor.h"
#include "PlanForgeFloorPlan.h"
#include "PlanForgeBuildingModule.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"

APlanForgeBuildingActor::APlanForgeBuildingActor()
{
    PrimaryActorTick.bCanEverTick = false;
    Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
    RootComponent = Root;
}

void APlanForgeBuildingActor::OnConstruction(const FTransform& Transform)
{
    Super::OnConstruction(Transform);
    RebuildBuilding();
}

#if WITH_EDITOR
void APlanForgeBuildingActor::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
    Super::PostEditChangeProperty(PropertyChangedEvent);
    RebuildBuilding();
}
#endif

FName APlanForgeBuildingActor::GetObjectKey(EPlanForgeObjectType Type) const
{
    switch (Type)
    {
    case EPlanForgeObjectType::Wall:   return TEXT("Wall");
    case EPlanForgeObjectType::Door:   return TEXT("Door");
    case EPlanForgeObjectType::Window: return TEXT("Window");
    case EPlanForgeObjectType::Column: return TEXT("Column");
    case EPlanForgeObjectType::Sofa:   return TEXT("Sofa");
    case EPlanForgeObjectType::Bed:    return TEXT("Bed");
    case EPlanForgeObjectType::Table:  return TEXT("Table");
    default: return NAME_None;
    }
}

double APlanForgeBuildingActor::GetLayerZOffset(const FString& LayerKey) const
{
    if (!FloorPlan || !FloorPlan->bMultiLayer)
    {
        return 0;
    }
    for (const FPlanForgeLayer& L : FloorPlan->Layers)
    {
        if (L.Key == LayerKey || L.Id.ToString() == LayerKey || L.Name == LayerKey)
        {
            return L.ZOffset;
        }
    }
    return 0;
}

FVector2D APlanForgeBuildingActor::GetLayerAnchor(const FString& LayerKey) const
{
    if (!FloorPlan)
    {
        return FVector2D::ZeroVector;
    }
    for (const FPlanForgeLayer& L : FloorPlan->Layers)
    {
        if (L.Key == LayerKey || L.Id.ToString() == LayerKey || L.Name == LayerKey)
        {
            return L.Anchor;
        }
    }
    return FloorPlan->Layers.Num() > 0 ? FloorPlan->Layers[0].Anchor : FVector2D::ZeroVector;
}

void APlanForgeBuildingActor::RebuildBuilding()
{
    // 清理旧实例
    for (UInstancedStaticMeshComponent* C : GeneratedComponents)
    {
        if (C)
        {
            C->DestroyComponent();
        }
    }
    GeneratedComponents.Reset();
    for (UChildActorComponent* C : GeneratedBlueprints)
    {
        if (C)
        {
            C->DestroyComponent();
        }
    }
    GeneratedBlueprints.Reset();

    if (!FloorPlan || !ModuleAsset)
    {
        return;
    }

    // 米 -> 厘米
    constexpr double MetersToCm = 100.0;
    const double BuildingHeight = HeightOverride > 0 ? HeightOverride : FloorPlan->Height;
    const double HeightCm = FMath::Max(50.0, BuildingHeight * MetersToCm);

    // 按 (网格, 材质) 组合缓存组件：不同模块条目即便引用同一网格，只要材质不同也要分组件，
    // 因为 UInstancedStaticMeshComponent 的所有实例共用同一套材质。
    TMap<FString, UInstancedStaticMeshComponent*> MeshComponents;

    auto GetComponentForMesh = [&](UStaticMesh* Mesh, UMaterialInterface* Material) -> UInstancedStaticMeshComponent*
    {
        if (!Mesh)
        {
            return nullptr;
        }
        const FString Key = Mesh->GetPathName() + TEXT("|") + (Material ? Material->GetPathName() : TEXT(""));
        if (UInstancedStaticMeshComponent** Found = MeshComponents.Find(Key))
        {
            return *Found;
        }
        const FName CompName = FName(*FString::Printf(TEXT("PF_%s_%d"), *Mesh->GetName(), GeneratedComponents.Num()));
        UInstancedStaticMeshComponent* Comp = NewObject<UInstancedStaticMeshComponent>(this, CompName);
        Comp->SetStaticMesh(Mesh);
        if (Material)
        {
            Comp->SetMaterial(0, Material);
        }
        Comp->SetMobility(EComponentMobility::Static);
        Comp->SetupAttachment(Root);
        Comp->RegisterComponent();
        AddInstanceComponent(Comp);
        GeneratedComponents.Add(Comp);
        MeshComponents.Add(Key, Comp);
        return Comp;
    };

    for (const FPlanForgeObject& Obj : FloorPlan->Objects)
    {
        const FName Key = GetObjectKey(Obj.Type);
        if (Key == NAME_None)
        {
            continue; // 房间、标注、文字不生成实体
        }
        const FPlanForgeModuleEntry* Entry = ModuleAsset->FindEntry(Key);
        if (!Entry)
        {
            continue;
        }

        const double Z = GetLayerZOffset(Obj.Layer) * MetersToCm;
        const FVector2D Anchor2D = GetLayerAnchor(Obj.Layer);
        const FVector PlanAnchor(Anchor2D.X * MetersToCm, Anchor2D.Y * MetersToCm, 0);
        FVector Location = FVector::ZeroVector;
        FRotator Rotation = FRotator::ZeroRotator;
        FVector Scale = FVector::OneVector;

        if (Obj.Type == EPlanForgeObjectType::Wall)
        {
            const FVector A(Obj.X1 * MetersToCm, Obj.Y1 * MetersToCm, 0);
            const FVector B(Obj.X2 * MetersToCm, Obj.Y2 * MetersToCm, 0);
            const float Length = FVector::Dist(A, B);
            Location = (A + B) * 0.5f + PlanAnchor + FVector(0, 0, Z);
            Rotation = FRotator(0, FMath::RadiansToDegrees(FMath::Atan2(B.Y - A.Y, B.X - A.X)), 0);
            Scale = FVector(Length / 100.0f, FMath::Max(0.1f, (float)(Obj.Thickness)), HeightCm / 100.0f);
        }
        else if (Obj.Type == EPlanForgeObjectType::Door || Obj.Type == EPlanForgeObjectType::Window)
        {
            const float W = FMath::Max(0.2f, (float)Obj.Width) * 100.0f;
            const float Rad = FMath::DegreesToRadians((float)Obj.Angle);
            const bool bDoor = Obj.Type == EPlanForgeObjectType::Door;

            // 洞口高度：门贴近地面（0.85 层高），窗居中并留出窗台（0.5 层高，窗台 0.9m）。
            const double OpenHeightCm = (bDoor ? BuildingHeight * 0.85 : BuildingHeight * 0.5) * MetersToCm;
            const double BaseCm = bDoor ? 0.0 : FMath::Min(90.0, BuildingHeight * MetersToCm * 0.3);
            const double CenterZCm = BaseCm + OpenHeightCm * 0.5;

            Location = FVector((float)Obj.X * MetersToCm, (float)Obj.Y * MetersToCm, CenterZCm)
                + PlanAnchor + FVector(0, 0, Z);
            Rotation = FRotator(0, (float)Obj.Angle, 0);
            Scale = FVector(W / 100.0f, 0.25f, OpenHeightCm / 100.0f);
        }
        else
        {
            Location = FVector((float)(Obj.X + Obj.W * 0.5) * MetersToCm, (float)(Obj.Y + Obj.H * 0.5) * MetersToCm, 0)
                + PlanAnchor + FVector(0, 0, Z);
            Rotation = FRotator(0, (float)Obj.Angle, 0);
            const double ObjHeight = Obj.Type == EPlanForgeObjectType::Column ? BuildingHeight : BuildingHeight * 0.35;
            Scale = FVector(FMath::Max(0.1f, (float)Obj.W), FMath::Max(0.1f, (float)Obj.H), ObjHeight / 100.0f);
        }

        const FTransform Xform(Rotation, Location, Scale);

        // 材质优先级：图元对象级覆盖 > 模块条目默认 > 网格/蓝图自身材质。
        UMaterialInterface* Material = Obj.Material.LoadSynchronous();
        if (!Material)
        {
            Material = Entry->Material.LoadSynchronous();
        }

        if (UStaticMesh* Mesh = Entry->StaticMesh.LoadSynchronous())
        {
            if (UInstancedStaticMeshComponent* Comp = GetComponentForMesh(Mesh, Material))
            {
                Comp->AddInstance(Xform);
            }
        }
        else if (UClass* BPClass = Entry->BlueprintClass.LoadSynchronous())
        {
            UChildActorComponent* Child = NewObject<UChildActorComponent>(this, FName(*FString::Printf(TEXT("PFBP_%d"), GeneratedBlueprints.Num())));
            Child->SetChildActorClass(BPClass);
            Child->SetupAttachment(Root);
            Child->SetRelativeTransform(Xform);
            Child->RegisterComponent();
            AddInstanceComponent(Child);
            GeneratedBlueprints.Add(Child);

            // 蓝图模块：覆盖子 Actor 上所有静态网格组件的材质
            if (Material)
            {
                if (AActor* ChildActor = Child->GetChildActor())
                {
                    TArray<UStaticMeshComponent*> MeshComps;
                    ChildActor->GetComponents<UStaticMeshComponent>(MeshComps);
                    for (UStaticMeshComponent* SMC : MeshComps)
                    {
                        if (SMC)
                        {
                            const int32 NumSlots = SMC->GetNumMaterials();
                            for (int32 Slot = 0; Slot < NumSlots; ++Slot)
                            {
                                SMC->SetMaterial(Slot, Material);
                            }
                            if (NumSlots == 0)
                            {
                                SMC->SetMaterial(0, Material);
                            }
                        }
                    }
                }
            }
        }
    }
}
