#pragma once

#include "CoreMinimal.h"
#include "ActorFactory.h"
#include "PlanForgeActorFactory.generated.h"

/** 把 UPlanForgeFloorPlan 拖入场景时自动生成 APlanForgeBuildingActor。 */
UCLASS()
class UPlanForgeActorFactory : public UActorFactory
{
    GENERATED_BODY()

public:
    UPlanForgeActorFactory();

    virtual bool CanCreateActorFrom(const FAssetData& AssetData, FText& OutErrorMsg) override;
    virtual AActor* GetDefaultActor(const FAssetData& AssetData) override;
    virtual UClass* GetAssetClass() const override;
    virtual bool PostSpawnActor(UObject* Asset, AActor* NewActor) override;
};
