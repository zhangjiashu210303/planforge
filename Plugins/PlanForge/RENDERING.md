# PlanForge 渲染说明：Lumen × Nanite（无烘焙）

本插件的渲染目标是 **Lumen 实时全局光照 + Nanite 虚拟几何体，不使用光照烘焙**。

## 一、为什么不用 RMC / PMC

| 方案 | Nanite | Lumen | 说明 |
|---|---|---|---|
| **StaticMesh + ISM（本插件采用）** | ✅ 支持 | ✅ 支持 | 导入的网格开启 Nanite 后，ISM 实例自动走 Nanite 路径；Lumen 全局光照/反射正常 |
| RuntimeMeshComponent (RMC) | ❌ 不支持 | ✅ 支持 | 第三方插件，运行时网格无法建 Nanite 数据 |
| ProceduralMeshComponent (PMC) | ❌ 不支持 | ✅ 支持 | UE 内置，同样不支持 Nanite |

Nanite 是**离线构建的虚拟几何体**，只能挂在导入的 `UStaticMesh` 资产上；任何运行时程序化生成的网格都无法使用 Nanite。因此要同时满足「Nanite + Lumen + 不烘焙」，唯一正确方案就是 StaticMesh + ISM。

## 二、Nanite 如何生效

1. `Tools/ue_import_assets.py` 导入 9 个建筑模块 OBJ 后，对每个 `UStaticMesh` 调用 Nanite 设置（兼容 UE5.8 的 `SetNaniteSettings` / `MeshNaniteSettings.enabled`）。
2. 你用 glTF Importer 导入的 PolyHaven / CC0GitHub 模型，运行一次 `Tools/ue_enable_nanite_all.py` 批量开启 Nanite。
3. `APlanForgeBuildingActor::RebuildBuilding()` 用 `UInstancedStaticMeshComponent` 引用这些网格——**ISM 使用 Nanite 网格时自动以 Nanite 渲染**，无需在组件上重复设置。

> 注意：`/Engine/BasicShapes/Cube` 是模块资产的兜底网格，引擎自带、未开 Nanite，仅在没有导入自定义网格时临时使用。要获得 Nanite 收益，请运行导入脚本生成真实模块资产。

## 三、Lumen 如何生效

- 材质：导入脚本创建的 `M_PF_*` 材质使用 **Default Lit** 着色模型，连接 BaseColor / Normal(DirectX) / ARM（AO、Roughness、Metallic），这是 Lumen 全局光照与反射所需的标准 PBR 输入。
- 组件：ISM 设为 `Static` 移动性并投射动态阴影，参与 Lumen 间接光照。
- **不烘焙**：不生成光照贴图（Lightmap），不使用静态光照烘焙。Lumen 是完全动态的 GI/反射方案。

> 本项目配置（DefaultEngine.ini）按你的要求未改动。Lumen 的项目级开关（Dynamic Global Illumination Method = Lumen、Reflection Method = Lumen）需在你自己的 UE5.8 项目渲染设置中确认开启——这是项目级设置，插件代码不覆盖。

## 四、核验状态

- UE5.8 API 静态核验：2492 调用点，0 FAIL / 0 WARN。
- `UStaticMesh::SetNaniteSettings` / `GetNaniteSettings` / `IsNaniteEnabled` 已对照 UE5.8 头文件快照确认存在。
- 沙箱无 UE5.8 引擎，无法真实编译/渲染；Nanite/Lumen 的最终效果需在你的 UE5.8 项目中导入资源后确认。
