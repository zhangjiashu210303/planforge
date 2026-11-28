#!/usr/bin/env python3
"""第二来源：从 GitHub CC0 仓库 kayquer/kit-cidade-lowpoly 下载免费低模建筑 GLB。

- 协议 CC0-1.0（公有领域，可商用）
- 模型为单文件 .glb（贴图内嵌），UE glTF Importer 可直接导入
- 挑选建筑相关类别：residencial/comercial/mobiliario/ruas/publicos/industrial/terreno

用法: python3 Tools/download_cc0_github_models.py
已下载文件会跳过，可安全重跑。
"""
import json
import os
import subprocess

API = "https://api.github.com/repos/kayquer/kit-cidade-lowpoly/contents/models/{}"
RAW = "https://raw.githubusercontent.com/kayquer/kit-cidade-lowpoly/main/models/{}/{}"
CATALOG = "https://raw.githubusercontent.com/kayquer/kit-cidade-lowpoly/main/models/catalogo.json"
BASE = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                    "Content", "PlanForge", "Meshes", "CC0GitHub")
# 建筑可视化相关类别；每类最多取 N 个，控制总量
CATEGORY_LIMIT = {
    "residencial": 5,   # 住宅（全部）
    "comercial": 8,     # 商业建筑（全部）
    "mobiliario": 12,   # 家具
    "ruas": 8,          # 街道设施
    "publicos": 8,      # 公共设施
    "industrial": 4,    # 工业
    "terreno": 4,       # 地形
}


def curl_json(url):
    raw = subprocess.run(["curl", "-ksSL", "--max-time", "60",
                          "-H", "Accept: application/vnd.github+json",
                          "-H", "User-Agent: PlanForge", url],
                         check=True, capture_output=True).stdout
    return json.loads(raw.decode("utf-8"))


def fetch(url, dest):
    os.makedirs(os.path.dirname(dest), exist_ok=True)
    if os.path.exists(dest) and os.path.getsize(dest) > 1024:
        return os.path.getsize(dest)
    subprocess.run(["curl", "-ksSL", "--max-time", "120", "-o", dest, url], check=True)
    return os.path.getsize(dest)


def main():
    os.makedirs(BASE, exist_ok=True)
    # 目录清单（含描述，挑建筑相关）
    try:
        catalog = curl_json(CATALOG)
    except Exception as e:
        print("catalog failed:", e, flush=True)
        catalog = {}

    manifest = []
    for cat, limit in CATEGORY_LIMIT.items():
        print("=== 类别", cat, "===", flush=True)
        try:
            entries = curl_json(API.format(cat))
        except Exception as e:
            print("  dir failed:", e, flush=True)
            continue
        glbs = [e for e in entries if e.get("name", "").lower().endswith(".glb")]
        # 优先取目录清单里 tris 适中的（避免过大），按名字排序取前 limit
        glbs.sort(key=lambda e: e["name"])
        for e in glbs[:limit]:
            name = e["name"]
            mid = os.path.splitext(name)[0]
            url = RAW.format(cat, name)
            dest = os.path.join(BASE, cat, name)
            try:
                n = fetch(url, dest)
                info = catalog.get("{}/{}".format(cat, mid), {})
                manifest.append({"id": "{}/{}".format(cat, mid), "file": "{}/{}".format(cat, name),
                                 "size_kb": round(n / 1024, 1), "tris": info.get("tris"),
                                 "desc": (info.get("descricao") or "")[:120],
                                 "license": "CC0-1.0",
                                 "source": "github:kayquer/kit-cidade-lowpoly"})
                print("   {} ({} KB)".format(name, n // 1024), flush=True)
            except Exception as ex:
                print("   download failed", name, ex, flush=True)

    with open(os.path.join(BASE, "models_manifest.json"), "w", encoding="utf-8") as f:
        json.dump(manifest, f, indent=2, ensure_ascii=False)
    print("DONE:", len(manifest), "GLB models ->", BASE, flush=True)


if __name__ == "__main__":
    main()
