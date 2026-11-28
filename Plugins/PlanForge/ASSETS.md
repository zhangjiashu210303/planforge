# PlanForge 免费资源清单

本目录收录 PlanForge 建筑可视化所用的**全部 CC0 公有领域资源**，可商用、无需署名。资源由 `Tools/` 下的脚本从多个来源下载，可重复运行。

## 一、PBR 材质贴图（50 种）

| 批次 | 分辨率 | 数量 | 来源 | 目录 | 下载脚本 |
|---|---|---|---|---|---|
| 第 1 批 | 1K (1024px) | 12 种 | Poly Haven | `Textures/1k/` | `Tools/download_polyhaven_1k.py` |
| 第 2+3 批 | 2K (2048px) | 38 种 | Poly Haven | `Textures/2k/` | `Tools/download_polyhaven_2k.py` + `download_polyhaven_2k_more.py` |

每种材质含 3 张贴图：
- `basecolor` — BaseColor（sRGB）
- `normal_dx` — Normal Map（DirectX，UE 用，关闭 sRGB / TC_Normalmap）
- `arm` — AO / Roughness / Metalness 合并图（关闭 sRGB / TC_Masks）

清单见各目录的 `materials_manifest.json`。

## 二、免费 3D 模型（69 个）

### 来源 1：Poly Haven（20 个，CC0）
- 目录：`Meshes/PolyHaven/<模型ID>/`
- 格式：完整 glTF 包（`.gltf` + `.bin` + `textures/*.jpg`，1K 贴图）
- 下载脚本：`Tools/download_polyhaven_models.py`（加 `--all` 可下载全部 149 个建筑/家具类）
- 内容：沙发、扶手椅、木椅、餐桌、茶几、床、书架、柜子、路灯、吊灯、路障、消防栓等
- UE 导入：用 Epic **glTF Importer** 导入 `<模型ID>_1k.gltf`

### 来源 2：GitHub CC0 低模建筑库（49 个，CC0-1.0）
- 仓库：`kayquer/kit-cidade-lowpoly`
- 目录：`Meshes/CC0GitHub/<类别>/`
- 格式：单文件 `.glb`（贴图内嵌），UE glTF Importer 可直接导入
- 下载脚本：`Tools/download_cc0_github_models.py`
- 类别：住宅(residencial)、商业(comercial)、家具(mobiliario)、街道(ruas)、公共设施(publicos)、工业(industrial)、地形(terreno)
- 清单：`Meshes/CC0GitHub/models_manifest.json`（含三面数、描述、来源）

### 来源 3：Sketchfab（需 token，工具链已备）
- `Tools/sketchfab/` — 支持搜索/下载/批量，token 从环境变量 `SKETCHFAB_TOKEN` 读取
- 精选 CC0 清单：`Tools/sketchfab/curated_building_models.json`
- 用法见 `Tools/sketchfab/README.md`

## 三、一键导入 UE

在 UE5.8 编辑器 Python 控制台执行：

```python
py "<插件路径>/Tools/ue_import_assets.py"
```

脚本会自动：
1. 导入 1K + 2K 全部 50 种贴图（正确设置 Normal/ARM 压缩与 sRGB）
2. 创建 50 个 UMaterial（连好 BaseColor / Normal / AO / Roughness / Metalness）
3. 导入 9 个建筑模块 OBJ 为 StaticMesh
4. 创建默认建筑模块资产并登记网格 + 材质
5. 创建示例平面图资产

导入后把平面图资产拖入场景即可自动拼搭带材质的建筑。

glTF/GLB 模型需在 UE 中启用 **glTF Importer** 插件后，单独导入 `Meshes/PolyHaven/` 和 `Meshes/CC0GitHub/` 下的文件。
