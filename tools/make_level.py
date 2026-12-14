"""Builds assets/levels/act1..5.txt: one arena per act, with checks.

Act I is the shore run. Acts II-V are self-contained boss arenas with their
own tile theme, platform layout, and decor. Run after editing any layout:

    python tools/make_level.py
"""
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
H = 17
ARENA_W = 30
SOLID_CHARS = "#M=CH|"


def blank(w, h=H):
    return [["." for _ in range(w)] for _ in range(h)]


def fill(g, x0, x1, y0, y1, ch):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            if 0 <= x < len(g[0]) and 0 <= y < len(g):
                g[y][x] = ch


def put(g, x, y, ch):
    g[y][x] = ch


def platform(g, x0, x1, row, ch="="):
    fill(g, x0, x1, row, row, ch)


def arena(theme, ground="#", platforms=(), decor=(), pipes=(), hazard=None, enemies=()):
    g = blank(ARENA_W)
    fill(g, 0, ARENA_W - 1, 14, 16, ground)
    for x0, x1, row in platforms:
        platform(g, x0, x1, row)
    if hazard:
        for x in range(hazard[0], hazard[1] + 1):
            g[14][x] = "H"
    for x, y0, y1 in pipes:
        fill(g, x, x, y0, y1, "|")
    for x, ch in decor:
        put(g, x, 13, ch)
    for ch, x, y in enemies:
        put(g, x, y, ch)
    put(g, 3, 13, "P")
    return g


def make_act1():
    w = 68
    g = blank(w)
    fill(g, 0, w - 1, 14, 16, "#")

    # Two breaches in the shore, each crossed by a jump-up bridge.
    for x0, x1 in ((22, 25), (46, 49)):
        fill(g, x0, x1, 14, 16, ".")
        platform(g, x0 - 2, x1 + 2, 12)

    # Airfield apron.
    fill(g, 58, w - 1, 14, 16, "M")

    # Reachable platform chain, never low enough to clip a walking grunt.
    platform(g, 10, 14, 11)
    platform(g, 17, 20, 10)
    platform(g, 28, 33, 11)
    platform(g, 36, 40, 10)
    platform(g, 52, 57, 11)
    platform(g, 59, 62, 10)

    for x, ch in ((6, "b"), (27, "b"), (42, "b"), (57, "b"),
                  (33, "s"), (51, "s")):
        put(g, x, 13, ch)

    put(g, 4, 13, "P")
    put(g, 34, 13, "K")
    put(g, 65, 13, "E")

    for x in (9, 16, 35, 42, 58, 62):
        put(g, x, 13, "G")
    for x, y in ((12, 10), (30, 10), (54, 10), (60, 9)):
        put(g, x, y, "T")
    for x, y in ((19, 7), (37, 7), (61, 7)):
        put(g, x, y, "D")
    return g


def build():
    maps = {}
    maps[1] = make_act1()

    # II - The Sky Bleeds: open metal deck, three dodge ledges.
    maps[2] = arena(1, ground="M", platforms=((3, 7, 10), (13, 17, 10), (23, 27, 10)),
                    decor=((5, "s"), (25, "b")),
                    enemies=(("G", 22, 13), ("G", 26, 13), ("T", 25, 9), ("D", 23, 7)))

    # III - The Foundry: low side catwalks and a hot centre line.
    maps[3] = arena(2, ground="#", platforms=((3, 7, 11), (13, 17, 10), (23, 27, 11)),
                    decor=((6, "b"), (24, "s")), hazard=(13, 17),
                    enemies=(("G", 22, 13), ("G", 28, 13), ("T", 25, 10), ("D", 23, 7)))

    # IV - The Long March: stepped causeway ledges climbing over the gate.
    maps[4] = arena(3, ground="#",
                    platforms=((3, 7, 11), (11, 15, 10), (18, 22, 9), (24, 28, 10)),
                    decor=((5, "s"), (27, "b")),
                    enemies=(("G", 21, 13), ("G", 23, 13), ("T", 26, 9), ("D", 23, 7)))

    # V - The Iron Mammoth: core fortress, pipe cover and a hazard seam.
    maps[5] = arena(4, ground="M",
                    platforms=((3, 7, 10), (12, 18, 9), (23, 27, 10)),
                    decor=((6, "b"), (24, "s")), pipes=((2, 10, 13), (27, 10, 13)),
                    hazard=(13, 17),
                    enemies=(("G", 21, 13), ("G", 26, 13), ("T", 25, 9), ("D", 23, 7)))
    return maps


def solid(g, x, y):
    if x < 0 or x >= len(g[0]) or y >= len(g):
        return True
    if y < 0:
        return False
    return g[y][x] in SOLID_CHARS


def surfaces(g):
    """Return (x0, x1, top_y) runs the player can stand on."""
    out = []
    w = len(g[0])
    # Ground row (top of the floor).
    x = 0
    while x < w:
        if g[14][x] in "#MHC" and not solid(g, x, 13):
            x0 = x
            while (x + 1 < w and g[14][x + 1] in "#MHC"
                   and not solid(g, x + 1, 13)):
                x += 1
            out.append((x0, x, 14 * 16))
        x += 1
    # One-way style platforms.
    for y in range(H):
        x = 0
        while x < w:
            if g[y][x] == "=":
                x0 = x
                while x + 1 < w and g[y][x + 1] == "=":
                    x += 1
                out.append((x0, x, y * 16))
            x += 1
    return out


def reachable(launch, landing):
    if landing[2] >= launch[2]:
        return False
    if launch[2] - landing[2] > 72:
        return False
    if landing[0] <= launch[1] + 7 and landing[1] >= launch[0] - 7:
        return True
    gap = landing[0] - launch[1] if landing[0] > launch[1] else launch[0] - landing[1]
    return gap * 16 <= 112


def validate(name, g):
    w = len(g[0])
    surfs = surfaces(g)
    ground_count = sum(1 for s in surfs if s[2] == 14 * 16)
    reach = {i for i, s in enumerate(surfs) if s[2] == 14 * 16}
    changed = True
    while changed:
        changed = False
        for j, land in enumerate(surfs):
            if j in reach:
                continue
            for i in reach:
                if reachable(surfs[i], land):
                    reach.add(j)
                    changed = True
                    break
    bad = [s for i, s in enumerate(surfs)
           if i not in reach and s[2] != 14 * 16]
    if bad:
        print(f"{name}: UNREACHABLE platforms {bad}")
    else:
        print(f"{name}: all {len(surfs) - ground_count} platforms reachable")

    for y in range(H):
        for x in range(w):
            ch = g[y][x]
            if ch in "PKE":
                if solid(g, x, 13) or not solid(g, x, 14):
                    print(f"{name}: {ch} not standing on ground at {x},{y}")
            elif ch == "G":
                if solid(g, x, 13) or not solid(g, x, 14):
                    print(f"{name}: grunt not standing on ground at {x},{y}")
                for yy in (y - 1, y - 2):
                    if solid(g, x, yy):
                        print(f"{name}: grunt clips overhead at {x},{yy}")
            elif ch == "T":
                if solid(g, x, y):
                    print(f"{name}: turret inside solid at {x},{y}")
                if not solid(g, x, y + 1):
                    print(f"{name}: turret floating at {x},{y}")
            elif ch == "D":
                if solid(g, x, y):
                    print(f"{name}: drone inside solid at {x},{y}")


def write(name, g):
    path = os.path.join(ROOT, "assets", "levels", name + ".txt")
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", newline="\n") as f:
        f.write("\n".join("".join(row) for row in g) + "\n")
    print(f"{name}.txt {len(g[0])} x {len(g)}")
    validate(name, g)


if __name__ == "__main__":
    for act, grid in build().items():
        write(f"act{act}", grid)
