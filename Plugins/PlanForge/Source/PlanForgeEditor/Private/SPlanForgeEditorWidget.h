#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class UPlanForgeFloorPlan;
class SPlanForgeCanvas;
class IDetailsView;

/** 双击平面图资产打开的独立编辑器：工具栏 + 画布 + 属性面板。 */
class SPlanForgeEditorWidget : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SPlanForgeEditorWidget) {}
        SLATE_ARGUMENT(UPlanForgeFloorPlan*, Asset)
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs);

private:
    TSharedRef<SWidget> BuildTopBar();
    TSharedRef<SWidget> BuildToolPalette();
    void SetTool(EPlanForgeTool Tool);
    void SaveAsset();
    void SyncGitHub();
    void ImportJson();

    UPlanForgeFloorPlan* Asset = nullptr;
    TSharedPtr<SPlanForgeCanvas> Canvas;
    TSharedPtr<IDetailsView> DetailsView;
    EPlanForgeTool ActiveTool = EPlanForgeTool::Select;
};
