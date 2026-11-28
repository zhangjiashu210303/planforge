#!/usr/bin/env python3
"""从 Poly Haven 下载建筑常用 PBR 材质的 1K(1024px) 贴图。

用法: python3 Tools/download_polyhaven_1k.py
输出: Content/PlanForge/Textures/1k/<材质ID>/  (basecolor / normal_dx / arm)
同时生成 Content/PlanForge/Textures/1k/materials_manifest.json 供 UE 导入脚本使用。
"""
import json
import os
import subprocess

API = "https://api.polyhaven.com/files/{}"
OUT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                   "Content", "PlanForge", "Textures", "1k")

# 建筑可视化常用材质：墙/地/木/石/金属/屋顶
MATERIALS = [
    "concrete_wall_001",     # 混凝土墙
    "brick_wall_001",        # 砖墙
    "beige_wall_001",        # 米色抹灰墙
    "painted_plaster_wall",  # 涂料墙
    "grey_plaster",          # 灰泥
    "concrete_floor_01",     # 混凝土地面
    "wood_floor",            # 木地板
    "wood_plank_wall",       # 木墙板
    "marble_01",             # 大理石
    "clay_roof_tiles",       # 黏土屋顶瓦
    "metal_plate",           # 金属板
    "anti_skid_tiles",       # 防滑地砖
]

# Poly Haven 通道 -> 本地语义名
CHANNELS = {
    "Diffuse": "basecolor",
    "nor_dx": "normal_dx",   # UE 使用 DirectX 法线
    "arm":     "arm",        # R=AO G=Roughness B=Metalness
}


def fetch(url, dest):
    os.makedirs(os.path.dirname(dest), exist_ok=True)
    subprocess.run(["curl", "-ksSL", "--max-time", "90", "-o", dest, url],
                   check=True)
    return os.path.getsize(dest)


def main():
    os.makedirs(OUT, exist_ok=True)
    manifest = []
    for mid in MATERIALS:
        print("==>", mid, flush=True)
        try:
            raw = subprocess.run(["curl", "-ksSL", "--max-time", "60", API.format(mid)],
                                 check=True, capture_output=True).stdout
            files = json.loads(raw.decode("utf-8"))
        except Exception as e:
            print("  files API failed:", e, flush=True)
            continue
        entry = {"id": mid, "textures": {}}
        for ch, semantic in CHANNELS.items():
            node = files.get(ch, {}).get("1k", {}).get("jpg")
            if not node:
                print("  missing channel:", ch, flush=True)
                continue
            url = node["url"]
            fname = "{}_{}_1k.jpg".format(mid, semantic)
            dest = os.path.join(OUT, mid, fname)
            try:
                n = fetch(url, dest)
                entry["textures"][semantic] = fname
                print("   {} -> {} ({} KB)".format(ch, fname, n // 1024), flush=True)
            except Exception as e:
                print("   download failed", ch, e, flush=True)
        manifest.append(entry)
    with open(os.path.join(OUT, "materials_manifest.json"), "w", encoding="utf-8") as f:
        json.dump(manifest, f, indent=2, ensure_ascii=False)
    print("DONE:", len(manifest), "materials ->", OUT)


if __name__ == "__main__":
    main()
