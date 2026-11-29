# PlanForge 系统检查报告：引用 / 搭建 / 渲染

检查日期：2026-11-29　｜　范围：PlanForge UE5.8 插件全部 55 源文件（28 头文件 + 27 源文件）

## 一、引用检查 — ✅ 通过

| 检查项 | 结果 |
|---|---|
| `.cpp` 自包含对应头文件 | 全部通过 |
| 花括号 / 圆括号平衡 | 全部通过 |
| `UMaterialInterface` / `UStaticMesh` 前向声明 | 通过（`PlanForgeTypes.h` 已 include `Engine/StaticMesh.h` 并声明 `class UMaterialInterface;`） |
| 模块依赖 | `Engine` 已覆盖 StaticMesh / NaniteSettings / 材质 / ISM，无缺失、无冗余 |
| UE5.8 API 静态核验 | **2492 调用点，0 FAIL / 0 WARN** |

> 初次脚本对 `PlanForgeBuildingModule.h` 的前向声明告警为误报——其类型定义来自 `PlanForgeTypes.h` 的完整 include。

## 二、搭建检查 — ✅ 通过（含 1 项设计说明）

链路：`拖入平面图资产 → UPlanForgeActorFactory::PostSpawnActor → RebuildBuilding`

| 检查项 | 结果 |
|---|---|
| 模块资产缺省兜底 | 平面图未指定模块时自动创建带 Cube 的运行时默认模块，拖入即可拼搭 |
| 缩放归一化 | `缩放 = 目标尺寸 / BaseSize`，Cube 与自定义 OBJ 均正确 |
| BaseSize 边界 | 零/负值回退 Cube(100,100,100)，避免除零 |
| Z 定位 | `中心Z = 层偏移 + 底面Z + 高度/2`；墙柱家具贴地、窗留 90cm 窗台 |
| 多层锚点 | 按层 Key/Id/Name 匹配 ZOffset 与 2D Anchor，缺省回退第一层 |
| 材质优先级 | 图元对象级覆盖 > 模块条目默认 > 网格自身材质 |
| 组件命名冲突 | `BuildSerial` 递增唯一命名，多次重建无冲突 |
| 对象键映射 | 7 种可生成实体（Wall/Door/Window/Column/Sofa/Bed/Table）与默认模块条目一一对应 |

**设计说明（非 bug）**：楼梯 / 斜坡不在平面图资产的 `FPlanForgeObject` 路径中，而是由 WallBuilder 的独立工具（`WallBuilderStairTool` / `WallBuilderRampTool`）在场景里直接生成独立 Actor（`AWallBuilderStairActor` / `AWallBuilderRampActor`）。因此这两类构件不会随「平面图资产拖入」自动生成，需用 WallBuilder 工具单独绘制。

## 三、渲染检查 — ✅ 通过

| 检查项 | 结果 |
|---|---|
| 材质 PBR 连线 | BaseColor / Normal / AO / Roughness / Metallic 全部正确连接 |
| Normal 贴图 | `TC_NORMALMAP` 压缩 + 关闭 sRGB |
| ARM 贴图 | `TC_MASKS` 压缩 + 关闭 sRGB（R=AO / G=Rough / B=Metal） |
| 着色模型 | Default Lit（参与 Lumen 全局光照与反射） |
| Two Sided | 关闭（保证 Lumen 法线与阴影正确） |
| Nanite | 导入的 StaticMesh 开启 Nanite；ISM 使用 Nanite 网格自动走 Nanite 路径 |
| Lumen 组件 | ISM 设为 Static + 投射动态阴影，参与 Lumen 间接光照 |
| 烘焙 | 无任何 Lightmap / 静态光照烘焙设置 |

**限制说明**：Nanite 只支持导入的 `UStaticMesh`，无法用于运行时程序化网格（RMC/PMC）；引擎兜底 Cube 未开 Nanite，仅在未导入自定义模块时临时使用。Lumen 的项目级开关需在你自己的 UE5.8 项目渲染设置中确认开启（插件不改 DefaultEngine.ini）。

## 四、总结

三方面检查**未发现会导致编译失败、拼搭错误或渲染异常的真实代码问题**。上一轮新增的 Lumen/Nanite 支持已正确接入导入脚本与拼搭组件。唯一需要知晓的是楼梯/斜坡的独立工具路径（见第二节设计说明）。

> 沙箱无 UE5.8 引擎，无法真实编译/渲染；以上为静态与数值层面的系统检查。
