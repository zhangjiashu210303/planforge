#!/usr/bin/env python3
"""第三批：再下载 28 种建筑材质 2K 贴图，使 PlanForge 材质总数达到约 50 种。

- 下载到 Content/PlanForge/Textures/2k/<材质ID>/
- 已存在的文件会跳过，可安全重跑（防中断）
- 完成后把 2k/materials_manifest.json 合并为「本批 + 前一批 10 种」的总清单
"""
import json
import os
import subprocess

API = "https://api.polyhaven.com/files/{}"
BASE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                    "Content", "PlanForge", "Textures")
OUT = os.path.join(BASE, "2k")
RES = "2k"

# 前一批 10 种（用于合并 manifest，避免重复下载）
PREVIOUS = [
    "large_sandstone_blocks", "granite_tile", "dirty_carpet", "cobblestone_01",
    "terrazzo_tiles", "plywood", "asphalt_01", "ceramic_roof_01",
    "marble_mosaic_tiles", "red_sandstone_wall",
]
# 1k 批次（不重复）
EXIST_1K = [
    "concrete_wall_001", "brick_wall_001", "beige_wall_001", "painted_plaster_wall",
    "grey_plaster", "concrete_floor_01", "wood_floor", "wood_plank_wall",
    "marble_01", "clay_roof_tiles", "metal_plate", "anti_skid_tiles",
]

# 精选 28 种建筑相关材质（覆盖砖墙/砂岩/花岗岩/鹅卵石/沥青混凝土/屋顶/灰泥/木）
CURATED = [
    "brick_wall_02", "brick_wall_04", "brick_wall_06", "brown_brick_02", "castle_brick_01",
    "old_sandstone_02", "sandstone_blocks_04", "mossy_sandstone", "red_sandstone_tiles",
    "red_sandstone_pavement",
    "granite_tile_02", "granite_tile_03", "granite_wall",
    "cobblestone_02", "cobblestone_03", "cobblestone_floor_001", "brick_floor", "brick_floor_02",
    "asphalt_02", "asphalt_floor", "brushed_concrete", "anti_slip_concrete",
    "clay_roof_tiles_02", "clay_roof_tiles_03",
    "clay_plaster", "blue_plaster_wall", "black_painted_planks", "blue_painted_planks",
]

CHANNELS = {
    "Diffuse": "basecolor",
    "nor_dx":  "normal_dx",
    "arm":     "arm",
}
EXCLUDE = set(PREVIOUS + EXIST_1K)


def fetch(url, dest):
    os.makedirs(os.path.dirname(dest), exist_ok=True)
    if os.path.exists(dest) and os.path.getsize(dest) > 2048:
        return os.path.getsize(dest)  # 断点续跑：已存在则跳过
    subprocess.run(["curl", "-ksSL", "--max-time", "120", "-o", dest, url], check=True)
    return os.path.getsize(dest)


def load_catalog():
    path = "/tmp/ph_textures.json"
    if not os.path.exists(path):
        subprocess.run(["curl", "-ksSL", "--max-time", "60",
                        "https://api.polyhaven.com/assets?t=textures", "-o", path], check=True)
    return json.load(open(path, encoding="utf-8"))


def main():
    os.makedirs(OUT, exist_ok=True)
    catalog = load_catalog()

    picks = [m for m in CURATED if m in catalog and m not in EXCLUDE]
    # 不足 28 则用建筑关键词补足
    if len(picks) < 28:
        kw = ["brick", "concrete", "plaster", "stone", "tile", "wood", "roof",
              "marble", "granite", "cobble", "asphalt", "ceramic"]
        for k in catalog:
            if k in EXCLUDE or k in picks:
                continue
            if any(x in k for x in kw):
                picks.append(k)
            if len(picks) >= 28:
                break
    picks = picks[:28]
    print("挑选 {} 种:".format(len(picks)), picks, flush=True)

    new_entries = []
    for mid in picks:
        print("==>", mid, flush=True)
        try:
            raw = subprocess.run(["curl", "-ksSL", "--max-time", "60", API.format(mid)],
                                 check=True, capture_output=True).stdout
            files = json.loads(raw.decode("utf-8"))
        except Exception as e:
            print("  files API failed:", e, flush=True)
            continue
        entry = {"id": mid, "textures": {}, "resolution": RES}
        for ch, semantic in CHANNELS.items():
            node = files.get(ch, {}).get(RES, {}).get("jpg")
            if not node:
                print("  missing channel:", ch, flush=True)
                continue
            fname = "{}_{}_{}.jpg".format(mid, semantic, RES)
            try:
                n = fetch(node["url"], os.path.join(OUT, mid, fname))
                entry["textures"][semantic] = fname
                print("   {} -> {} ({} KB)".format(ch, fname, n // 1024), flush=True)
            except Exception as e:
                print("   download failed", ch, e, flush=True)
        if entry["textures"]:
            new_entries.append(entry)

    # 合并 manifest：前一批 10 种（若磁盘已有）+ 本批
    manifest_path = os.path.join(OUT, "materials_manifest.json")
    merged = {}
    if os.path.exists(manifest_path):
        try:
            for e in json.load(open(manifest_path, encoding="utf-8")):
                merged[e["id"]] = e
        except Exception:
            pass
    for e in new_entries:
        merged[e["id"]] = e
    with open(manifest_path, "w", encoding="utf-8") as f:
        json.dump(list(merged.values()), f, indent=2, ensure_ascii=False)

    print("DONE: 新增 {} 种, 2K manifest 合计 {} 种".format(len(new_entries), len(merged)), flush=True)


if __name__ == "__main__":
    main()
