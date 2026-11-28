# PlanForge UE 插件（UE 5.8）

把网页版平面建筑图编辑器搬到 Unreal Engine 5.8 的 C++ 插件。包含两种自定义 UAsset、独立 Slate 编辑界面、拖入场景自动建模、GitHub 自动同步。

## 目录

```
PlanForge.uplugin
Config/DefaultPlanForge.ini          # GitHub 仓库与令牌配置
Source/PlanForge/                    # 运行时模块：数据结构 + 建筑 Actor
Source/PlanForgeEditor/              # 编辑器模块：资产类型、编辑器、拖拽工厂、同步
Content/PlanForge/                   # 生成的 .uasset / JSON 同步目标目录
```

## 安装

1. 把整个 `PlanForgeUE` 目录复制到项目的 `Plugins/PlanForge`。
2. 用 UE 5.8 打开项目，编译 C++（Visual Studio / Rider / UnrealBuildTool）。
3. 启用插件：`Edit → Plugins → PlanForge`。

## 两种资产

### 1. PlanForge 平面图（UPlanForgeFloorPlan）

- 在内容浏览器 `右键 → Miscellaneous → PlanForge Floor Plan` 创建。
- **双击打开独立编辑窗口**：左侧工具按钮、中间画布、右侧 Details 属性面板，布局和网页版一致。
- Details 面板中新增：
  - **Height**：层高（米）。
  - **Multi Layer**：多层模式。
  - **Layers**：每层可设置 `Anchor X / Anchor Y`（上下对齐锚点）和 `Z Offset`（层高偏移）。所有层保持相同 Anchor 即可垂直对齐。
  - **Module Asset**：引用第二种资产。
- 支持工具：选择、墙、房间、门、窗、柱、沙发、床、桌椅、标注、文字、测距；滚轮缩放、中键平移、右键取消绘制。

### 2. PlanForge 建筑模块（UPlanForgeBuildingModule）

- 内容浏览器 `右键 → Miscellaneous → PlanForge Building Module` 创建。
- 双击打开 Details 面板，在 `Entries` 数组中新增条目：
  - `Key`：`Wall` / `Door` / `Window` / `Column` / `Sofa` / `Bed` / `Table`。
  - `StaticMesh` 或 `BlueprintClass`：二选一（优先静态网格体）。
  - `BaseLength`：模块基准长度。
- 示例网格建议做成 **1m×1m×1m 单位方块**，插件按米换算缩放。

## 拖入场景自动建模

把平面图资产从内容浏览器拖到关卡，会自动生成 `APlanForgeBuildingActor`：

- 为每个静态网格体创建 `UInstancedStaticMeshComponent` 并批量 `AddInstance`。
- 蓝图条目使用 `UChildActorComponent` 实例化。
- **不使用 ProceduralMeshComponent**。
- 多层模式下每个图层按 `Z Offset` 生成一层，按 `Anchor` 对齐。
- 修改平面图或 Details 后调用 `RebuildBuilding()` 重建。

## GitHub 自动同步

编辑器工具栏点击 **同步GitHub**，或在资产保存后调用 `FPlanForgeGitHubSync::SyncFloorPlan()`：

- 导出 JSON 到 `Content/PlanForge/<资产名>.json`。
- 上传 `.uasset` 二进制到 `Content/PlanForge/<资产名>.uasset`。
- 默认仓库 `zhangjiashu210303/planforge` 的 `main` 分支，可在 `Config/DefaultPlanForge.ini` 修改。

令牌读取优先级：环境变量 `PLANFORGE_GITHUB_TOKEN` → 环境变量 `GITHUB_TOKEN` → ini 的 `GitHubToken`。**不要把令牌提交进仓库**，推荐用环境变量。

## 已知限制

- 当前沙箱无 UE 引擎，源码未编译验证；API 按 UE 5.6 习惯编写，已按 5.8 头文件核对并修正 MakeLines、FActorFactoryAssetProxy、LongPackageNameToFilename 等 API。
- 画布编辑器是 Slate 实现的简化版，交互逻辑与网页版一致，但视觉样式使用引擎默认样式。
- 文字工具创建后可在 Details 中编辑内容，未实现网页版的即时输入框弹窗。
- 自动同步为手动按钮触发；如需保存即同步，可在 `UPlanForgeFloorPlan` 的 `PostSaveRoot` 中调用同步接口。
