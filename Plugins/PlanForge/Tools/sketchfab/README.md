# Sketchfab 模型下载工具

## 为什么还没有直接下载好模型？

Sketchfab 与 Poly Haven 不同：**下载模型文件强制要求 OAuth access token**，且模型必须
是「可下载」并且你接受其授权条款。当前沙箱没有 token，下载端点实测返回 `401
Authentication credentials were not provided`，因此无法直接落地模型文件。

这是 Sketchfab 的平台限制，不是脚本问题。工具链已备好，填上 token 即可一键下载。

## 获取 token

Sketchfab 账户 → Settings → Developer → Tokens → 创建一个 access token。

## 使用

```bash
# 1) 设置 token（仅在当前终端生效，不会写入任何文件）
export SKETCHFAB_TOKEN=你的token

# 2) 下载精选建筑/家具模型（CC0 公有领域，低模）到 Content/PlanForge/Meshes/Sketchfab
python3 sketchfab_download.py bulk \
  --in curated_building_models.json --limit 7 \
  --out ../../Content/PlanForge/Meshes/Sketchfab

# 3) 或下载单个模型
python3 sketchfab_download.py download --uid <UID> --out ../../Content/PlanForge/Meshes/Sketchfab

# 4) 搜索更多候选（无需 token）
python3 sketchfab_download.py search --query "low poly table" --out candidates_table.json
```

下载结果：`glb` 为单文件，或 `gltf` 为 zip（自动解压为 `scene.gltf` + `scene.bin` + `textures/`），
另附 `<uid>_meta.json` 记录来源与授权。

导入 UE：glTF/GLB 可用 Epic 官方 **glTF 2.0 Importer** 插件导入为 StaticMesh；
导入后可在 `UPlanForgeBuildingModule` 里登记为新模块，并用 `AutoRegisterMeshes` / `BaseSize`
流程设置拼搭尺寸（见 `../ue_import_assets.py`）。

## 已选模型（CC0，均可下载）

见 `curated_building_models.json`。全部为 CC0 公有领域、低面数，适合建筑可视化。

> 授权提醒：CC0 可自由使用；若改选 CC-BY 模型需署名原作者。请遵守每个模型的授权条款。
