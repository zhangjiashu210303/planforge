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
    virtual FReply OnKeyDown(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent) override;

    /** 撤销/重做/删除：供编辑器工具栏按钮调用。 */
    void Undo();
    void Redo();
    void DeleteSelection();
    /** 复制选中图元并整体偏移（Ctrl+D）。 */
    void DuplicateSelection();
    bool CanUndo() const { return UndoStack.Num() > 0; }
    bool CanRedo() const { return RedoStack.Num() > 0; }

private:
    /** 把当前图元快照压入撤销栈，并清空重做栈。任何修改前调用。 */
    void PushUndo();
    /** 对单个图元整体平移（墙/标注用端点，其余用左上角）。 */
    static void TranslateObject(struct FPlanForgeObject& Obj, const FVector2D& Delta);
    /** 工具快捷键：v/w/r/d/n/c/m/t 等。 */
    bool HandleShortcut(const FKey& Key, bool bCtrl, bool bShift);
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
    bool bMovingSelection = false;   // 选择工具下正在拖动选中图元
    bool bMoveUndoPushed = false;    // 本次拖动是否已压入撤销栈（仅实际位移时压入）
    FVector2D DragStartWorld, DragCurrentWorld, PanStartScreen, PanStartOrigin;
    TArray<int32> SelectedIndices;

    /** 拖动开始时的完整快照，用于实时平移选中图元。 */
    TArray<FPlanForgeObject> MoveSnapshot;
    TArray<int32> MoveIndices;
    FVector2D MoveStartWorld;

    /** 撤销/重做：整个图元数组的快照栈。 */
    TArray<TArray<FPlanForgeObject>> UndoStack;
    TArray<TArray<FPlanForgeObject>> RedoStack;
    static constexpr int32 MaxUndoSteps = 100;
};
