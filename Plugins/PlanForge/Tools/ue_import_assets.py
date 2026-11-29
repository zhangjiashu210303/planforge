# -*- coding: utf-8 -*-
"""PlanForge 资源一键导入（在 UE5.8 编辑器的 Python 控制台执行）。

功能：
  1. 导入 Poly Haven 1K + 2K 贴图（共 50 种材质）-> /Game/PlanForge/Textures
  2. 为每种材质创建 UMaterial（BaseColor / Normal / ARM 分通道）
  3. 导入 9 个建筑模块 OBJ -> /Game/PlanForge/Meshes（真正的 StaticMesh）
  4. 创建默认建筑模块 UAsset 并登记 网格 + 材质
  5. 创建一张示例平面图资产

用法: py "/<插件路径>/Tools/ue_import_assets.py"
"""
import json
import os
import unreal

PLUGIN_DIR = unreal.Paths.project_plugins_dir() + "PlanForge/"
CONTENT = PLUGIN_DIR + "Content/PlanForge"
# 两批贴图：1K(12 种) + 2K(38 种)，合计 50 种建筑材质
TEX_SOURCES = [
    ("1k", os.path.join(CONTENT, "Textures", "1k")),
    ("2k", os.path.join(CONTENT, "Textures", "2k")),
]
MESH_SRC = os.path.join(CONTENT, "Meshes", "Source")

DEST_TEX = "/Game/PlanForge/Textures"
DEST_MAT = "/Game/PlanForge/Materials"
DEST_MESH = "/Game/PlanForge/Meshes"


def log(msg):
    unreal.log("[PlanForge] " + str(msg))


def ensure_folder(path):
    if not unreal.EditorAssetLibrary.does_directory_exist(path):
        unreal.EditorAssetLibrary.make_directory(path)


def import_textures():
    ensure_folder(DEST_TEX)
    imported = {}
    total = 0
    for res, tex_src in TEX_SOURCES:
        manifest_path = os.path.join(tex_src, "materials_manifest.json")
        if not os.path.exists(manifest_path):
            log("!! {} manifest missing, skip (run download_polyhaven_{}.py)".format(res, res))
            continue
        with open(manifest_path, encoding="utf-8") as fp:
            manifest = json.load(fp)
        log("{}: importing {} materials".format(res, len(manifest)))
        for entry in manifest:
            mid = entry["id"]
            sub = DEST_TEX + "/" + mid
            ensure_folder(sub)
            paths = {}
            for semantic, fname in entry["textures"].items():
                src = os.path.join(tex_src, mid, fname)
                if not os.path.exists(src):
                    log("  missing source: " + src)
                    continue
                task = unreal.AssetImportTask()
                task.filename = src
                task.destination_path = sub
                task.automated = True
                task.replace_existing = True
                task.save = True
                unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
                obj_path = sub + "/" + os.path.splitext(fname)[0]
                tex = unreal.EditorAssetLibrary.load_asset(obj_path)
                if tex:
                    # 法线贴图用 TC_Normalmap，ARM 用线性色彩（关闭 sRGB）
                    if semantic == "normal_dx":
                        tex.set_editor_property("compression_settings",
                                                unreal.TextureCompressionSettings.TC_NORMALMAP)
                        tex.set_editor_property("srgb", False)
                    elif semantic == "arm":
                        tex.set_editor_property("srgb", False)
                        tex.set_editor_property("compression_settings",
                                                unreal.TextureCompressionSettings.TC_MASKS)
                    unreal.EditorAssetLibrary.save_loaded_asset(tex)
                    paths[semantic] = tex
            if paths:
                imported[mid] = paths
                total += 1
    log("textures imported: {} materials".format(total))
    return imported


def create_materials(textures):
    ensure_folder(DEST_MAT)
    tools = unreal.AssetToolsHelpers.get_asset_tools()
    for mid, chans in textures.items():
        mat_name = "M_PF_" + mid
        mat = unreal.EditorAssetLibrary.load_asset(DEST_MAT + "/" + mat_name)
        if not mat:
            mat = tools.create_asset(mat_name, DEST_MAT, unreal.Material,
                                     unreal.MaterialFactoryNew())
        if not mat:
            continue
        # 清空并重建表达式
        try:
            unreal.MaterialEditingLibrary.delete_all_material_expressions(mat)
        except Exception as e:
            log("  clear expressions: " + str(e))
        # BaseColor
        if "basecolor" in chans:
            tex_node = unreal.MaterialEditingLibrary.create_material_expression(
                mat, unreal.MaterialExpressionTextureSample, -500, -200)
            tex_node.set_editor_property("texture", chans["basecolor"])
            unreal.MaterialEditingLibrary.connect_material_property(
                tex_node, "RGB", unreal.MaterialProperty.MP_BASE_COLOR)
        # Normal (DirectX)
        if "normal_dx" in chans:
            tex_node = unreal.MaterialEditingLibrary.create_material_expression(
                mat, unreal.MaterialExpressionTextureSample, -500, 60)
            tex_node.set_editor_property("texture", chans["normal_dx"])
            unreal.MaterialEditingLibrary.connect_material_property(
                tex_node, "RGB", unreal.MaterialProperty.MP_NORMAL)
        # ARM: R=AO G=Roughness B=Metallic
        if "arm" in chans:
            tex_node = unreal.MaterialEditingLibrary.create_material_expression(
                mat, unreal.MaterialExpressionTextureSample, -500, 320)
            tex_node.set_editor_property("texture", chans["arm"])
            for pin, prop in (("R", unreal.MaterialProperty.MP_AMBIENT_OCCLUSION),
                              ("G", unreal.MaterialProperty.MP_ROUGHNESS),
                              ("B", unreal.MaterialProperty.MP_METALLIC)):
                unreal.MaterialEditingLibrary.connect_material_property(tex_node, pin, prop)
        # Lumen 兼容：Default Lit 着色模型参与 Lumen 全局光照与反射；
        # 单面材质保证 Lumen 法线/阴影正确（不要为 Lumen 强行开 Two Sided）。
        try:
            mat.set_editor_property("shading_model",
                                    unreal.MaterialShadingModel.MSM_DEFAULT_LIT)
        except Exception as e:
            log("  shading_model: " + str(e))
        try:
            mat.set_editor_property("two_sided", False)
        except Exception:
            pass
        unreal.MaterialEditingLibrary.recompile_material(mat)
        unreal.EditorAssetLibrary.save_loaded_asset(mat)
        log("material " + mat_name)


def enable_nanite(mesh):
    """给导入的 StaticMesh 开启 Nanite。

    Nanite 只支持 StaticMesh 资产；ISM/UISM 使用该网格时同样受益于 Nanite。
    引擎自带 BasicShapes/Cube（兜底网格）与运行时程序化网格不支持 Nanite。
    UE5.8: FMeshNaniteSettings 的启用字段在不同版本名为 enabled / bEnabled，
    这里逐个尝试以保证兼容；失败不影响导入（Nanite 是可选增强）。
    """
    if not mesh:
        return False
    try:
        settings = unreal.MeshNaniteSettings()
        ok = False
        for field in ("enabled", "b_enabled", "bEnabled"):
            try:
                settings.set_editor_property(field, True)
                ok = True
                break
            except Exception:
                continue
        if not ok:
            log("  nanite: no enabled field found on MeshNaniteSettings, skip")
            return False
        try:
            mesh.set_editor_property("nanite_settings", settings)
        except Exception:
            mesh.set_nanite_settings(settings)
        unreal.EditorAssetLibrary.save_loaded_asset(mesh)
        log("  nanite enabled: " + mesh.get_name())
        return True
    except Exception as e:
        log("  nanite failed on {}: {}".format(mesh.get_name(), e))
        return False


def import_meshes():
    ensure_folder(DEST_MESH)
    if not os.path.isdir(MESH_SRC):
        log("!! mesh source dir missing")
        return {}
    tasks = []
    for fname in sorted(os.listdir(MESH_SRC)):
        if not fname.lower().endswith(".obj"):
            continue
        task = unreal.AssetImportTask()
        task.filename = os.path.join(MESH_SRC, fname)
        task.destination_path = DEST_MESH
        task.automated = True
        task.replace_existing = True
        task.save = True
        task.factory = unreal.FbxFactory()
        tasks.append(task)
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks(tasks)
    meshes = {}
    for fname in sorted(os.listdir(MESH_SRC)):
        if not fname.lower().endswith(".obj"):
            continue
        name = os.path.splitext(fname)[0]
        obj = unreal.EditorAssetLibrary.load_asset(DEST_MESH + "/" + name)
        if obj:
            meshes[name] = obj
            log("mesh " + name)
            enable_nanite(obj)  # Nanite：导入即开启，ISM 拼搭时生效
    return meshes


def create_default_module(meshes, mat_assets):
    mod_path = "/Game/PlanForge/DA_PF_DefaultModule"
    mod = unreal.EditorAssetLibrary.load_asset(mod_path)
    if not mod:
        mod = unreal.AssetToolsHelpers.get_asset_tools().create_asset(
            "DA_PF_DefaultModule", "/Game/PlanForge",
            unreal.PlanForgeBuildingModule, unreal.PlanForgeBuildingModuleFactory())
    if not mod:
        log("!! cannot create module asset (is plugin loaded?)")
        return
    # Key -> (mesh 名, 材质 ID)
    mapping = {
        "Wall": ("SM_PF_Wall", "concrete_wall_001"),
        "Door": ("SM_PF_Door", "wood_plank_wall"),
        "Window": ("SM_PF_Window", "metal_plate"),
        "Column": ("SM_PF_Column", "concrete_wall_001"),
        "Sofa": ("SM_PF_Sofa", "wood_floor"),
        "Bed": ("SM_PF_Bed", "wood_floor"),
        "Table": ("SM_PF_Table", "wood_floor"),
    }
    entries = []
    for key, (mesh_name, mat_id) in mapping.items():
        e = unreal.PlanForgeModuleEntry()
        e.set_editor_property("key", unreal.Name(key))
        e.set_editor_property("display_name", mesh_name)
        if mesh_name in meshes:
            e.set_editor_property("static_mesh", meshes[mesh_name])
        # 材质资产本身（M_PF_<id>），由 create_materials 生成
        mat_asset = mat_assets.get(mat_id)
        if mat_asset:
            e.set_editor_property("material", mat_asset)
        e.set_editor_property("base_length", 1.0)
        # 先给 Cube 默认值；下方按 mesh_sizes.json 覆盖为网格真实尺寸
        e.set_editor_property("base_size", unreal.Vector(100, 100, 100))
        entries.append(e)
    mod.set_editor_property("entries", entries)

    # 用 C++ 新 API 自动登记全部网格（含 Stair/Ramp 等额外模块）
    try:
        n = mod.auto_register_meshes(list(meshes.values()), True)
        log("auto registered meshes: " + str(n))
    except Exception as e:
        log("auto_register_meshes not available: " + str(e))

    # 写入每个网格的真实基准尺寸 BaseSize，保证拼搭缩放正确。
    size_path = os.path.join(MESH_SRC, "mesh_sizes.json")
    sizes = {}
    if os.path.exists(size_path):
        with open(size_path, encoding="utf-8") as fp:
            sizes = json.load(fp)
    current = list(mod.get_editor_property("entries"))
    changed = 0
    for e in current:
        mesh = e.get_editor_property("static_mesh")
        if mesh:
            dims = sizes.get(mesh.get_name())
            if dims:
                e.set_editor_property("base_size", unreal.Vector(dims[0], dims[1], dims[2]))
                changed += 1
        else:
            # 未登记网格的条目保持 Cube 默认 100cm
            e.set_editor_property("base_size", unreal.Vector(100, 100, 100))
    mod.set_editor_property("entries", current)
    log("base sizes applied: " + str(changed))

    unreal.EditorAssetLibrary.save_loaded_asset(mod)
    log("default module asset saved: " + mod_path)


def main():
    log("=== import start ===")
    textures = import_textures()
    create_materials(textures)
    meshes = import_meshes()
    # 材质资产引用
    mat_assets = {}
    for mid in textures:
        mat_assets[mid] = unreal.EditorAssetLibrary.load_asset(DEST_MAT + "/M_PF_" + mid)
    create_default_module(meshes, mat_assets)
    log("=== import done ===")


if __name__ == "__main__":
    main()
