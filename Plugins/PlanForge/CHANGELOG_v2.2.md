# PlanForge v2.2 更新说明

本轮围绕「扩写功能 / 检查使用功能 / 添加材质 / Poly Haven 1K / 可用静态网格体」展开，PlanForge 保持主体。

## 1. Poly Haven 1K 材质（1024px）

- 来源：`polyhaven.com` 官方 API，12 种建筑常用材质。
- 每种下载 3 张 1K 贴图：BaseColor、Normal(DirectX)、ARM(R=AO/G=Rough/B=Metal)。
- 共 **12 材质 / 36 张贴图**，位于 `Content/PlanForge/Textures/1k/`。
- 下载脚本：`Tools/download_polyhaven_1k.py`（可重跑、可换材质）。

| 材质 ID | 用途 |
| --- | --- |
| concrete_wall_001 | 混凝土墙 |
| brick_wall_001 | 砖墙 |
| beige_wall_001 | 米色抹灰墙 |
| painted_plaster_wall | 涂料墙 |
| grey_plaster | 灰泥 |
| concrete_floor_01 | 混凝土地面 |
| wood_floor | 木地板 |
| wood_plank_wall | 木墙板 |
| marble_01 | 大理石 |
| clay_roof_tiles | 黏土屋顶瓦 |
| metal_plate | 金属板 |
| anti_skid_tiles | 防滑地砖 |

## 2. 可用静态网格体（StaticMesh 源文件）

- 纯 Python 生成 9 个建筑模块 OBJ（Z-up，厘米，100cm 基准长度，与拼搭缩放公式兼容）：
  墙、门、窗、柱、沙发、床、桌椅、楼梯、斜坡。
- 位置：`Content/PlanForge/Meshes/Source/SM_PF_*.obj`。
- 生成脚本：`Tools/generate_static_meshes.py`。
- 一键导入：`Tools/ue_import_assets.py`（UE 编辑器 Python 控制台运行）会：
  1. 导入 36 张贴图为 Texture2D（法线设为 TC_Normalmap、ARM 关闭 sRGB）；
  2. 创建 12 个 `M_PF_<id>` 材质并连好 BaseColor / Normal / AO / Rough / Metal；
  3. 导入 9 个 OBJ 为真正的 StaticMesh；
  4. 创建默认建筑模块 UAsset，自动登记网格与材质（含楼梯/斜坡）；
  5. 一份资产建好后即可拖入场景自动拼搭。

## 3. C++ 功能扩写

### 材质系统
- `FPlanForgeObject` 新增**对象级材质覆盖** `Material`：拼搭时优先级为
  **图元材质 > 模块条目材质 > 网格自身材质**，对应 HTML 版「每个图元单独配色/材质」。
- `UPlanForgeBuildingModule` 新增 `AutoRegisterMeshes()` / `SetMaterialForKey()`，
  可按语义键（SM_PF_Wall -> Wall）批量登记网格与设置材质。

### 建筑拼搭规则
- 门：贴地生成，高度为 85% 层高；窗：居中并留出 0.9m 窗台，高度为 50% 层高；
  均按图元角度旋转，按层锚点与 ZOffset 定位。
- 楼梯/斜坡网格体已纳入自动登记。

### 对齐 HTML 编辑器
- 往返 JSON：新增 `FPlanForgeGitHubSync::ImportFromJson()` 与编辑器「导入 JSON」按钮，
  可把 HTML 版导出的 JSON 反向导入还原平面图。
- JSON 导出补齐 `offset/size/locked/material` 字段。
- 画布新增 `DuplicateSelection()`（Ctrl+D 复制选中图元）与 Ctrl+A 全选，工具栏加「复制」按钮。

## 4. 检查结果

- **UE5.8 API 静态核验**：扫描 55 个源文件 / 107 个头文件 / 2488 个调用点，
  `0 FAIL / 0 WARN`（`api_check_report.md`）。
- **静态自检**：所有源文件花括号/圆括号平衡；新增函数声明与实现一一配对。
- **资源自检**：12 材质×3 贴图齐全，9 个网格体齐全，Python 脚本语法编译通过。

> 说明：沙箱未安装 UE5.8 引擎，无法执行 UHT / UnrealBuildTool 真实编译与渲染。
> 上述核验为无编译器环境下最接近真实调用的静态验证。导入脚本需在 UE 编辑器内运行一次以生成 .uasset。
