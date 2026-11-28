#include "SPlanForgeEditorWidget.h"
#include "SPlanForgeCanvas.h"
#include "PlanForgeFloorPlan.h"
#include "PlanForgeGitHubSync.h"
#include "PlanForgeStyle.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Layout/SSpacer.h"
#include "Widgets/Text/STextBlock.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Colors/SColorBlock.h"
#include "PropertyEditorModule.h"
#include "IDetailsView.h"
#include "EditorAssetLibrary.h"
#include "Framework/Notifications/NotificationManager.h"
#include "Widgets/Notifications/SNotificationList.h"
#include "Styling/CoreStyle.h"
#include "IDesktopPlatform.h"
#include "DesktopPlatformModule.h"
#include "Framework/Application/SlateApplication.h"
#include "Misc/FileHelper.h"

#define LOCTEXT_NAMESPACE "SPlanForgeEditorWidget"

void SPlanForgeEditorWidget::Construct(const FArguments& InArgs)
{
    Asset = InArgs._Asset;

    FPropertyEditorModule& PropertyModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>(TEXT("PropertyEditor"));
    FDetailsViewArgs Args;
    Args.bAllowSearch = true;
    Args.bHideSelectionTip = true;
    Args.NameAreaSettings = FDetailsViewArgs::HideNameArea;
    DetailsView = PropertyModule.CreateDetailView(Args);
    DetailsView->SetObject(Asset);

    ChildSlot
    [
        SNew(SVerticalBox)
        + SVerticalBox::Slot().AutoHeight().Padding(6, 4)
        [
            BuildTopBar()
        ]
        + SVerticalBox::Slot().FillHeight(1.0f)
        [
            SNew(SHorizontalBox)
            + SHorizontalBox::Slot().AutoWidth()
            [
                SNew(SBox).WidthOverride(68).Padding(4)
                [
                    BuildToolPalette()
                ]
            ]
            + SHorizontalBox::Slot().FillWidth(1.0f)
            [
                SNew(SBox).Padding(4)
                [
                    SAssignNew(Canvas, SPlanForgeCanvas).Asset(Asset)
                ]
            ]
            + SHorizontalBox::Slot().AutoWidth()
            [
                SNew(SBox).WidthOverride(320).Padding(4)
                [
                    SNew(SVerticalBox)
                    + SVerticalBox::Slot().AutoHeight().Padding(2, 2, 2, 6)
                    [
                        SNew(STextBlock)
                        .Text(LOCTEXT("Layers", "属性 · 高度 · 多层锚点"))
                        .Font(FCoreStyle::GetDefaultFontStyle(TEXT("Bold"), 11))
                    ]
                    + SVerticalBox::Slot().FillHeight(1.0f)[DetailsView.ToSharedRef()]
                ]
            ]
        ]
    ];
}

TSharedRef<SWidget> SPlanForgeEditorWidget::BuildTopBar()
{
    return SNew(SHorizontalBox)
        + SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
        [
            SNew(STextBlock)
            .Text(LOCTEXT("Title", "平面工坊 PlanForge  ·  UE 5.8"))
            .Font(FCoreStyle::GetDefaultFontStyle(TEXT("Bold"), 12))
        ]
        + SHorizontalBox::Slot().FillWidth(1.0f)[SNew(SSpacer)]
        + SHorizontalBox::Slot().AutoWidth().Padding(2)
        [
            SNew(SButton).OnClicked_Lambda([this]() { if (Canvas.IsValid()) Canvas->Undo(); return FReply::Handled(); })
            [
                SNew(STextBlock).Text(LOCTEXT("Undo", "撤销"))
            ]
        ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2)
        [
            SNew(SButton).OnClicked_Lambda([this]() { if (Canvas.IsValid()) Canvas->Redo(); return FReply::Handled(); })
            [
                SNew(STextBlock).Text(LOCTEXT("Redo", "重做"))
            ]
        ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2)
        [
            SNew(SButton).OnClicked_Lambda([this]() { if (Canvas.IsValid()) Canvas->DeleteSelection(); return FReply::Handled(); })
            [
                SNew(STextBlock).Text(LOCTEXT("Delete", "删除"))
            ]
        ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2)
        [
            SNew(SButton).ToolTipText(LOCTEXT("DupTip", "复制选中图元 (Ctrl+D)"))
            .OnClicked_Lambda([this]() { if (Canvas.IsValid()) Canvas->DuplicateSelection(); return FReply::Handled(); })
            [
                SNew(STextBlock).Text(LOCTEXT("Duplicate", "复制"))
            ]
        ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2)
        [
            SNew(SButton).OnClicked_Lambda([this]() { if (Canvas.IsValid()) Canvas->FitView(); return FReply::Handled(); })
            [SNew(STextBlock).Text(LOCTEXT("Fit", "适应窗口"))]
        ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2)
        [
            SNew(SButton).OnClicked_Lambda([this]() { SaveAsset(); return FReply::Handled(); })
            [SNew(STextBlock).Text(LOCTEXT("Save", "保存"))]
        ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2)
        [
            SNew(SButton).OnClicked_Lambda([this]() { ImportJson(); return FReply::Handled(); })
            [SNew(STextBlock).Text(LOCTEXT("Import", "导入 JSON"))]
        ]
        + SHorizontalBox::Slot().AutoWidth().Padding(2)
        [
            SNew(SButton).OnClicked_Lambda([this]() { SyncGitHub(); return FReply::Handled(); })
            [SNew(STextBlock).Text(LOCTEXT("Sync", "同步 GitHub"))]
        ];
}

TSharedRef<SWidget> SPlanForgeEditorWidget::BuildToolPalette()
{
    // 工具按钮：图标来自自定义 Slate 样式集 PlanForgeStyle；文字作为图标缺失时的兜底标签。
    auto ToolButton = [this](const FText& Label, EPlanForgeTool Tool, const FName& IconName) -> TSharedRef<SWidget>
    {
        return SNew(SButton)
            .HAlign(HAlign_Center)
            .ToolTipText(Label)
            .OnClicked_Lambda([this, Tool]() { SetTool(Tool); return FReply::Handled(); })
            [
                SNew(SVerticalBox)
                + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
                [
                    SNew(SBox).WidthOverride(18.0f).HeightOverride(18.0f)
                    [
                        SNew(SImage)
                        .Image(FPlanForgeStyle::GetBrush(IconName))
                        .ColorAndOpacity(FSlateColor::UseForeground())
                    ]
                ]
                + SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
                [
                    SNew(STextBlock)
                    .Text(Label)
                    .Font(FCoreStyle::GetDefaultFontStyle(TEXT("Regular"), 9))
                ]
            ];
    };

    const FName SelectIcon(TEXT("PlanForge.SelectTool"));
    const FName WallIcon(TEXT("PlanForge.WallTool"));
    const FName GenericIcon(TEXT("PlanForge.Icon128"));

    return SNew(SVerticalBox)
        + SVerticalBox::Slot().AutoHeight().Padding(0, 1)[ToolButton(LOCTEXT("Select", "选择"), EPlanForgeTool::Select, SelectIcon)]
        + SVerticalBox::Slot().AutoHeight().Padding(0, 1)[ToolButton(LOCTEXT("Wall", "墙体"), EPlanForgeTool::Wall, WallIcon)]
        + SVerticalBox::Slot().AutoHeight().Padding(0, 1)[ToolButton(LOCTEXT("Room", "房间"), EPlanForgeTool::Room, GenericIcon)]
        + SVerticalBox::Slot().AutoHeight().Padding(0, 1)[ToolButton(LOCTEXT("Door", "门"), EPlanForgeTool::Door, GenericIcon)]
        + SVerticalBox::Slot().AutoHeight().Padding(0, 1)[ToolButton(LOCTEXT("Window", "窗"), EPlanForgeTool::Window, GenericIcon)]
        + SVerticalBox::Slot().AutoHeight().Padding(0, 1)[ToolButton(LOCTEXT("Column", "柱"), EPlanForgeTool::Column, GenericIcon)]
        + SVerticalBox::Slot().AutoHeight().Padding(0, 1)[ToolButton(LOCTEXT("Sofa", "沙发"), EPlanForgeTool::Sofa, GenericIcon)]
        + SVerticalBox::Slot().AutoHeight().Padding(0, 1)[ToolButton(LOCTEXT("Bed", "床"), EPlanForgeTool::Bed, GenericIcon)]
        + SVerticalBox::Slot().AutoHeight().Padding(0, 1)[ToolButton(LOCTEXT("Table", "桌椅"), EPlanForgeTool::Table, GenericIcon)]
        + SVerticalBox::Slot().AutoHeight().Padding(0, 1)[ToolButton(LOCTEXT("Dim", "标注"), EPlanForgeTool::Dimension, GenericIcon)]
        + SVerticalBox::Slot().AutoHeight().Padding(0, 1)[ToolButton(LOCTEXT("Text", "文字"), EPlanForgeTool::Text, GenericIcon)]
        + SVerticalBox::Slot().AutoHeight().Padding(0, 1)[ToolButton(LOCTEXT("Measure", "测距"), EPlanForgeTool::Measure, GenericIcon)];
}

void SPlanForgeEditorWidget::SetTool(EPlanForgeTool Tool)
{
    ActiveTool = Tool;
    if (Canvas.IsValid()) Canvas->SetTool(Tool);
}

void SPlanForgeEditorWidget::SaveAsset()
{
    if (!Asset) return;
    Asset->MarkPackageDirty();
    UEditorAssetLibrary::SaveLoadedAsset(Asset, true);
}

void SPlanForgeEditorWidget::SyncGitHub()
{
    FString Message;
    const bool bOk = FPlanForgeGitHubSync::SyncFloorPlan(Asset, &Message);
    FNotificationInfo Info(FText::FromString(Message));
    Info.ExpireDuration = 4.0f;
    FSlateNotificationManager::Get().AddNotification(Info);
}

void SPlanForgeEditorWidget::ImportJson()
{
    if (!Asset) return;
    IDesktopPlatform* DesktopPlatform = FDesktopPlatformModule::Get();
    if (!DesktopPlatform) return;

    TArray<FString> OutFiles;
    const bool bOpened = DesktopPlatform->OpenFileDialog(
        FSlateApplication::Get().FindWidgetWindow(AsShared()),
        LOCTEXT("ImportJsonTitle", "选择 PlanForge JSON 文件").ToString(),
        TEXT(""), TEXT(""), TEXT("JSON 文件 (*.json)|*.json"),
        EFileDialogFlags::None, OutFiles);
    if (!bOpened || OutFiles.Num() == 0) return;

    FString Json;
    if (!FFileHelper::LoadFileToString(Json, *OutFiles[0]))
    {
        FNotificationInfo Info(LOCTEXT("ImportFail", "JSON 文件读取失败"));
        Info.ExpireDuration = 4.0f;
        FSlateNotificationManager::Get().AddNotification(Info);
        return;
    }

    FString Message;
    const bool bOk = FPlanForgeGitHubSync::ImportFromJson(Asset, Json, &Message);
    if (bOk && Canvas.IsValid()) Canvas->Refresh();
    if (DetailsView.IsValid()) DetailsView->ForceRefresh();

    FNotificationInfo Info(FText::FromString(Message));
    Info.ExpireDuration = 4.0f;
    FSlateNotificationManager::Get().AddNotification(Info);
}

#undef LOCTEXT_NAMESPACE
