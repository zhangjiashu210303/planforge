# PlanForge 全量代码审查报告

日期：2026-11-29
范围：插件全部源码（28 头文件 + 27 cpp + 2 Build.cs，9263 行）+ 9 个 Python 工具脚本 + uplugin 配置
目标：逐文件检查「引用 / 搭建 / 渲染 / 生命周期 / 构建配置」，找出并修复会导致编译或运行失败的真实问题。

---

## 一、审查方法

1. **UE5.8 API 核验**：`check_api_calls.py` 扫描全部函数调用，对照 UE5.8 头文件快照 + KNOWN_INHERITED_API。
2. **静态扫描**：括号/预处理平衡、自包含、前向声明、UFUNCTION 声明-实现配对、可疑模式（TODO/硬编码/裸 new）、重复定义、NewObject 生命周期。
3. **逐文件精读**：PlanForge Runtime 主体、Editor 层、WallBuilder 6 工具 + 5 Actor + 命令历史 + EditorMode/Toolkit、9 个脚本。
4. **外部核实**：对本地头文件快照缺失的 API（ULocalMouseHoverBehavior 委托、Material 编辑器 API 的 WITH_EDITOR 保护）用官方文档核实。

---

## 二、发现并修复的真实问题（5 处）

### 1. 【编译错误】静态函数 lambda 误用 `[this]`
- 文件：`Source/PlanForgeEditor/Private/PlanForgeStyle.cpp:36`
- 问题：`FPlanForgeStyle::Initialize()` 是静态函数，内部 `auto RegIcon = [this](...)` 捕获 `this`。静态成员函数无 `this` 指针，必然编译失败。
- 修复：改为 `[]`（`StyleSet` 是静态成员，无需捕获）。

### 2-4. 【非编辑器构建失败】WallBuilder 三个 Actor 的编辑器虚函数缺 WITH_EDITOR 保护
- 文件：
  - `WallBuilderWallActor.h/.cpp`（`PostEditMove`）
  - `WallBuilderStairActor.h/.cpp`（`PostEditChangeProperty`、`PostEditMove`）
  - `WallBuilderRampActor.h/.cpp`（同上）
- 问题：UE5.8 中 `AActor::PostEditChangeProperty` / `PostEditMove` 均声明在 `#if WITH_EDITOR` 内。这 3 个 Actor 无条件 `override`，在打包/服务器构建（WITH_EDITOR=0）中基类无此虚函数，编译失败。对比：`PlanForgeBuildingActor` 已正确保护，属合并疏漏。
- 修复：头文件声明与 cpp 实现均用 `#if WITH_EDITOR` 包裹。

### 5. 【非编辑器构建失败】Runtime 模块直接调用材质编辑器 API
- 文件：`Source/PlanForge/Private/WallBuilder/WallBuilderFloorPlanActor.cpp`
- 问题：`PlanForge` 是 Runtime 模块，但 `GetOrCreateBaseMaterial()` 直接调用 `GetEditorOnlyData()`（WITH_EDITORONLY_DATA）、`PostEditChange()`（WITH_EDITOR），并构造 `UMaterialExpression*`、`ExpressionCollection.Expressions`。这些在非编辑器构建不可用，打包会失败。
- 修复：
  - 材质表达式头 include 移入 `#if WITH_EDITOR`。
  - 函数体分构建配置：`#if WITH_EDITOR` 保留原动态建材质逻辑；`#else` 回退到引擎自带 `/Engine/EngineMaterials/DefaultMaterial`。参考图工具本身 `NotPlaceable`、仅编辑器使用，打包运行时不会真正展示，回退不影响功能。
  - `SetShadingModel` 经核实不在 WITH_EDITOR 保护内，保留在编辑器分支。

---

## 三、逐项检查结论

### 引用 ✅
- 头文件自包含、括号/预处理平衡、前向声明、模块依赖全部正确。
- 前向声明告警（如 `PlanForgeBuildingModule.h` 的 `UMaterialInterface`）经核实来自 `PlanForgeTypes.h` 的完整 include，为误报。
- `ULocalMouseHoverBehavior` 的 `BeginHitTestFunc`/`OnBeginHoverFunc`/`OnUpdateHoverFunc`/`OnEndHoverFunc` 委托字段名与签名，经 UE5.4/5.5 官方文档核实正确。

### 搭建 ✅
- `ActorFactory → RebuildBuilding` 全链路正确；缩放归一化（BaseSize）、Z 定位（贴地/窗台）、多层锚点、材质优先级（图元 > 模块 > 网格）、组件唯一命名（BuildSerial）、BaseSize 边界回退（GetMin()>0）全部核实。
- 设计说明（非 bug）：楼梯/斜坡走 WallBuilder 独立工具生成独立 Actor，不属于「平面图资产拖入生成」的结果。

### 渲染 ✅
- 材质 PBR 连线（BaseColor/Normal/AO/Rough/Metal）、Normal/ARM 压缩与 sRGB、Default Lit、Nanite 开启、Lumen 组件属性齐全。
- 无 PMC/RMC 残留（仅注释声明不使用）。
- 网格全部为 StaticMesh + ISM，Nanite 由导入脚本开启。

### 生命周期 / 内存 ✅
- `AddInputBehavior` 持有 behavior（无 outer 的 NewObject 是 UE 工具标准写法，安全）。
- 命令历史单例 `AddToRoot` 防 GC；ISM 组件由 UPROPERTY 数组持有；`DestroyComponent` + 递增命名避免重建冲突。

### 脚本与配置 ✅
- 9 个脚本语法通过；资源 manifest 与实际文件完全一致（1K 12 + 2K 38 材质零缺失；PolyHaven 20 + CC0GitHub 49 模型；9 OBJ + mesh_sizes.json）。
- `ue_import_assets.py` 双清单导入、Nanite 开启、BaseSize 写入逻辑正确。
- `ue_enable_nanite_all.py` 提供后续 glTF/GLB 模型批量开启 Nanite。
- uplugin（EngineVersion 5.8.0）+ 两个 Build.cs 依赖完整。

---

## 四、最终校验

- UE5.8 API 核验：**0 FAIL / 0 WARN**（107 头文件 / 2492+ 调用点）
- 括号/预处理平衡：全部通过
- `#if/#endif` 配对：全部通过
- Python 脚本语法：全部通过

## 五、仍需你在真实 UE5.8 环境确认

沙箱无 UE5.8 引擎，无法真实编译/渲染。以上为静态 + 数值 + 头文件对照层面的最强验证。请在你的项目中：
1. 用 UE5.8 编译插件，确认无编译错误；
2. 跑一次 `Tools/ue_import_assets.py` 生成 .uasset；
3. glTF/GLB 模型需启用 Epic 官方 glTF Importer 后单独导入，再跑 `ue_enable_nanite_all.py`。
