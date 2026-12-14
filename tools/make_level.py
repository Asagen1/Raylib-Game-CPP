"""Builds assets/levels/act1..7.txt: seven scrolling acts, each with three
mini-boss arenas, one big-boss arena, and four checkpoints.

Map markers:
    P  player spawn            K  checkpoint
    1-4 boss triggers (in order, at the arena's left edge)
    G  grunt   T  turret   D  drone   b/s decor
    # M = C H |  solid tiles, .  empty

Run tools/make_level.py after editing any layout. The validator checks platform
reachability, marker placement and checkpoint ordering.
"""
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
H = 17
ARENA_W = 30
APRON_W = 4
BLOCK_W = APRON_W + ARENA_W
SOLID_CHARS = "#M=CH|"

GROUND = {1: "#", 2: "M", 3: "#", 4: "#", 5: "M", 6: "M", 7: "#"}
START_W = {1: 20, 2: 18, 3: 20, 4: 18, 5: 22, 6: 20, 7: 18}
CORRIDOR_W = {
    1: (18, 20, 18),
    2: (16, 18, 16),
    3: (20, 16, 20),
    4: (18, 22, 18),
    5: (16, 20, 16),
    6: (20, 18, 20),
    7: (18, 16, 18),
}
TAIL_W = 4


def blank(w, h=H):
    return [["." for _ in range(w)] for _ in range(h)]


def fill(g, x0, x1, y0, y1, ch):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            if 0 <= x < len(g[0]) and 0 <= y < len(g):
                g[y][x] = ch


def put(g, x, y, ch):
    if 0 <= x < len(g[0]) and 0 <= y < len(g):
        g[y][x] = ch


def platform(g, x0, x1, row, ch="="):
    fill(g, x0, x1, row, row, ch)


def build_run(g, x0, w, act, spawn=False, gap=True, turret_side=0, enemy_density=1):
    """A platforming stretch between spawns/arenas. Flat at both ends."""
    ground = GROUND[act]
    fill(g, x0, x0 + w - 1, 14, 16, ground)
    occupied = set()
    row_by_col = {}
    gap_x0 = None
    if gap and w >= 16:
        gap_x0 = x0 + w // 2 - 2
        for x in range(gap_x0, gap_x0 + 4):
            for y in (14, 15, 16):
                put(g, x, y, ".")
            occupied.add(x)
        # Bridge platform over the breach, matching the Act I shore pattern.
        platform(g, gap_x0 - 2, gap_x0 + 5, 12)
        for x in range(gap_x0 - 2, gap_x0 + 6):
            row_by_col[x] = 12
            occupied.add(x)

    # A low ledge before the breach and a high ledge after it.
    a0 = x0 + 2
    a1 = a0 + 2
    has_a = not spawn and (gap_x0 is None or a1 < gap_x0 - 2)
    if has_a:
        platform(g, a0, a1, 11)
        for x in range(a0, a1 + 1):
            row_by_col[x] = 11
            occupied.add(x)
    b0 = x0 + w - 5
    b1 = b0 + 2
    if gap_x0 is None or b0 > gap_x0 + 5:
        platform(g, b0, b1, 10)
        for x in range(b0, b1 + 1):
            row_by_col[x] = 10
            occupied.add(x)

    # Enemies on the ground, clear of platforms and the breach.
    safe_cols = []
    for x in range(x0 + 2, x0 + w - 2):
        if x in occupied:
            continue
        # avoid standing directly under any platform in rows 10..12
        blocked = any(g[r][x] in SOLID_CHARS for r in (10, 11, 12))
        if not blocked:
            safe_cols.append(x)
    if spawn:
        safe_cols = [c for c in safe_cols if c >= x0 + 8]
    grunt_cols = []
    if len(safe_cols) >= 2:
        grunt_cols.append(safe_cols[0])
        if enemy_density >= 1 and safe_cols[-1] != safe_cols[0]:
            grunt_cols.append(safe_cols[-1])
        if enemy_density >= 2 and len(safe_cols) >= 4:
            mid = safe_cols[len(safe_cols) // 2]
            if mid not in grunt_cols:
                grunt_cols.append(mid)
    for x in grunt_cols:
        put(g, x, 13, "G")

    # A turret on one of the ledges.
    if b0 > x0 and b1 < x0 + w and (gap_x0 is None or b0 > gap_x0 + 5) and turret_side == 0:
        put(g, (b0 + b1) // 2, 9, "T")
    elif has_a and turret_side == 1:
        put(g, (a0 + a1) // 2, 10, "T")

    # Drone above the middle of the stretch.
    put(g, x0 + w // 2, 7, "D")

    # Decor near the flat edges.
    for x, ch in ((x0 + 2, "b"), (x0 + w - 3, "s")):
        if x not in occupied and g[13][x] == ".":
            put(g, x, 13, ch)

    if spawn:
        put(g, x0 + 4, 13, "P")


def build_arena(g, x0, act, slot):
    """34 columns: 4-column checkpoint apron, then the 30-tile boss arena."""
    ground = GROUND[act]
    fill(g, x0, x0 + BLOCK_W - 1, 14, 16, ground)
    put(g, x0, 13, "K")
    put(g, x0 + APRON_W, 13, str(slot + 1))
    # Arena floors stay clear for the bosses and their projectiles.
    put(g, x0 + 7, 13, "b")
    put(g, x0 + 30, 13, "s")


def make_act(act):
    corridors = CORRIDOR_W[act]
    total = START_W[act] + 4 * BLOCK_W + sum(corridors) + TAIL_W
    g = blank(total)
    x = 0
    build_run(g, x, START_W[act], act, spawn=True, gap=True,
              turret_side=0, enemy_density=1 if act <= 2 else 2)
    x += START_W[act]
    for slot in range(4):
        build_arena(g, x, act, slot)
        x += BLOCK_W
        if slot < 3:
            build_run(g, x, corridors[slot], act, spawn=False, gap=(slot % 2 == 0),
                      turret_side=slot % 2, enemy_density=1 if act <= 2 else 2)
            x += corridors[slot]
    # Short flat tail after the final arena.
    fill(g, x, x + TAIL_W - 1, 14, 16, GROUND[act])
    assert x + TAIL_W == total
    return g


def solid(g, x, y):
    if x < 0 or x >= len(g[0]) or y >= len(g):
        return True
    if y < 0:
        return False
    return g[y][x] in SOLID_CHARS


def surfaces(g):
    out = []
    w = len(g[0])
    x = 0
    while x < w:
        if g[14][x] in "#MHC" and not solid(g, x, 13):
            x0 = x
            while (x + 1 < w and g[14][x + 1] in "#MHC"
                   and not solid(g, x + 1, 13)):
                x += 1
            out.append((x0, x, 14 * 16))
        x += 1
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
    errors = []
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
    bad = [s for i, s in enumerate(surfs) if i not in reach and s[2] != 14 * 16]
    if bad:
        errors.append(f"UNREACHABLE platforms {bad}")

    markers = {str(i): [] for i in "1234"}
    checkpoints = []
    spawns = []
    for y in range(H):
        for x in range(w):
            ch = g[y][x]
            if ch in "PK1234":
                if solid(g, x, 13) or not solid(g, x, 14):
                    errors.append(f"{ch} not standing on ground at {x},{y}")
                if ch in "1234":
                    markers[ch].append(x)
                elif ch == "K":
                    checkpoints.append(x)
                elif ch == "P":
                    spawns.append(x)
            elif ch == "G":
                if solid(g, x, 13) or not solid(g, x, 14):
                    errors.append(f"grunt not standing on ground at {x},{y}")
                for yy in (y - 1, y - 2):
                    if solid(g, x, yy):
                        errors.append(f"grunt clips overhead at {x},{yy}")
            elif ch == "T":
                if solid(g, x, y):
                    errors.append(f"turret inside solid at {x},{y}")
                if not solid(g, x, y + 1):
                    errors.append(f"turret floating at {x},{y}")
            elif ch == "D":
                if solid(g, x, y):
                    errors.append(f"drone inside solid at {x},{y}")
    if len(spawns) != 1 or spawns[0] != 4:
        errors.append(f"spawn marker wrong: {spawns}")
    if len(checkpoints) != 4:
        errors.append(f"expected 4 checkpoints, got {len(checkpoints)}")
    for digit in "1234":
        if len(markers[digit]) != 1:
            errors.append(f"boss trigger {digit} count {len(markers[digit])}")
    if not errors:
        digs = [markers[d][0] for d in "1234"]
        if digs != sorted(digs):
            errors.append("boss triggers not in order")
        for i, digit in enumerate("1234"):
            trig = markers[digit][0]
            near = [k for k in checkpoints if 0 < trig - k <= 8]
            if not near:
                errors.append(f"checkpoint missing before boss {digit} at col {trig}")
        if len(set(checkpoints)) != 4:
            errors.append("duplicate checkpoints")

    if errors:
        for e in errors:
            print(f"{name}: {e}")
    else:
        print(f"{name}: {len(g[0])} cols, 4 checkpoints, 4 boss triggers, "
              f"all {len(surfs) - ground_count} platforms reachable")
    return not errors


def write(name, g):
    path = os.path.join(ROOT, "assets", "levels", name + ".txt")
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w", newline="\n") as f:
        f.write("\n".join("".join(row) for row in g) + "\n")
    print(f"{name}.txt {len(g[0])} x {len(g)}")
    return validate(name, g)


if __name__ == "__main__":
    ok = True
    for act in range(1, 8):
        if not write(f"act{act}", make_act(act)):
            ok = False
    if not ok:
        raise SystemExit(1)
