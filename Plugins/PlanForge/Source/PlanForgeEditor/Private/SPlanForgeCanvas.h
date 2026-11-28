#pragma once

#include "CoreMinimal.h"
#include "Widgets/SCompoundWidget.h"

class UPlanForgeFloorPlan;

enum class EPlanForgeTool : uint8
{
    Select, Wall, Room, Door, Window, Column, Sofa, Bed, Table, Dimension, Text, Measure
};

/** 平面图绘制画布：与 HTML 版编辑器类似的网格、图元绘制与鼠标交互。 */
class SPlanForgeCanvas : public SCompoundWidget
{
public:
    SLATE_BEGIN_ARGS(SPlanForgeCanvas) {}
        SLATE_ARGUMENT(UPlanForgeFloorPlan*, Asset)
    SLATE_END_ARGS()

    void Construct(const FArguments& InArgs);

    void SetTool(EPlanForgeTool InTool) { Tool = InTool; }
    void SetAsset(UPlanForgeFloorPlan* InAsset) { Asset = InAsset; }
    void FitView();
    void Refresh() { Invalidate(EInvalidateWidgetReason::Paint); }

    virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry,
        const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements,
        int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;

    virtual FReply OnMouseButtonDown(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
    virtual FReply OnMouseButtonUp(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
    virtual FReply OnMouseMove(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
    virtual FReply OnMouseWheel(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;

private:
    FVector2D ScreenToWorld(const FGeometry& G, const FVector2D& Screen) const;
    FVector2D WorldToScreen(const FGeometry& G, const FVector2D& World) const;
    FVector2D Snap(const FVector2D& World) const;
    int32 FindHitObject(const FVector2D& World) const;
    void DrawGrid(const FGeometry& G, FSlateWindowElementList& Out, int32 Layer) const;
    void DrawObject(const FGeometry& G, FSlateWindowElementList& Out, int32 Layer, const struct FPlanForgeObject& Obj) const;

    mutable FVector2D GCachedSize = FVector2D(800, 600);
    UPlanForgeFloorPlan* Asset = nullptr;
    EPlanForgeTool Tool = EPlanForgeTool::Select;
    double Scale = 60.0;      // 像素/米
    FVector2D Origin = FVector2D(80, 80);
    bool bDragging = false;
    bool bPanning = false;
    bool bHasDraft = false;
    FVector2D DragStartWorld, DragCurrentWorld, PanStartScreen, PanStartOrigin;
    TArray<int32> SelectedIndices;
};
