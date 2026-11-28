#include "PlanForgeBuildingActor.h"
#include "PlanForgeFloorPlan.h"
#include "PlanForgeBuildingModule.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"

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

    TMap<FName, UInstancedStaticMeshComponent*> MeshComponents;

    auto GetComponentForMesh = [&](UStaticMesh* Mesh) -> UInstancedStaticMeshComponent*
    {
        if (!Mesh)
        {
            return nullptr;
        }
        if (UInstancedStaticMeshComponent** Found = MeshComponents.Find(Mesh->GetFName()))
        {
            return *Found;
        }
        const FName CompName = FName(*FString::Printf(TEXT("PF_%s_%d"), *Mesh->GetName(), GeneratedComponents.Num()));
        UInstancedStaticMeshComponent* Comp = NewObject<UInstancedStaticMeshComponent>(this, CompName);
        Comp->SetStaticMesh(Mesh);
        Comp->SetMobility(EComponentMobility::Static);
        Comp->SetupAttachment(Root);
        Comp->RegisterComponent();
        AddInstanceComponent(Comp);
        GeneratedComponents.Add(Comp);
        MeshComponents.Add(Mesh->GetFName(), Comp);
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
            Location = FVector((float)Obj.X * MetersToCm, (float)Obj.Y * MetersToCm, 0) + PlanAnchor + FVector(0, 0, Z);
            Rotation = FRotator(0, FMath::RadiansToDegrees(Rad), 0);
            const double OpenHeight = Obj.Type == EPlanForgeObjectType::Door ? BuildingHeight * 0.85 : BuildingHeight * 0.5;
            Scale = FVector(W / 100.0f, 0.2f, OpenHeight / 100.0f);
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

        if (UStaticMesh* Mesh = Entry->StaticMesh.LoadSynchronous())
        {
            if (UInstancedStaticMeshComponent* Comp = GetComponentForMesh(Mesh))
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
        }
    }
}
