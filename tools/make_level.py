"""Builds assets/level.txt: 180x17 tile map with entity and decor markers."""
import os

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
W, H = 180, 17

grid = [["." for _ in range(W)] for _ in range(H)]


def fill(x0, x1, y0, y1, ch):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            if 0 <= x < W and 0 <= y < H:
                grid[y][x] = ch


def put(x, y, ch):
    grid[y][x] = ch


# ground and arena floor
fill(0, W - 1, 14, 16, "#")
fill(58, 61, 14, 16, ".")      # pit
fill(150, W - 1, 14, 16, "M")  # arena steel floor

# platforms
for x0, x1, y in ((20, 27, 10), (36, 41, 8), (48, 52, 11), (57, 62, 12),
                  (70, 75, 9), (82, 87, 11), (96, 101, 8), (108, 113, 10),
                  (118, 123, 12), (154, 159, 10), (168, 173, 10)):
    fill(x0, x1, y, y, "=")

# crates
for x, y in ((30, 13), (31, 13), (66, 13), (90, 13), (91, 13), (126, 13),
             (132, 13), (133, 13)):
    put(x, y, "C")

# decor
for x in (12, 44, 78, 104, 138):
    put(x, 13, "b")
for x in (54, 55, 130):
    put(x, 13, "s")

# checkpoint flags and boss trigger
put(4, 13, "P")
put(98, 13, "K")
put(140, 13, "K")
put(150, 13, "B")

# enemies
for x in (34, 50, 68, 86, 102, 116, 128, 144):
    put(x, 13, "G")
for x, y in ((39, 7), (73, 8), (99, 7), (110, 9)):
    put(x, y, "T")
for x, y in ((62, 7), (93, 7), (120, 6)):
    put(x, y, "D")

# right wall
fill(W - 2, W - 1, 0, 13, "M")

path = os.path.join(ROOT, "assets", "level.txt")
with open(path, "w", newline="\n") as f:
    f.write("\n".join("".join(row) for row in grid) + "\n")
print("level.txt", W, "x", H)
