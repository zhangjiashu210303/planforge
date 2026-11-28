#pragma once

#include "CoreMinimal.h"

class FSlateStyleSet;

/**
 * PlanForge 自定义 Slate 样式集。
 * 把插件 Resources 目录下的图标注册为 brush，供编辑器工具栏与编辑器模式使用。
 */
class PLANFORGEEDITOR_API FPlanForgeStyle
{
public:
    static void Initialize();
    static void Shutdown();
    static const ISlateStyle& Get();
    static FName GetStyleSetName();

    /** 取一个图标 brush（找不到时返回 FSlateStyleRegistry 的默认 brush）。 */
    static const FSlateBrush* GetBrush(const FName& PropertyName);

private:
    static TSharedPtr<FSlateStyleSet> StyleSet;
};
