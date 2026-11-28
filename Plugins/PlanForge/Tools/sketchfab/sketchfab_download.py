#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Sketchfab 模型搜索与下载工具（PlanForge 建筑素材）。

重要前提：Sketchfab 下载模型文件必须使用 OAuth access token，且模型须为
可下载且你接受其授权条款。本脚本只处理 CC0（公有领域）/ CC-BY 等可下载模型。
token 从环境变量 SKETCHFAB_TOKEN 读取，绝不写入代码或仓库。

用法：
  # 设置 token（OAuth access token 或 api token）
  export SKETCHFAB_TOKEN=xxxx

  # 1) 搜索候选模型（无需 token），输出 JSON 清单
  python3 sketchfab_download.py search --query "brick wall" --out candidates.json

  # 2) 下载指定 UID 的模型（需要 token），解压 glTF 到目标目录
  python3 sketchfab_download.py download --uid <UID> --out <目录>

  # 3) 批量下载清单里的前 N 个（需要 token）
  python3 sketchfab_download.py bulk --in candidates.json --limit 5 --out <目录>
"""
import argparse
import json
import os
import subprocess
import sys
import zipfile

API = "https://api.sketchfab.com/v3"


def curl_json(url, token=None, timeout=90):
    cmd = ["curl", "-ksSL", "--max-time", str(timeout)]
    if token:
        cmd += ["-H", "Authorization: Bearer " + token]
    cmd.append(url)
    raw = subprocess.run(cmd, check=True, capture_output=True).stdout
    return json.loads(raw.decode("utf-8"))


def cmd_search(args):
    params = ["type=models", "downloadable=true", "count=24"]
    if args.license:
        params.append("licenses=" + args.license)
    if args.query:
        import urllib.parse
        params.append("q=" + urllib.parse.quote(args.query))
    url = API + "/search?" + "&".join(params)
    data = curl_json(url)
    results = []
    for r in data.get("results", []):
        lic = r.get("license") or {}
        results.append({
            "uid": r.get("uid"),
            "name": r.get("name"),
            "license": lic.get("label") if isinstance(lic, dict) else lic,
            "downloadable": r.get("isDownloadable"),
            "faceCount": r.get("faceCount"),
            "categories": [c.get("slug") for c in r.get("categories", []) if isinstance(c, dict)],
            "url": "https://sketchfab.com/3d-models/" + (r.get("slug") or "") + "-" + (r.get("uid") or ""),
        })
    with open(args.out, "w", encoding="utf-8") as fp:
        json.dump(results, fp, indent=2, ensure_ascii=False)
    print("found", len(results), "->", args.out)
    for r in results[:12]:
        print(" ", r["uid"], "|", (r["name"] or "")[:44], "|", r["license"], "| faces", r["faceCount"])


def get_token():
    token = os.environ.get("SKETCHFAB_TOKEN", "").strip()
    if not token:
        print("!! 缺少 SKETCHFAB_TOKEN 环境变量。Sketchfab 下载必须 OAuth token。", file=sys.stderr)
        print("   获取：Sketchfab 账户 -> Settings -> Developer -> Tokens", file=sys.stderr)
        sys.exit(3)
    return token


def download_one(uid, out_dir, token):
    os.makedirs(out_dir, exist_ok=True)
    meta = curl_json(API + "/models/" + uid + "/download", token=token)
    fmt = None
    url = None
    # 优先 glb（单文件），否则 gltf（zip 包）
    if meta.get("glb") and meta["glb"].get("url"):
        fmt, url = "glb", meta["glb"]["url"]
    elif meta.get("gltf") and meta["gltf"].get("url"):
        fmt, url = "gltf", meta["gltf"]["url"]
    if not url:
        print("!! 无可用下载地址：", uid, meta)
        return False
    ext = ".glb" if fmt == "glb" else ".zip"
    dest = os.path.join(out_dir, uid + ext)
    print("  download", fmt, "->", dest)
    subprocess.run(["curl", "-ksSL", "--max-time", "300", "-o", dest, url], check=True)
    if fmt == "gltf":
        try:
            with zipfile.ZipFile(dest) as zf:
                zf.extractall(os.path.join(out_dir, uid))
            print("  extracted ->", os.path.join(out_dir, uid))
        except zipfile.BadZipFile:
            print("!! 解压失败（非 zip）:", dest)
            return False
    # 保存元数据
    with open(os.path.join(out_dir, uid + "_meta.json"), "w", encoding="utf-8") as fp:
        json.dump({"uid": uid, "format": fmt, "source": "sketchfab"}, fp, indent=2)
    return True


def cmd_download(args):
    token = get_token()
    ok = download_one(args.uid, args.out, token)
    sys.exit(0 if ok else 1)


def cmd_bulk(args):
    token = get_token()
    with open(args.infile, encoding="utf-8") as fp:
        items = json.load(fp)
    ok = 0
    for it in items[:args.limit]:
        uid = it.get("uid") if isinstance(it, dict) else it
        if not uid:
            continue
        print("==", uid)
        try:
            if download_one(uid, args.out, token):
                ok += 1
        except Exception as e:
            print("  failed:", e)
    print("downloaded", ok, "models")


def main():
    p = argparse.ArgumentParser(description="Sketchfab 模型搜索/下载工具")
    sub = p.add_subparsers(dest="cmd")

    s = sub.add_parser("search", help="搜索可下载模型")
    s.add_argument("--query", default="")
    s.add_argument("--license", default="cc0", help="cc0 / cc-by / by 等；空字符串表示不限")
    s.add_argument("--out", default="candidates.json")
    s.set_defaults(func=cmd_search)

    d = sub.add_parser("download", help="下载单个模型")
    d.add_argument("--uid", required=True)
    d.add_argument("--out", required=True)
    d.set_defaults(func=cmd_download)

    b = sub.add_parser("bulk", help="批量下载")
    b.add_argument("--in", dest="infile", required=True)
    b.add_argument("--limit", type=int, default=5)
    b.add_argument("--out", required=True)
    b.set_defaults(func=cmd_bulk)

    args = p.parse_args()
    if not hasattr(args, "func"):
        p.print_help()
        return
    args.func(args)


if __name__ == "__main__":
    main()
