#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""批量给 /Game/PlanForge 下所有 StaticMesh 开启 Nanite（在 UE5.8 编辑器 Python 控制台执行）。

用途：
  - ue_import_assets.py 已对 9 个 OBJ 网格开 Nanite；
  - 但 glTF/GLB 模型（PolyHaven / CC0GitHub）是你用 glTF Importer 单独导入的，
    本脚本把这些后导入的网格也统一开启 Nanite。
  - 可重复运行，已开启的会跳过。

Nanite 说明：
  - 只支持 StaticMesh 资产；ISM/UISM 使用这些网格时同样受益。
  - 引擎自带 BasicShapes/Cube（兜底网格）不在此列，也不支持 Nanite。
  - Lumen 是项目级全局光照，与 Nanite 独立；不需要烘焙光照贴图。

用法: py "<插件路径>/Tools/ue_enable_nanite_all.py"
"""
import unreal

ROOT = "/Game/PlanForge/Meshes"


def log(msg):
    unreal.log("[PlanForge Nanite] " + str(msg))


def set_nanite(mesh, enabled=True):
    try:
        settings = mesh.get_editor_property("nanite_settings")
    except Exception:
        try:
            settings = unreal.MeshNaniteSettings()
        except Exception as e:
            log("MeshNaniteSettings unavailable: " + str(e))
            return False
    ok = False
    for field in ("enabled", "b_enabled", "bEnabled"):
        try:
            settings.set_editor_property(field, enabled)
            ok = True
            break
        except Exception:
            continue
    if not ok:
        return False
    try:
        mesh.set_editor_property("nanite_settings", settings)
    except Exception:
        mesh.set_nanite_settings(settings)
    return True


def main():
    assets = unreal.EditorAssetLibrary.list_assets(ROOT, recursive=True, include_folder=False)
    meshes = []
    for path in assets:
        obj = unreal.EditorAssetLibrary.load_asset(path)
        if isinstance(obj, unreal.StaticMesh):
            meshes.append(obj)
    log("found {} static meshes under {}".format(len(meshes), ROOT))
    changed = 0
    for mesh in meshes:
        try:
            already = mesh.get_editor_property("nanite_settings").get_editor_property("enabled")
        except Exception:
            already = False
        if already:
            continue
        if set_nanite(mesh, True):
            unreal.EditorAssetLibrary.save_loaded_asset(mesh)
            changed += 1
            log("enabled: " + mesh.get_name())
    log("DONE: {} meshes enabled for Nanite".format(changed))


if __name__ == "__main__":
    main()
