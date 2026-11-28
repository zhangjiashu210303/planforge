#include "PlanForgeStyle.h"
#include "Styling/SlateStyle.h"
#include "Styling/SlateStyleRegistry.h"
#include "Styling/SlateBrush.h"
#include "Interfaces/IPluginManager.h"
#include "Misc/Paths.h"

TSharedPtr<FSlateStyleSet> FPlanForgeStyle::StyleSet = nullptr;

namespace
{
    FString PlanForgeResourceDir()
    {
        // 优先用插件管理器定位 Resources 目录（插件无论放在项目或引擎目录都能找到）
        if (TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(TEXT("PlanForge")))
        {
            return Plugin->GetBaseDir() / TEXT("Resources");
        }
        return FPaths::Combine(FPaths::ProjectPluginsDir(), TEXT("PlanForge"), TEXT("Resources"));
    }
}

void FPlanForgeStyle::Initialize()
{
    if (StyleSet.IsValid())
    {
        return;
    }

    StyleSet = MakeShared<FSlateStyleSet>(GetStyleSetName());
    const FString ResourceDir = PlanForgeResourceDir();
    StyleSet->SetContentRoot(ResourceDir);

    // 把 Resources 下的图标注册为 brush。
    // FSlateBrush 的完整构造：ResourceName 用文件名，Slate 会在 ContentRoot 下查找对应文件。
    auto RegIcon = [this](const TCHAR* Name, const TCHAR* File, float Size)
    {
        StyleSet->Set(FName(Name), new FSlateBrush(
            ESlateBrushDrawType::Image,
            FName(File),
            FMargin(0.0f),
            ESlateBrushTileType::NoTile,
            ESlateBrushImageType::FullColor,
            FVector2D(Size, Size)));
    };

    RegIcon(TEXT("PlanForge.SelectTool"), TEXT("SelectTool.svg"), 20.0f);
    RegIcon(TEXT("PlanForge.WallTool"), TEXT("WallTool.svg"), 20.0f);
    RegIcon(TEXT("PlanForge.FloorTool"), TEXT("FloorTool.svg"), 20.0f);
    RegIcon(TEXT("PlanForge.StairTool"), TEXT("StairTool.svg"), 20.0f);
    RegIcon(TEXT("PlanForge.RampTool"), TEXT("RampTool.svg"), 20.0f);
    RegIcon(TEXT("PlanForge.ReferenceTool"), TEXT("ReferenceTool.svg"), 20.0f);
    RegIcon(TEXT("PlanForge.Icon128"), TEXT("Icon128.png"), 32.0f);

    FSlateStyleRegistry::RegisterSlateStyle(*StyleSet);
}

void FPlanForgeStyle::Shutdown()
{
    if (StyleSet.IsValid())
    {
        FSlateStyleRegistry::UnRegisterSlateStyle(*StyleSet);
        StyleSet.Reset();
    }
}

const ISlateStyle& FPlanForgeStyle::Get()
{
    return *StyleSet;
}

FName FPlanForgeStyle::GetStyleSetName()
{
    static FName StyleName(TEXT("PlanForgeStyle"));
    return StyleName;
}

const FSlateBrush* FPlanForgeStyle::GetBrush(const FName& PropertyName)
{
    if (StyleSet.IsValid())
    {
        return StyleSet->GetBrush(PropertyName);
    }
    // 样式集未初始化时返回一个静态空 brush，避免空指针。
    static FSlateBrush EmptyBrush;
    return &EmptyBrush;
}
