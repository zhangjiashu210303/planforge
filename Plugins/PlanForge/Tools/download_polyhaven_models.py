#!/usr/bin/env python3
"""从 Poly Haven 下载 CC0 免费 3D 模型（glTF 1K，无需 token），用于 PlanForge 建筑模块。

每个模型下载为完整 glTF 包：
  Content/PlanForge/Meshes/PolyHaven/<ModelID>/<ModelID>_1k.gltf
                                          <ModelID>.bin
                                          textures/*.jpg
UE 中用 Epic glTF Importer 导入 <ModelID>_1k.gltf 即得 StaticMesh + 材质。

用法:
  python3 Tools/download_polyhaven_models.py            # 下载精选清单
  python3 Tools/download_polyhaven_models.py --all      # 下载全部建筑/家具类（数量大）
已下载文件会跳过，可安全重跑（防中断）。
"""
import json
import os
import subprocess
import sys

API_FILES = "https://api.polyhaven.com/files/{}"
CATALOG = "/tmp/ph_models.json"
BASE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                    "Content", "PlanForge", "Meshes", "PolyHaven")
RES = "1k"  # 模型贴图用 1K，体积可控；gLTF 几何与分辨率无关

# 精选建筑/家具模块（沙发/椅/桌/床/柜/灯/结构），覆盖室内常见物件
CURATED = [
    "Sofa_01", "ArmChair_01", "WoodenChair_01", "dining_chair_02",
    "WoodenTable_01", "dining_table", "CoffeeTable_01", "ClassicConsole_01",
    "GothicBed_01", "Shelf_01", "drawer_cabinet", "chinese_cabinet",
    "concrete_road_barrier", "fire_hydrant", "gate_latch_01",
    "Chandelier_01", "desk_lamp_arm_01", "hanging_industrial_lamp",
    "school_desk_01" if False else "SchoolDesk_01", "Ottoman_01",
]
CATEGORIES = {"furniture", "seating", "table", "structures", "buildings", "shelves", "office", "lighting"}


def fetch(url, dest):
    os.makedirs(os.path.dirname(dest), exist_ok=True)
    if os.path.exists(dest) and os.path.getsize(dest) > 64:
        return os.path.getsize(dest)
    subprocess.run(["curl", "-ksSL", "--max-time", "180", "-o", dest, url], check=True)
    return os.path.getsize(dest)


def load_catalog():
    if not os.path.exists(CATALOG):
        subprocess.run(["curl", "-ksSL", "--max-time", "60",
                        "https://api.polyhaven.com/assets?t=models", "-o", CATALOG], check=True)
    return json.load(open(CATALOG, encoding="utf-8"))


def download_model(mid):
    print("==>", mid, flush=True)
    try:
        raw = subprocess.run(["curl", "-ksSL", "--max-time", "60", API_FILES.format(mid)],
                             check=True, capture_output=True).stdout
        files = json.loads(raw.decode("utf-8"))
    except Exception as e:
        print("  files API failed:", e, flush=True)
        return 0
    gltf = files.get("gltf", {}).get(RES, {}).get("gltf")
    if not gltf:
        print("  no gltf for", RES, flush=True)
        return 0
    dest_dir = os.path.join(BASE, mid)
    count = 0
    # 主 .gltf
    try:
        n = fetch(gltf["url"], os.path.join(dest_dir, os.path.basename(gltf["url"])))
        count += 1
    except Exception as e:
        print("  gltf main failed:", e, flush=True)
    # include: .bin + textures
    for rel, meta in (gltf.get("include") or {}).items():
        try:
            n = fetch(meta["url"], os.path.join(dest_dir, rel))
            count += 1
        except Exception as e:
            print("  include failed", rel, e, flush=True)
    total = sum(os.path.getsize(os.path.join(r, f)) for r, _, fs in os.walk(dest_dir) for f in fs)
    print("   {} files, {} KB".format(count, total // 1024), flush=True)
    return count


def main():
    os.makedirs(BASE, exist_ok=True)
    catalog = load_catalog()
    if "--all" in sys.argv:
        ids = [k for k, v in catalog.items() if CATEGORIES & set(v.get("categories", []))]
        print("全部建筑/家具模型:", len(ids), flush=True)
    else:
        ids = [m for m in CURATED if m in catalog]
        print("精选模型:", len(ids), flush=True)

    manifest = []
    for mid in ids:
        n = download_model(mid)
        manifest.append({"id": mid, "name": catalog.get(mid, {}).get("name", mid), "files": n,
                         "import_path": "Content/PlanForge/Meshes/PolyHaven/{}/{}_1k.gltf".format(mid, mid)})
    with open(os.path.join(BASE, "models_manifest.json"), "w", encoding="utf-8") as f:
        json.dump(manifest, f, indent=2, ensure_ascii=False)
    print("DONE:", len(manifest), "models ->", BASE, flush=True)


if __name__ == "__main__":
    main()
