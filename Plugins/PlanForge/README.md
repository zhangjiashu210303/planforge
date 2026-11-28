# PlanForge UE 插件（UE 5.8）

把网页版平面建筑图编辑器搬到 Unreal Engine 5.8 的 C++ 插件。包含两种自定义 UAsset、独立 Slate 编辑界面、拖入场景自动建模、GitHub 自动同步；并已完整并入 WallBuilder 的建模工具集，**全部几何统一使用静态网格体**。

## 目录

```
PlanForge.uplugin
Config/DefaultPlanForge.ini          # GitHub 仓库与令牌配置
Resources/                           # 工具图标（从 WallBuilder 并入）
Source/PlanForge/                    # 运行时模块
  Public/                            #   PlanForge 资产/类型 + Public/WallBuilder/* 模型 Actor
  Private/WallBuilder/               #   WallBuilder 6 类 Actor + 命令历史（静态网格体版）
Source/PlanForgeEditor/              # 编辑器模块
  Private/WallBuilder/               #   EditorMode / Toolkit / Commands
  Private/WallBuilder/Tools/         #   Select / Wall / Floor / Stair / Ramp / Reference 六工具
Content/PlanForge/                   # 生成的 .uasset / JSON 同步目标目录
```

## 安装

1. 把整个 `PlanForgeUE` 目录复制到项目的 `Plugins/PlanForge`。
2. 用 UE 5.8 打开项目，编译 C++（Visual Studio / Rider / UnrealBuildTool）。
3. 启用插件：`Edit → Plugins → PlanForge`。

## 两种资产

### 1. PlanForge 平面图（UPlanForgeFloorPlan）

- 在内容浏览器 `右键 → Miscellaneous → PlanForge Floor Plan` 创建。
- **双击打开独立编辑窗口**：左侧工具按钮、中间画布、右侧 Details 属性面板。
- Details 面板中新增：
  - **Height**：层高（米）。
  - **Multi Layer**：多层模式。
  - **Layers**：每层可设置 `Anchor X / Anchor Y`（上下对齐锚点）和 `Z Offset`。
  - **Module Asset**：引用第二种资产。
- 自带工具：选择、墙、房间、门、窗、柱、沙发、床、桌椅、标注、文字、测距。

### 2. PlanForge 建筑模块（UPlanForgeBuildingModule）

- 内容浏览器 `右键 → Miscellaneous → PlanForge Building Module` 创建。
- `Entries` 数组中新增条目：`Key` + `StaticMesh` 或 `BlueprintClass`（优先静态网格体）。

## 并入的 WallBuilder 功能（全部静态网格体）

编辑器模式 `EM_WallBuilderEditorMode` 已注册进 PlanForgeEditor 模块，视口模式下拉框可选择 **WallBuilder**：

| 工具 | 功能 | 实现 |
|---|---|---|
| Select | 选择/移动墙、楼梯、斜坡、楼板；锚点编辑、开洞、Transform Gizmo | `UInstancedStaticMeshComponent` |
| Wall | 点击绘制墙体，闭合判定、角度/长度吸附、墙角斜切、门窗开洞 | Cube 实例按洞口切段 |
| Floor | 点选边界生成多边形楼板，网格吸附、贴墙顶 | Cube 实例扫描线拆分 |
| Stair | 两点绘制楼梯，宽度/总高/步数可调 | 每级台阶一个 Cube 实例 |
| Ramp | 两点绘制坡道，起止高度可调 | 带倾角 Cube 实例 |
| Reference | 导入平面图作参考底图，缩放/透明度/位置/高度可调 | 引擎 Plane 静态网格体 |

- 命令历史（`UWallBuilderCommandHistory`）提供生成/移动/删除/修改的撤销重做。
- **所有 Actor 均不再使用 `UProceduralMeshComponent`**：`AWallBuilderWallActor / FloorActor / StairActor / RampActor / FloorPlanActor` 统一改为 `UInstancedStaticMeshComponent` + `/Engine/BasicShapes/Cube`，参考图用 `/Engine/BasicShapes/Plane`。
- 墙角斜切参数保留并继续参与相邻墙检测与吸附；静态网格模式下墙角由盒体自然重叠闭合。

## 拖入场景自动建模

把平面图资产拖到关卡生成 `APlanForgeBuildingActor`：

- 每个静态网格体一个 `UInstancedStaticMeshComponent`，批量 `AddInstance`。
- 蓝图条目用 `UChildActorComponent`。
- 多层按 `Z Offset` 生成，按 `Anchor` 对齐。

## GitHub 自动同步

编辑器工具栏 **同步GitHub** → 导出 JSON 与 `.uasset` 到 `Content/PlanForge/` 并推送到 `zhangjiashu210303/planforge` 的 `main`。令牌优先级：环境变量 `PLANFORGE_GITHUB_TOKEN` → `GITHUB_TOKEN` → ini 的 `GitHubToken`。不要把令牌提交进仓库。

## 已知限制

- 沙箱未安装 UE 引擎，无法真正编译；以 UE 5.8 头文件做静态符号核验（见 `api_check_report.md`）。
- 墙角斜切在静态网格模式下不生成真正的斜切几何，墙角由盒体重叠闭合；参数仍保留给吸附/检测逻辑。
- 参考图材质为运行时创建，编辑器关闭后需重新导入图片设置。
