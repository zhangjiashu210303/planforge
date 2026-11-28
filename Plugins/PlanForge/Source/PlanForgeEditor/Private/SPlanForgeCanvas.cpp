#include "SPlanForgeCanvas.h"
#include "PlanForgeFloorPlan.h"
#include "PlanForgeTypes.h"
#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"
#include "InputCoreTypes.h"
#include "Framework/Application/SlateApplication.h"
#include "Input/Events.h"

void SPlanForgeCanvas::Construct(const FArguments& InArgs)
{
    Asset = InArgs._Asset;
}

FVector2D SPlanForgeCanvas::ScreenToWorld(const FGeometry& G, const FVector2D& Screen) const
{
    const FVector2D Local = G.AbsoluteToLocal(Screen);
    return FVector2D((Local.X - Origin.X) / Scale, (Local.Y - Origin.Y) / Scale);
}

FVector2D SPlanForgeCanvas::WorldToScreen(const FGeometry& G, const FVector2D& World) const
{
    return FVector2D(World.X * Scale + Origin.X, World.Y * Scale + Origin.Y);
}

FVector2D SPlanForgeCanvas::Snap(const FVector2D& World) const
{
    if (!Asset || Asset->GridSize <= 0) return World;
    const double G = Asset->GridSize;
    return FVector2D(FMath::RoundToDouble(World.X / G) * G, FMath::RoundToDouble(World.Y / G) * G);
}

void SPlanForgeCanvas::FitView()
{
    if (!Asset || Asset->Objects.Num() == 0) return;
    double MinX = MAX_dbl, MinY = MAX_dbl, MaxX = -MAX_dbl, MaxY = -MAX_dbl;
    for (const FPlanForgeObject& O : Asset->Objects)
    {
        MinX = FMath::Min(MinX, FMath::Min(O.X1, O.X));
        MinY = FMath::Min(MinY, FMath::Min(O.Y1, O.Y));
        MaxX = FMath::Max(MaxX, FMath::Max(O.X2, O.X + O.W));
        MaxY = FMath::Max(MaxY, FMath::Max(O.Y2, O.Y + O.H));
    }
    const FVector2D Size = GCachedSize;
    const double W = FMath::Max(1.0, MaxX - MinX + 1.0);
    const double H = FMath::Max(1.0, MaxY - MinY + 1.0);
    Scale = FMath::Clamp(FMath::Min((Size.X - 80) / W, (Size.Y - 80) / H), 10.0, 320.0);
    Origin = FVector2D(Size.X * 0.5 - (MinX + W * 0.5) * Scale, Size.Y * 0.5 - (MinY + H * 0.5) * Scale);
    Invalidate(EInvalidateWidgetReason::Paint);
}

int32 SPlanForgeCanvas::FindHitObject(const FVector2D& World) const
{
    if (!Asset) return INDEX_NONE;
    const double Tol = 10.0 / Scale;
    for (int32 i = Asset->Objects.Num() - 1; i >= 0; --i)
    {
        const FPlanForgeObject& O = Asset->Objects[i];
        if (O.Type == EPlanForgeObjectType::Wall || O.Type == EPlanForgeObjectType::Dimension)
        {
            const FVector2D A(O.X1, O.Y1), B(O.X2, O.Y2);
            const FVector2D AB = B - A;
            const double L2 = AB.SizeSquared();
            const double T = L2 > 0 ? FMath::Clamp(FVector2D::DotProduct(World - A, AB) / L2, 0.0, 1.0) : 0;
            if (FVector2D::Distance(World, A + AB * T) < O.Thickness * 0.5 + Tol) return i;
        }
        else if (O.Type == EPlanForgeObjectType::Door || O.Type == EPlanForgeObjectType::Window)
        {
            if (FVector2D::Distance(World, FVector2D(O.X, O.Y)) < O.Width * 0.5 + Tol) return i;
        }
        else
        {
            const FVector2D P(O.X, O.Y);
            if (World.X >= P.X - Tol && World.X <= P.X + O.W + Tol &&
                World.Y >= P.Y - Tol && World.Y <= P.Y + O.H + Tol) return i;
        }
    }
    return INDEX_NONE;
}

void SPlanForgeCanvas::DrawGrid(const FGeometry& G, FSlateWindowElementList& Out, int32 Layer) const
{
    if (!Asset) return;
    double Step = FMath::Max(0.25, Asset->GridSize);
    while (Step * Scale < 14) Step *= 2;
    while (Step * Scale > 90) Step *= 0.5;

    const FVector2D LocalSize = G.GetLocalSize();
    const FVector2D Min = ScreenToWorld(G, G.LocalToAbsolute(FVector2D::ZeroVector));
    const FVector2D Max = ScreenToWorld(G, G.LocalToAbsolute(LocalSize));

    const FLinearColor Minor(0.13f, 0.18f, 0.23f, 1);
    const FLinearColor Major(0.18f, 0.25f, 0.32f, 1);
    TArray<FVector2f> MinorLines, MajorLines;
    auto ToFloat = [](const FVector2D& P) { return FVector2f((float)P.X, (float)P.Y); };
    for (double X = FMath::Floor(Min.X / Step) * Step; X <= Max.X; X += Step)
    {
        const FVector2D A = WorldToScreen(G, FVector2D(X, Min.Y));
        const FVector2D B = WorldToScreen(G, FVector2D(X, Max.Y));
        (FMath::Abs(FMath::Fmod(X / Step, 5.0)) < 0.01 ? MajorLines : MinorLines).Add(ToFloat(A));
        (FMath::Abs(FMath::Fmod(X / Step, 5.0)) < 0.01 ? MajorLines : MinorLines).Add(ToFloat(B));
    }
    for (double Y = FMath::Floor(Min.Y / Step) * Step; Y <= Max.Y; Y += Step)
    {
        const FVector2D A = WorldToScreen(G, FVector2D(Min.X, Y));
        const FVector2D B = WorldToScreen(G, FVector2D(Max.X, Y));
        (FMath::Abs(FMath::Fmod(Y / Step, 5.0)) < 0.01 ? MajorLines : MinorLines).Add(ToFloat(A));
        (FMath::Abs(FMath::Fmod(Y / Step, 5.0)) < 0.01 ? MajorLines : MinorLines).Add(ToFloat(B));
    }
    if (MinorLines.Num() > 1) FSlateDrawElement::MakeLines(Out, Layer, G.ToPaintGeometry(), MinorLines, ESlateDrawEffect::None, Minor, false, 1.0f);
    if (MajorLines.Num() > 1) FSlateDrawElement::MakeLines(Out, Layer, G.ToPaintGeometry(), MajorLines, ESlateDrawEffect::None, Major, false, 1.0f);
}

void SPlanForgeCanvas::DrawObject(const FGeometry& G, FSlateWindowElementList& Out, int32 Layer, const FPlanForgeObject& O) const
{
    const FLinearColor WallFill(0.78f, 0.84f, 0.90f, 1);
    const FLinearColor WallEdge(0.52f, 0.58f, 0.65f, 1);
    const FLinearColor Blue(0.30f, 0.64f, 1.0f, 1);
    const FLinearColor Purple(0.65f, 0.55f, 0.98f, 1);
    const FLinearColor Yellow(1.0f, 0.78f, 0.34f, 1);

    auto Polyline = [&](const TArray<FVector2D>& Points, const FLinearColor& Color, float Thickness)
    {
        TArray<FVector2f> Abs;
        for (const FVector2D& P : Points)
        {
            const FVector2D S = WorldToScreen(G, P);
            Abs.Add(FVector2f((float)S.X, (float)S.Y));
        }
        FSlateDrawElement::MakeLines(Out, Layer, G.ToPaintGeometry(), Abs, ESlateDrawEffect::None, Color, false, Thickness);
    };

    if (O.Type == EPlanForgeObjectType::Wall)
    {
        const FVector2D A(O.X1, O.Y1), B(O.X2, O.Y2);
        const FVector2D Dir = (B - A).GetSafeNormal();
        const FVector2D N(-Dir.Y, Dir.X) * O.Thickness * 0.5;
        Polyline({ A + N, B + N, B - N, A - N, A + N }, WallFill, 2.0f);
        Polyline({ A + N, B + N, B - N, A - N, A + N }, WallEdge, 1.0f);
    }
    else if (O.Type == EPlanForgeObjectType::Room)
    {
        const FVector2D A(O.X, O.Y), B(O.X + O.W, O.Y), C(O.X + O.W, O.Y + O.H), D(O.X, O.Y + O.H);
        Polyline({ A, B, C, D, A }, Blue, 1.0f);
        const FVector2D Center = WorldToScreen(G, FVector2D(O.X + O.W * 0.5, O.Y + O.H * 0.25));
        FSlateDrawElement::MakeText(Out, Layer + 1, G.ToPaintGeometry(FVector2D(240, 20), FSlateLayoutTransform(Center - FVector2D(120, 0))),
            FText::FromString(FString::Printf(TEXT("%s  %.2f m²"), *O.Name, O.W * O.H)),
            FCoreStyle::GetDefaultFontStyle(TEXT("Bold"), 11), ESlateDrawEffect::None, Blue);
    }
    else if (O.Type == EPlanForgeObjectType::Column || O.Type == EPlanForgeObjectType::Sofa ||
             O.Type == EPlanForgeObjectType::Bed || O.Type == EPlanForgeObjectType::Table)
    {
        const FVector2D A(O.X, O.Y), B(O.X + O.W, O.Y), C(O.X + O.W, O.Y + O.H), D(O.X, O.Y + O.H);
        Polyline({ A, B, C, D, A }, Purple, 1.5f);
    }
    else if (O.Type == EPlanForgeObjectType::Door || O.Type == EPlanForgeObjectType::Window)
    {
        const double Rad = FMath::DegreesToRadians(O.Angle);
        const FVector2D Dir(FMath::Cos(Rad), FMath::Sin(Rad));
        const FVector2D A = FVector2D(O.X, O.Y) - Dir * O.Width * 0.5;
        const FVector2D B = FVector2D(O.X, O.Y) + Dir * O.Width * 0.5;
        Polyline({ A, B }, Blue, 2.0f);
        if (O.Type == EPlanForgeObjectType::Door)
        {
            const FVector2D Leaf(-Dir.Y, Dir.X) * O.Width + A;
            Polyline({ A, Leaf }, Blue, 1.5f);
        }
    }
    else if (O.Type == EPlanForgeObjectType::Dimension)
    {
        Polyline({ FVector2D(O.X1, O.Y1), FVector2D(O.X2, O.Y2) }, Yellow, 1.0f);
    }
    else if (O.Type == EPlanForgeObjectType::Text)
    {
        const FVector2D P = WorldToScreen(G, FVector2D(O.X, O.Y));
        FSlateDrawElement::MakeText(Out, Layer + 1, G.ToPaintGeometry(FVector2D(400, 24), FSlateLayoutTransform(P)),
            FText::FromString(O.Text), FCoreStyle::GetDefaultFontStyle(TEXT("Bold"), 14), ESlateDrawEffect::None, FLinearColor::White);
    }
}

void SPlanForgeCanvas::PushUndo()
{
    if (!Asset) return;
    UndoStack.Add(Asset->Objects);
    if (UndoStack.Num() > MaxUndoSteps)
    {
        UndoStack.RemoveAt(0, UndoStack.Num() - MaxUndoSteps);
    }
    RedoStack.Reset();
}

void SPlanForgeCanvas::Undo()
{
    if (!Asset || UndoStack.Num() == 0) return;
    RedoStack.Add(Asset->Objects);
    Asset->Objects = UndoStack.Pop(EAllowShrinking::No);
    SelectedIndices.Reset();
    Asset->MarkPackageDirty();
    Invalidate(EInvalidateWidgetReason::Paint);
}

void SPlanForgeCanvas::Redo()
{
    if (!Asset || RedoStack.Num() == 0) return;
    UndoStack.Add(Asset->Objects);
    Asset->Objects = RedoStack.Pop(EAllowShrinking::No);
    SelectedIndices.Reset();
    Asset->MarkPackageDirty();
    Invalidate(EInvalidateWidgetReason::Paint);
}

void SPlanForgeCanvas::DeleteSelection()
{
    if (!Asset || SelectedIndices.Num() == 0) return;
    PushUndo();
    // 从后往前删，避免索引失效
    SelectedIndices.Sort();
    for (int32 i = SelectedIndices.Num() - 1; i >= 0; --i)
    {
        const int32 Idx = SelectedIndices[i];
        if (Asset->Objects.IsValidIndex(Idx))
        {
            Asset->Objects.RemoveAt(Idx);
        }
    }
    SelectedIndices.Reset();
    Asset->MarkPackageDirty();
    Invalidate(EInvalidateWidgetReason::Paint);
}

void SPlanForgeCanvas::DuplicateSelection()
{
    if (!Asset || SelectedIndices.Num() == 0) return;
    PushUndo();
    const FVector2D Offset(Asset->GridSize, Asset->GridSize);
    TArray<int32> NewSelection;
    SelectedIndices.Sort();
    for (int32 Idx : SelectedIndices)
    {
        if (!Asset->Objects.IsValidIndex(Idx)) continue;
        FPlanForgeObject Copy = Asset->Objects[Idx];
        Copy.Id = FGuid::NewGuid();
        TranslateObject(Copy, Offset);
        NewSelection.Add(Asset->Objects.Add(Copy));
    }
    SelectedIndices = NewSelection;
    Asset->MarkPackageDirty();
    Invalidate(EInvalidateWidgetReason::Paint);
}

void SPlanForgeCanvas::TranslateObject(FPlanForgeObject& Obj, const FVector2D& Delta)
{
    if (Obj.Type == EPlanForgeObjectType::Wall || Obj.Type == EPlanForgeObjectType::Dimension)
    {
        Obj.X1 += Delta.X; Obj.Y1 += Delta.Y;
        Obj.X2 += Delta.X; Obj.Y2 += Delta.Y;
    }
    else
    {
        Obj.X += Delta.X; Obj.Y += Delta.Y;
    }
}

bool SPlanForgeCanvas::HandleShortcut(const FKey& Key, bool bCtrl, bool bShift)
{
    const FString K = Key.ToString().ToLower();

    if (bCtrl)
    {
        if (K == TEXT("z")) { if (bShift) Redo(); else Undo(); return true; }
        if (K == TEXT("y")) { Redo(); return true; }
        if (K == TEXT("d")) { DuplicateSelection(); return true; }
        if (K == TEXT("a")) // 全选
        {
            SelectedIndices.Reset();
            for (int32 i = 0; i < Asset->Objects.Num(); ++i) SelectedIndices.Add(i);
            Invalidate(EInvalidateWidgetReason::Paint);
            return true;
        }
        return false;
    }
    if (K == TEXT("delete") || K == TEXT("backspace")) { DeleteSelection(); return true; }
    if (K == TEXT("escape")) { bHasDraft = false; SelectedIndices.Reset(); Invalidate(EInvalidateWidgetReason::Paint); return true; }

    if (K == TEXT("v")) SetTool(EPlanForgeTool::Select);
    else if (K == TEXT("w")) SetTool(EPlanForgeTool::Wall);
    else if (K == TEXT("r")) SetTool(EPlanForgeTool::Room);
    else if (K == TEXT("d")) SetTool(EPlanForgeTool::Door);
    else if (K == TEXT("n")) SetTool(EPlanForgeTool::Window);
    else if (K == TEXT("c")) SetTool(EPlanForgeTool::Column);
    else if (K == TEXT("f")) SetTool(EPlanForgeTool::Sofa);
    else if (K == TEXT("b")) SetTool(EPlanForgeTool::Bed);
    else if (K == TEXT("u")) SetTool(EPlanForgeTool::Table);
    else if (K == TEXT("m")) SetTool(EPlanForgeTool::Dimension);
    else if (K == TEXT("t")) SetTool(EPlanForgeTool::Text);
    else if (K == TEXT("l")) SetTool(EPlanForgeTool::Measure);
    else if (K == TEXT("0")) { FitView(); return true; }
    else return false;
    Invalidate(EInvalidateWidgetReason::Paint);
    return true;
}

FReply SPlanForgeCanvas::OnKeyDown(const FGeometry& MyGeometry, const FKeyEvent& InKeyEvent)
{
    const bool bCtrl = InKeyEvent.IsControlDown() || InKeyEvent.IsCommandDown();
    const bool bShift = InKeyEvent.IsShiftDown();
    return HandleShortcut(InKeyEvent.GetKey(), bCtrl, bShift) ? FReply::Handled() : FReply::Unhandled();
}

int32 SPlanForgeCanvas::OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry,
    const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements,
    int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
    GCachedSize = AllottedGeometry.GetLocalSize();
    FSlateDrawElement::MakeBox(OutDrawElements, LayerId, AllottedGeometry.ToPaintGeometry(),
        FCoreStyle::Get().GetBrush(TEXT("WhiteBrush")), ESlateDrawEffect::None,
        FLinearColor(0.07f, 0.10f, 0.13f, 1));
    DrawGrid(AllottedGeometry, OutDrawElements, LayerId + 1);

    if (Asset)
    {
        for (const FPlanForgeObject& O : Asset->Objects)
        {
            DrawObject(AllottedGeometry, OutDrawElements, LayerId + 2, O);
        }
        for (int32 Index : SelectedIndices)
        {
            if (!Asset->Objects.IsValidIndex(Index)) continue;
            const FPlanForgeObject& O = Asset->Objects[Index];
            TArray<FVector2D> Box;
            if (O.Type == EPlanForgeObjectType::Wall)
            {
                Box = { FVector2D(O.X1, O.Y1), FVector2D(O.X2, O.Y1), FVector2D(O.X2, O.Y2), FVector2D(O.X1, O.Y2), FVector2D(O.X1, O.Y1) };
            }
            else
            {
                Box = { FVector2D(O.X, O.Y), FVector2D(O.X + O.W, O.Y), FVector2D(O.X + O.W, O.Y + O.H), FVector2D(O.X, O.Y + O.H), FVector2D(O.X, O.Y) };
            }
            TArray<FVector2f> Abs;
            for (const FVector2D& P : Box)
            {
                const FVector2D S = WorldToScreen(AllottedGeometry, P);
                Abs.Add(FVector2f((float)S.X, (float)S.Y));
            }
            FSlateDrawElement::MakeLines(OutDrawElements, LayerId + 4, AllottedGeometry.ToPaintGeometry(), Abs,
                ESlateDrawEffect::None, FLinearColor(0.30f, 0.64f, 1.0f, 1), true, 2.0f);
        }
    }

    if (bHasDraft)
    {
        TArray<FVector2D> Draft = { DragStartWorld, DragCurrentWorld };
        TArray<FVector2f> Abs;
        for (const FVector2D& P : Draft)
        {
            const FVector2D S = WorldToScreen(AllottedGeometry, P);
            Abs.Add(FVector2f((float)S.X, (float)S.Y));
        }
        FSlateDrawElement::MakeLines(OutDrawElements, LayerId + 5, AllottedGeometry.ToPaintGeometry(), Abs,
            ESlateDrawEffect::None, FLinearColor(0.30f, 0.64f, 1.0f, 1), true, 2.0f);
    }
    return LayerId + 6;
}

FReply SPlanForgeCanvas::OnMouseButtonDown(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
    if (MouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
    {
        bHasDraft = false;
        Invalidate(EInvalidateWidgetReason::Paint);
        return FReply::Handled();
    }
    if (MouseEvent.GetEffectingButton() == EKeys::MiddleMouseButton)
    {
        bPanning = true;
        PanStartScreen = MouseEvent.GetScreenSpacePosition();
        PanStartOrigin = Origin;
        return FReply::Handled().CaptureMouse(SharedThis(this));
    }
    if (MouseEvent.GetEffectingButton() != EKeys::LeftMouseButton) return FReply::Unhandled();

    // 让画布获得键盘焦点，快捷键才能生效
    FSlateApplication::Get().SetKeyboardFocus(SharedThis(this), EFocusCause::Mouse);

    const FVector2D W = Snap(ScreenToWorld(MyGeometry, MouseEvent.GetScreenSpacePosition()));
    if (Tool == EPlanForgeTool::Select)
    {
        const int32 Hit = FindHitObject(W);
        if (Hit != INDEX_NONE)
        {
            if (!MouseEvent.IsShiftDown())
            {
                SelectedIndices.Reset();
            }
            SelectedIndices.AddUnique(Hit);
            // 记录拖动快照：仅当真正发生位移时才在 OnMouseMove 里压入撤销栈
            if (Asset)
            {
                MoveSnapshot = Asset->Objects;
                MoveIndices = SelectedIndices;
                MoveStartWorld = W;
                bMovingSelection = true;
                bMoveUndoPushed = false;
            }
        }
        else
        {
            SelectedIndices.Reset();
        }
    }
    else
    {
        bHasDraft = true;
        DragStartWorld = W;
        DragCurrentWorld = W;
    }
    bDragging = true;
    Invalidate(EInvalidateWidgetReason::Paint);
    return FReply::Handled().CaptureMouse(SharedThis(this));
}

FReply SPlanForgeCanvas::OnMouseMove(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
    if (bPanning)
    {
        Origin = PanStartOrigin + (MouseEvent.GetScreenSpacePosition() - PanStartScreen);
        Invalidate(EInvalidateWidgetReason::Paint);
        return FReply::Handled();
    }
    if (bDragging && bMovingSelection && Asset)
    {
        const FVector2D W = Snap(ScreenToWorld(MyGeometry, MouseEvent.GetScreenSpacePosition()));
        const FVector2D Delta = W - MoveStartWorld;
        if (!Delta.IsNearlyZero() && !bMoveUndoPushed)
        {
            PushUndo();
            bMoveUndoPushed = true;
        }
        // 每次都基于快照重建，避免相对位移累计误差
        for (int32 Idx : MoveIndices)
        {
            if (Asset->Objects.IsValidIndex(Idx) && MoveSnapshot.IsValidIndex(Idx))
            {
                Asset->Objects[Idx] = MoveSnapshot[Idx];
                TranslateObject(Asset->Objects[Idx], Delta);
            }
        }
        Invalidate(EInvalidateWidgetReason::Paint);
        return FReply::Handled();
    }
    if (bDragging && bHasDraft)
    {
        DragCurrentWorld = Snap(ScreenToWorld(MyGeometry, MouseEvent.GetScreenSpacePosition()));
        Invalidate(EInvalidateWidgetReason::Paint);
    }
    return FReply::Unhandled();
}

FReply SPlanForgeCanvas::OnMouseButtonUp(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
    if (bPanning)
    {
        bPanning = false;
        return FReply::Handled().ReleaseMouseCapture();
    }
    if (!bDragging) return FReply::Unhandled();
    bDragging = false;
    bMovingSelection = false;
    bMoveUndoPushed = false;

    if (bHasDraft && Asset)
    {
        const FVector2D End = Snap(ScreenToWorld(MyGeometry, MouseEvent.GetScreenSpacePosition()));
        FPlanForgeObject Obj;
        Obj.Id = FGuid::NewGuid();
        Obj.Layer = TEXT("walls");

        switch (Tool)
        {
        case EPlanForgeTool::Wall:
            Obj.Type = EPlanForgeObjectType::Wall;
            Obj.X1 = DragStartWorld.X; Obj.Y1 = DragStartWorld.Y;
            Obj.X2 = End.X; Obj.Y2 = End.Y;
            break;
        case EPlanForgeTool::Room:
            Obj.Type = EPlanForgeObjectType::Room;
            Obj.X = FMath::Min(DragStartWorld.X, End.X); Obj.Y = FMath::Min(DragStartWorld.Y, End.Y);
            Obj.W = FMath::Abs(End.X - DragStartWorld.X); Obj.H = FMath::Abs(End.Y - DragStartWorld.Y);
            Obj.Layer = TEXT("other"); Obj.Name = TEXT("房间");
            break;
        case EPlanForgeTool::Door:
        case EPlanForgeTool::Window:
            Obj.Type = Tool == EPlanForgeTool::Door ? EPlanForgeObjectType::Door : EPlanForgeObjectType::Window;
            Obj.X = End.X; Obj.Y = End.Y;
            Obj.Width = Tool == EPlanForgeTool::Door ? 0.9 : 1.5;
            Obj.Layer = TEXT("openings");
            break;
        case EPlanForgeTool::Column:
        case EPlanForgeTool::Sofa:
        case EPlanForgeTool::Bed:
        case EPlanForgeTool::Table:
            Obj.Type = Tool == EPlanForgeTool::Column ? EPlanForgeObjectType::Column :
                       Tool == EPlanForgeTool::Sofa ? EPlanForgeObjectType::Sofa :
                       Tool == EPlanForgeTool::Bed ? EPlanForgeObjectType::Bed : EPlanForgeObjectType::Table;
            Obj.X = End.X - 0.5; Obj.Y = End.Y - 0.4; Obj.W = 1.0; Obj.H = 0.8;
            Obj.Layer = Tool == EPlanForgeTool::Column ? TEXT("walls") : TEXT("furniture");
            break;
        case EPlanForgeTool::Dimension:
            Obj.Type = EPlanForgeObjectType::Dimension;
            Obj.X1 = DragStartWorld.X; Obj.Y1 = DragStartWorld.Y;
            Obj.X2 = End.X; Obj.Y2 = End.Y;
            Obj.Layer = TEXT("annotations");
            break;
        case EPlanForgeTool::Text:
            Obj.Type = EPlanForgeObjectType::Text;
            Obj.X = End.X; Obj.Y = End.Y; Obj.Text = TEXT("文字"); Obj.Size = 0.32;
            Obj.Layer = TEXT("annotations");
            break;
        default:
            break;
        }
        if (Tool != EPlanForgeTool::Measure && (Obj.X2 != Obj.X1 || Obj.Y2 != Obj.Y1 || Obj.W > 0.1))
        {
            PushUndo();
            Asset->Objects.Add(Obj);
            Asset->MarkPackageDirty();
        }
    }
    bHasDraft = false;
    Invalidate(EInvalidateWidgetReason::Paint);
    return FReply::Handled().ReleaseMouseCapture();
}

FReply SPlanForgeCanvas::OnMouseWheel(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
    const FVector2D Local = MyGeometry.AbsoluteToLocal(MouseEvent.GetScreenSpacePosition());
    const FVector2D World = FVector2D((Local.X - Origin.X) / Scale, (Local.Y - Origin.Y) / Scale);
    Scale = FMath::Clamp(Scale * (MouseEvent.GetWheelDelta() > 0 ? 1.15 : 1.0 / 1.15), 10.0, 320.0);
    Origin = FVector2D(Local.X - World.X * Scale, Local.Y - World.Y * Scale);
    Invalidate(EInvalidateWidgetReason::Paint);
    return FReply::Handled();
}
