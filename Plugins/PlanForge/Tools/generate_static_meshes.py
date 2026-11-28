#!/usr/bin/env python3
"""生成 PlanForge 建筑模块的静态网格体源文件（OBJ, Z-up, 米制->厘米）。

所有网格以 100cm 为基准长度，与 APlanForgeBuildingActor 的缩放公式兼容
（墙 Scale=Length/100，家具 Scale=W/100 等）。

输出: Content/PlanForge/Meshes/Source/SM_PF_*.obj
"""
import os

OUT = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                   "Content", "PlanForge", "Meshes", "Source")


# 生成时记录每个网格的包围盒尺寸（厘米），供 UE 导入脚本写入 BaseSize。
MESH_SIZES = {}


class Mesh:
    def __init__(self):
        self.v = []   # 顶点
        self.f = []   # 面 (顶点索引三元组)
        self.vn = []  # 面法线

    def box(self, x0, y0, z0, x1, y1, z1):
        verts = [
            (x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0),
            (x0, y0, z1), (x1, y0, z1), (x1, y1, z1), (x0, y1, z1),
        ]
        base = len(self.v)
        self.v.extend(verts)
        faces = [
            (0, 3, 2, 1),  # bottom  -Z
            (4, 5, 6, 7),  # top     +Z
            (0, 1, 5, 4),  # front   -Y
            (1, 2, 6, 5),  # right   +X
            (2, 3, 7, 6),  # back    +Y
            (3, 0, 4, 7),  # left    -X
        ]
        for f in faces:
            self.f.append(tuple(base + i for i in f))

    def wedge(self, x0, y0, z0, x1, y1, zlow, zhigh):
        """斜坡：沿 +X 从 zlow 升到 zhigh。"""
        verts = [
            (x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0),
            (x0, y0, zlow), (x1, y0, zhigh), (x1, y1, zhigh), (x0, y1, zlow),
        ]
        base = len(self.v)
        self.v.extend(verts)
        faces = [
            (0, 3, 2, 1),
            (0, 1, 5, 4),
            (1, 2, 6, 5),
            (2, 3, 7, 6),
            (3, 0, 4, 7),
            (4, 5, 6, 7),
        ]
        for f in faces:
            self.f.append(tuple(base + i for i in f))

    def save(self, name, center_pivot=True):
        os.makedirs(OUT, exist_ok=True)
        path = os.path.join(OUT, name + ".obj")
        verts = list(self.v)
        if center_pivot and verts:
            # 把顶点平移到以包围盒中心为原点，统一 pivot（与 BuildingActor 的 Location.Z 计算一致）。
            xs = [v[0] for v in verts]; ys = [v[1] for v in verts]; zs = [v[2] for v in verts]
            cx = (min(xs) + max(xs)) * 0.5
            cy = (min(ys) + max(ys)) * 0.5
            cz = (min(zs) + max(zs)) * 0.5
            verts = [(x - cx, y - cy, z - cz) for x, y, z in verts]
            MESH_SIZES[name] = [round(max(xs) - min(xs), 3),
                                round(max(ys) - min(ys), 3),
                                round(max(zs) - min(zs), 3)]
        with open(path, "w", encoding="utf-8") as fp:
            fp.write("# PlanForge static mesh source, Z-up, cm, centered pivot\n")
            fp.write("o {}\n".format(name))
            for x, y, z in verts:
                fp.write("v {:.3f} {:.3f} {:.3f}\n".format(x, y, z))
            for face in self.f:
                fp.write("f " + " ".join(str(i + 1) for i in face) + "\n")
        return path


def build_all():
    made = []

    # 墙段：长 100，厚 24，高 300（底面 z=0）
    m = Mesh(); m.box(-50, -12, 0, 50, 12, 300); made.append(m.save("SM_PF_Wall"))

    # 门：门框 + 门板
    m = Mesh()
    m.box(-45, -10, 0, -35, 10, 210)
    m.box(35, -10, 0, 45, 10, 210)
    m.box(-45, -10, 200, 45, 10, 210)
    m.box(-35, -3, 0, 35, 3, 195)
    made.append(m.save("SM_PF_Door"))

    # 窗：窗框 + 玻璃
    m = Mesh()
    m.box(-60, -10, 60, -50, 10, 160)
    m.box(50, -10, 60, 60, 10, 160)
    m.box(-60, -10, 60, 60, 10, 70)
    m.box(-60, -10, 150, 60, 10, 160)
    m.box(-50, -8, 70, 50, 8, 150)
    made.append(m.save("SM_PF_Window"))

    # 柱：30x30x300
    m = Mesh(); m.box(-15, -15, 0, 15, 15, 300); made.append(m.save("SM_PF_Column"))

    # 沙发：底座 + 靠背 + 扶手
    m = Mesh()
    m.box(-50, -40, 0, 50, 40, 35)
    m.box(-50, 25, 35, 50, 40, 70)
    m.box(-50, -40, 35, -35, 40, 55)
    m.box(35, -40, 35, 50, 40, 55)
    made.append(m.save("SM_PF_Sofa"))

    # 床：床架 + 床垫 + 床头
    m = Mesh()
    m.box(-50, -95, 0, 50, 95, 30)
    m.box(-48, -93, 30, 48, 93, 55)
    m.box(-50, -95, 30, 50, -80, 90)
    made.append(m.save("SM_PF_Bed"))

    # 桌：桌面 + 四腿
    m = Mesh()
    m.box(-50, -35, 70, 50, 35, 76)
    for dx in (-42, 34):
        for dy in (-27, 19):
            m.box(dx, dy, 0, dx + 8, dy + 8, 70)
    made.append(m.save("SM_PF_Table"))

    # 楼梯：5 级台阶
    m = Mesh()
    for i in range(5):
        m.box(-50, -20 + i * 8, i * 20, 50, -12 + i * 8, (i + 1) * 20)
    made.append(m.save("SM_PF_Stair"))

    # 斜坡：100 长，升到 60 高
    m = Mesh(); m.wedge(-50, -20, 0, 50, 20, 0, 60); made.append(m.save("SM_PF_Ramp"))

    return made


if __name__ == "__main__":
    files = build_all()
    import json
    with open(os.path.join(OUT, "mesh_sizes.json"), "w", encoding="utf-8") as fp:
        json.dump(MESH_SIZES, fp, indent=2)
    print("Generated {} static mesh sources in {}".format(len(files), OUT))
    for f in files:
        print("  ", os.path.basename(f))
    print("BaseSize manifest:", MESH_SIZES)
