#!/usr/bin/env python3
"""从 Poly Haven 下载第二批建筑 PBR 材质的 2K(2048px) 贴图。

与 download_polyhaven_1k.py 互补：本脚本下载 10 种新材质到
Content/PlanForge/Textures/2k/<材质ID>/  (basecolor / normal_dx / arm)，
同时生成 Content/PlanForge/Textures/2k/materials_manifest.json。

用法: python3 Tools/download_polyhaven_2k.py
"""
import json
import os
import subprocess

API = "https://api.polyhaven.com/files/{}"
OUT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                   "Content", "PlanForge", "Textures", "2k")
RES = "2k"

# 第二批：与 1k 的 12 种不重复，覆盖砂岩/花岗岩/地毯/鹅卵石/水磨石/胶合板/沥青/陶瓷瓦/马赛克/红砂岩
MATERIALS = [
    "large_sandstone_blocks",  # 大块砂岩墙
    "granite_tile",            # 花岗岩地砖
    "dirty_carpet",            # 旧地毯
    "cobblestone_01",          # 鹅卵石
    "terrazzo_tiles",          # 水磨石地砖
    "plywood",                 # 胶合板
    "asphalt_01",              # 沥青
    "ceramic_roof_01",         # 陶瓷屋顶瓦
    "marble_mosaic_tiles",     # 大理石马赛克
    "red_sandstone_wall",      # 红砂岩墙
]

# Poly Haven 通道 -> 本地语义名（与 1k 脚本一致）
CHANNELS = {
    "Diffuse": "basecolor",
    "nor_dx":  "normal_dx",   # UE 使用 DirectX 法线
    "arm":     "arm",         # R=AO G=Roughness B=Metalness
}


def fetch(url, dest):
    os.makedirs(os.path.dirname(dest), exist_ok=True)
    subprocess.run(["curl", "-ksSL", "--max-time", "120", "-o", dest, url],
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
        entry = {"id": mid, "textures": {}, "resolution": RES}
        for ch, semantic in CHANNELS.items():
            node = files.get(ch, {}).get(RES, {}).get("jpg")
            if not node:
                print("  missing channel:", ch, flush=True)
                continue
            fname = "{}_{}_{}.jpg".format(mid, semantic, RES)
            dest = os.path.join(OUT, mid, fname)
            try:
                n = fetch(node["url"], dest)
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
