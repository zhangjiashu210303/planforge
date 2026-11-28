#pragma once

#include "CoreMinimal.h"
#include "AssetTypeActions_Base.h"

class FPlanForgeFloorPlanActions : public FAssetTypeActions_Base
{
public:
    virtual FText GetName() const override { return FText::FromString(TEXT("PlanForge 平面图")); }
    virtual UClass* GetSupportedClass() const override;
    virtual FColor GetTypeColor() const override { return FColor(77, 163, 255); }
    virtual uint32 GetCategories() override;
    virtual void OpenAssetEditor(const TArray<UObject*>& InObjects, TSharedPtr<IToolkitHost> EditWithinLevelEditor) override;
};

class FPlanForgeBuildingModuleActions : public FAssetTypeActions_Base
{
public:
    virtual FText GetName() const override { return FText::FromString(TEXT("PlanForge 建筑模块")); }
    virtual UClass* GetSupportedClass() const override;
    virtual FColor GetTypeColor() const override { return FColor(167, 139, 250); }
    virtual uint32 GetCategories() override;
    virtual void OpenAssetEditor(const TArray<UObject*>& InObjects, TSharedPtr<IToolkitHost> EditWithinLevelEditor) override;
};
