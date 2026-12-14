"""Builds assets/level.txt: four segments, four boss arenas, reachable platforms."""
import math
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
W, H = 390, 17
ARENAS = (90, 180, 270, 360)
PITS = ((58, 61), (148, 151), (238, 241), (328, 331))

grid = [["." for _ in range(W)] for _ in range(H)]


def fill(x0, x1, y0, y1, ch):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            if 0 <= x < W and 0 <= y < H:
                grid[y][x] = ch


def put(x, y, ch):
    grid[y][x] = ch


def platform(x0, x1, row):
    fill(x0, x1, row, row, "=")


# ground, arena steel floors, walls
fill(0, W - 1, 14, 16, "#")
for a in ARENAS:
    fill(a, a + 29, 14, 16, "M")
fill(W - 2, W - 1, 0, 13, "M")

# pits, each crossed by a low bridge
for p0, p1 in PITS:
    fill(p0, p1, 14, 16, ".")
    fill(p0 - 2, p1 + 2, 12, 12, "=")

# ---- reachable platform chains (each step <= 3 tiles up / short gap) ----
# segment 0
platform(18, 23, 11)
platform(26, 30, 9)
platform(36, 39, 12)
platform(44, 48, 10)
platform(50, 54, 8)
platform(68, 72, 11)
platform(74, 78, 9)

# segment 1
platform(126, 130, 10)
platform(132, 136, 8)
platform(140, 144, 11)
platform(158, 162, 9)
platform(166, 170, 11)

# segment 2
platform(216, 219, 12)
platform(224, 228, 10)
platform(230, 234, 8)
platform(250, 254, 11)
platform(256, 260, 9)

# segment 3
platform(306, 310, 11)
platform(312, 316, 9)
platform(322, 325, 12)
platform(340, 344, 10)
platform(346, 350, 8)

# arena dodge ledges (left side of each arena)
for a in ARENAS:
    platform(a + 2, a + 5, 10)
    platform(a + 7, a + 10, 10)

# crates
for x, y in ((33, 13), (34, 13), (64, 13), (80, 13), (81, 13),
             (138, 13), (139, 13), (154, 13),
             (214, 13), (246, 13), (266, 13),
             (304, 13), (318, 13), (338, 13), (356, 13)):
    put(x, y, "C")

# decor
for x in (12, 42, 72, 86, 124, 156, 176, 212, 248, 268, 302, 336, 358):
    put(x, 13, "b")
for x in (54, 55, 130, 131, 220, 221, 310, 311):
    put(x, 13, "s")

# player, checkpoints, boss triggers
put(4, 13, "P")
for a in ARENAS:
    put(a - 8, 13, "K")
    put(a, 13, "B")

# enemies (never inside an arena)
for x in (14, 40, 52, 66, 84, 126, 136, 156, 174,
          214, 230, 246, 258, 304, 320, 338, 350):
    put(x, 13, "G")
for x, y in ((28, 8), (46, 9), (128, 9), (160, 8), (168, 10),
             (226, 9), (232, 7), (258, 8),
             (308, 10), (314, 8), (342, 9), (348, 7)):
    put(x, y, "T")
for x, y in ((66, 7), (136, 7), (246, 7), (330, 7)):
    put(x, y, "D")


# ---------------------------------------------------------------- validation

def solid(x, y):
    if x < 0 or x >= W or y >= H:
        return True
    if y < 0:
        return False
    return grid[y][x] in "#M=C"


def surfaces():
    """Return (x0, x1, top) runs the player can stand on."""
    out = []
    # ground runs (top row 14) excluding pits
    x = 0
    while x < W:
        if solid(x, 14) and not solid(x, 13) or grid[14][x] in "#M":
            x0 = x
            while x + 1 < W and grid[14][x + 1] in "#M" and not solid(x + 1, 13):
                x += 1
            out.append((x0, x, 14 * 16))
        x += 1
    # platforms
    for y in range(H):
        x = 0
        while x < W:
            if grid[y][x] == "=":
                x0 = x
                while x + 1 < W and grid[y][x + 1] == "=":
                    x += 1
                out.append((x0, x, y * 16))
            x += 1
    return out


def reachable(surf, launch, landing):
    """Can we jump from launch to landing?"""
    if landing[2] >= launch[2]:
        return False
    drop = launch[2] - landing[2]
    if drop > 72:
        return False
    if landing[0] <= launch[1] + 7 and landing[1] >= launch[0] - 7:
        return True
    gap = landing[0] - launch[1] if landing[0] > launch[1] else launch[0] - landing[1]
    return gap * 16 <= 112


def validate():
    surfs = surfaces()
    ground = [s for s in surfs if s[2] == 14 * 16]
    reach = set()
    for i, s in enumerate(surfs):
        if s[2] == 14 * 16:
            reach.add(i)
    changed = True
    while changed:
        changed = False
        for j, land in enumerate(surfs):
            if j in reach:
                continue
            for i in reach:
                if reachable(surfs, surfs[i], land):
                    reach.add(j)
                    changed = True
                    break
    bad = [s for i, s in enumerate(surfs) if i not in reach and s[2] != 14 * 16]
    bad = [s for s in bad if s[2] not in (14 * 16,)]
    if bad:
        print("UNREACHABLE platforms:", bad)
    else:
        print("platform check: all", len(surfs) - len(ground), "platforms reachable")
    for y in range(H):
        for x in range(W):
            if grid[y][x] == "G":
                for yy in (y - 2, y - 1):
                    if solid(x, yy):
                        print("GRUNT clips a low platform at", x, yy)
    for x, y in ((x, y) for y in range(H) for x in range(W) if grid[y][x] == "T"):
        if solid(x, y):
            print("TURRET inside solid at", x, y)
        if not solid(x, y + 1):
            print("TURRET floating at", x, y)


validate()

path = os.path.join(ROOT, "assets", "level.txt")
with open(path, "w", newline="\n") as f:
    f.write("\n".join("".join(row) for row in grid) + "\n")
print("level.txt", W, "x", H)
