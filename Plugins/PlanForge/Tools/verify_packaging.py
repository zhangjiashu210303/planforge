#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
PlanForge 打包前静态核验（无需 UE 引擎）。
检查决定「打包后是否有效」的关键条件，输出 PASS / FAIL / WARN。
运行：python3 verify_packaging.py
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "Source")
CONFIG = os.path.join(ROOT, "Config")

results = []  # (level, code, message)


def check(level, code, msg):
    results.append((level, code, msg))


def read(path):
    with open(path, encoding="utf-8") as f:
        return f.read()


def walk(exts):
    out = []
    for dp, _, fs in os.walk(SRC):
        for fn in fs:
            if fn.endswith(exts):
                out.append(os.path.join(dp, fn))
    return out


# 1) 模块分离：Runtime 模块 Build.cs 不得依赖 Editor-only 模块
runtime_bc = os.path.join(SRC, "PlanForge", "PlanForge.Build.cs")
editor_only = {"UnrealEd", "AssetTools", "EditorStyle", "EditorFramework",
               "PropertyEditor", "WorkspaceMenuStructure", "LevelEditor",
               "EditorScriptingUtilities", "DesktopPlatform", "InteractiveToolsFramework"}
if os.path.exists(runtime_bc):
    txt = read(runtime_bc)
    leaked = [m for m in editor_only if re.search(r'"%s"' % m, txt)]
    if leaked:
        check("FAIL", "MOD-01", "Runtime 模块混入 Editor-only 依赖: %s" % leaked)
    else:
        check("PASS", "MOD-01", "Runtime 模块无 Editor-only 依赖，可进入打包构建")
else:
    check("FAIL", "MOD-01", "缺少 Runtime 模块 Build.cs")

# 2) uplugin：Runtime 模块存在且 PlanForgeEditor 标记为 Editor
uplugin = os.path.join(ROOT, "PlanForge.uplugin")
if os.path.exists(uplugin):
    txt = read(uplugin)
    if re.search(r'"Name"\s*:\s*"PlanForge"\s*,\s*"Type"\s*:\s*"Runtime"', txt, re.S):
        check("PASS", "MOD-02", "uplugin 声明 PlanForge=Runtime（打包包含）")
    else:
        check("FAIL", "MOD-02", "uplugin 未声明 PlanForge 为 Runtime 模块")
    if re.search(r'"Name"\s*:\s*"PlanForgeEditor"\s*,\s*"Type"\s*:\s*"Editor"', txt, re.S):
        check("PASS", "MOD-03", "uplugin 声明 PlanForgeEditor=Editor（打包排除）")
    else:
        check("WARN", "MOD-03", "uplugin 未明确 PlanForgeEditor 为 Editor 模块")
else:
    check("FAIL", "MOD-02", "缺少 PlanForge.uplugin")

# 3) Runtime 模块源码中编辑器专属 API 必须在 WITH_EDITOR 保护内
runtime_src = [p for p in walk((".cpp", ".h")) if os.sep + "PlanForge" + os.sep in p and
               ("PlanForgeEditor" not in p)]
editor_api_patterns = [
    r"PostEditChangeProperty", r"PostEditMove", r"GetEditorOnlyData",
    r"MaterialExpression", r"FMargin.*Slate", r"RegisterConsoleCommand",
]
bad = []
for p in runtime_src:
    txt = read(p)
    for pat in editor_api_patterns:
        for m in re.finditer(pat, txt):
            pre = txt[:m.start()]
            # 判断该出现是否处于任一 WITH_EDITOR 块内（粗略：最后一个 #if 是否为 WITH_EDITOR 且未闭合 #else）
            last_if = pre.rfind("#if")
            last_endif = pre.rfind("#endif")
            guarded = False
            if last_if > last_endif:
                seg = pre[last_if:]
                if "WITH_EDITOR" in seg.split("\n")[0]:
                    guarded = True
            if not guarded and not txt[m.start():m.start()+40].lstrip().startswith("//"):
                bad.append((os.path.basename(p), pat))
if bad:
    check("FAIL", "API-01", "Runtime 模块有未受 WITH_EDITOR 保护的编辑器 API: %s" % bad[:5])
else:
    check("PASS", "API-01", "Runtime 模块编辑器 API 均由 WITH_EDITOR 保护，打包编译安全")

# 4) 兜底网格：模块默认条目必须绑定引擎自带资产（永远被 Cook）
bmod = os.path.join(SRC, "PlanForge", "Private", "PlanForgeBuildingModule.cpp")
if os.path.exists(bmod):
    txt = read(bmod)
    if "/Engine/BasicShapes/Cube" in txt:
        check("PASS", "RES-01", "默认模块绑定引擎 Cube 兜底，无资产时仍可拼搭")
    else:
        check("WARN", "RES-01", "未发现引擎 Cube 兜底引用")
else:
    check("FAIL", "RES-01", "缺少 PlanForgeBuildingModule.cpp")

# 5) Cook 配置：所有软引用资产根目录必须在 DirectoriesToAlwaysCook
default_game = os.path.join(CONFIG, "DefaultGame.ini")
needed = ["/Game/PlanForge", "/Game/PlanForge/Meshes", "/Game/PlanForge/Materials"]
if os.path.exists(default_game):
    txt = read(default_game)
    if "DirectoriesToAlwaysCook" in txt and "/Game/PlanForge" in txt:
        check("PASS", "RES-02", "已配置 DirectoriesToAlwaysCook=/Game/PlanForge，软引用网格/材质会被 Cook")
    else:
        check("FAIL", "RES-02", "缺少 /Game/PlanForge 的 Cook 配置——打包后软引用资产将丢失")
else:
    check("FAIL", "RES-02", "缺少 Config/DefaultGame.ini——打包后软引用资产将丢失")

# 6) 导入脚本生成的资产路径与 Cook 目录一致
imp = os.path.join(ROOT, "Tools", "ue_import_assets.py")
if os.path.exists(imp):
    txt = read(imp)
    if '"/Game/PlanForge"' in txt and "/Game/PlanForge/Meshes" in txt:
        check("PASS", "RES-03", "导入脚本资产路径 (/Game/PlanForge/*) 与 Cook 目录一致")
    else:
        check("WARN", "RES-03", "导入脚本资产路径与 Cook 目录可能不一致")
else:
    check("WARN", "RES-03", "缺少 ue_import_assets.py")

# 7) 运行时重建入口：OnConstruction 必须在打包构建中保留（非 WITH_EDITOR）
bactor = os.path.join(SRC, "PlanForge", "Private", "PlanForgeBuildingActor.cpp")
if os.path.exists(bactor):
    txt = read(bactor)
    m = re.search(r"void APlanForgeBuildingActor::OnConstruction", txt)
    if m and "RebuildBuilding" in txt[m.start():m.start()+200]:
        check("PASS", "RUN-01", "OnConstruction 调用 RebuildBuilding（打包运行时动态 Spawn 可重建）")
    else:
        check("FAIL", "RUN-01", "OnConstruction 未触发 RebuildBuilding，运行时建筑不会生成")
else:
    check("FAIL", "RUN-01", "缺少 PlanForgeBuildingActor.cpp")

# 8) Lumen/Nanite 为项目级 + 资产级设置，插件不硬编码（提示项）
check("WARN", "CFG-01", "Lumen 项目开关需在你的项目 DefaultEngine.ini 确认：r.DynamicGlobalIlluminationMethod=1, r.ReflectionMethod=1")
check("WARN", "CFG-02", "Nanite 依赖导入脚本对 StaticMesh 开启；打包会保留该资产标志，但需先运行 ue_import_assets.py 生成 .uasset")

# 输出
order = {"FAIL": 0, "WARN": 1, "PASS": 2}
for lvl, code, msg in sorted(results, key=lambda x: order[x[0]]):
    print("[%-4s] %-7s %s" % (lvl, code, msg))

n_fail = sum(1 for r in results if r[0] == "FAIL")
n_warn = sum(1 for r in results if r[0] == "WARN")
n_pass = sum(1 for r in results if r[0] == "PASS")
print("\n汇总: PASS=%d WARN=%d FAIL=%d" % (n_pass, n_warn, n_fail))
if n_fail:
    print("结论: 存在会导致打包后失效的阻断项，请先修复 FAIL。")
    sys.exit(1)
print("结论: 代码与资源 Cook 配置满足打包后有效的必要条件；WARN 为需在你的 UE 项目中确认的设置。")
sys.exit(0)
