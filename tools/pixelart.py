"""Generates every pixel asset for IRON TIDE into assets/ using Pillow."""
import math
import os
import random

from PIL import Image, ImageDraw, ImageFilter

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "assets")
SCREENS = os.path.join(ROOT, "screens")

C = {
    "OUTLINE": (16, 14, 22, 255),
    "WHITE": (244, 240, 230, 255),
    "BLACK": (0, 0, 0, 255),
    "SKIN": (238, 176, 110, 255),
    "SKIN_MID": (196, 122, 76, 255),
    "SKIN_DARK": (136, 72, 52, 255),
    "RED": (226, 54, 58, 255),
    "RED_LIGHT": (255, 112, 96, 255),
    "RED_DARK": (150, 30, 44, 255),
    "OLIVE": (88, 138, 62, 255),
    "OLIVE_LIGHT": (132, 180, 88, 255),
    "OLIVE_DARK": (52, 90, 44, 255),
    "NAVY": (46, 74, 134, 255),
    "NAVY_LIGHT": (76, 114, 178, 255),
    "NAVY_DARK": (28, 44, 88, 255),
    "STEEL": (122, 132, 148, 255),
    "STEEL_LIGHT": (182, 194, 208, 255),
    "STEEL_DARK": (64, 72, 86, 255),
    "STEEL_DARKER": (40, 46, 58, 255),
    "GOLD": (242, 193, 78, 255),
    "GOLD_DARK": (176, 126, 40, 255),
    "FIRE_Y": (255, 244, 168, 255),
    "FIRE_O": (255, 176, 48, 255),
    "FIRE_R": (238, 92, 38, 255),
    "FIRE_D": (150, 34, 30, 255),
    "SMOKE": (86, 78, 84, 255),
    "SMOKE_DARK": (52, 46, 54, 255),
    "GRASS": (74, 168, 84, 255),
    "GRASS_LIGHT": (118, 206, 96, 255),
    "GRASS_DARK": (38, 96, 52, 255),
    "BROWN": (146, 96, 58, 255),
    "BROWN_LIGHT": (192, 142, 90, 255),
    "BROWN_DARK": (92, 58, 40, 255),
    "DIRT": (122, 82, 54, 255),
    "DIRT_DARK": (88, 58, 42, 255),
    "DIRT_LIGHT": (158, 112, 74, 255),
    "CONCRETE": (112, 116, 124, 255),
    "CONCRETE_DARK": (76, 80, 90, 255),
    "CONCRETE_LIGHT": (146, 152, 160, 255),
    "CYAN": (94, 224, 236, 255),
    "CYAN_DARK": (40, 140, 164, 255),
    "PURPLE": (76, 58, 118, 255),
    "PURPLE_DARK": (46, 34, 76, 255),
    "SAND": (222, 200, 148, 255),
    "SAND_DARK": (170, 146, 104, 255),
    "YELLOW": (246, 208, 64, 255),
    "HAZARD": (28, 24, 30, 255),
    "ORANGE": (240, 140, 52, 255),
}

# Per-act skins. The silhouettes stay identical; armor, plating, visors, steel,
# cockpit glass, and engine glow are palette-swapped into a separate PNG set.
SKINS = {
    2: {  # The Sky Bleeds - storm blue
        "armor": (58, 102, 180, 255),
        "armor_light": (112, 170, 240, 255),
        "armor_dark": (32, 58, 112, 255),
        "armor_darker": (22, 40, 80, 255),
        "plate": (60, 92, 132, 255),
        "plate_light": (110, 155, 200, 255),
        "plate_dark": (34, 54, 82, 255),
        "plate_mid": (52, 78, 108, 255),
        "visor": (190, 246, 255, 255),
        "visor_dark": (68, 146, 190, 255),
        "steel": (106, 126, 152, 255),
        "steel_light": (176, 202, 228, 255),
        "steel_dark": (54, 70, 92, 255),
        "steel_darker": (30, 42, 58, 255),
        "glass": (10, 20, 32, 255),
        "leather": (46, 62, 86, 255),
        "face": (76, 94, 118, 255),
        "glow_light": (220, 250, 255, 255),
        "glow": (110, 210, 255, 255),
        "glow_dark": (54, 140, 200, 255),
        "glow_darker": (24, 70, 120, 255),
    },
    3: {  # The Foundry - ember and rust
        "armor": (214, 94, 40, 255),
        "armor_light": (255, 174, 84, 255),
        "armor_dark": (132, 50, 30, 255),
        "armor_darker": (96, 36, 24, 255),
        "plate": (146, 90, 48, 255),
        "plate_light": (210, 150, 86, 255),
        "plate_dark": (92, 52, 32, 255),
        "plate_mid": (124, 78, 46, 255),
        "visor": (255, 224, 120, 255),
        "visor_dark": (182, 120, 44, 255),
        "steel": (134, 122, 108, 255),
        "steel_light": (204, 192, 170, 255),
        "steel_dark": (82, 70, 58, 255),
        "steel_darker": (50, 42, 36, 255),
        "glass": (28, 18, 16, 255),
        "leather": (100, 62, 38, 255),
        "face": (112, 74, 48, 255),
        "glow_light": (255, 244, 168, 255),
        "glow": (255, 176, 48, 255),
        "glow_dark": (238, 92, 38, 255),
        "glow_darker": (150, 34, 30, 255),
    },
    4: {  # The Long March - drowned teal
        "armor": (46, 122, 108, 255),
        "armor_light": (112, 214, 184, 255),
        "armor_dark": (26, 74, 66, 255),
        "armor_darker": (16, 52, 48, 255),
        "plate": (48, 104, 82, 255),
        "plate_light": (96, 174, 132, 255),
        "plate_dark": (26, 62, 50, 255),
        "plate_mid": (42, 86, 72, 255),
        "visor": (154, 248, 226, 255),
        "visor_dark": (54, 152, 136, 255),
        "steel": (102, 132, 132, 255),
        "steel_light": (168, 208, 202, 255),
        "steel_dark": (54, 78, 80, 255),
        "steel_darker": (30, 46, 50, 255),
        "glass": (8, 24, 24, 255),
        "leather": (44, 76, 66, 255),
        "face": (72, 104, 96, 255),
        "glow_light": (200, 255, 246, 255),
        "glow": (96, 224, 210, 255),
        "glow_dark": (42, 145, 135, 255),
        "glow_darker": (20, 74, 72, 255),
    },
    5: {  # The Iron Mammoth - abyssal core
        "armor": (196, 58, 128, 255),
        "armor_light": (255, 128, 198, 255),
        "armor_dark": (120, 28, 82, 255),
        "armor_darker": (82, 18, 58, 255),
        "plate": (90, 58, 116, 255),
        "plate_light": (148, 102, 178, 255),
        "plate_dark": (52, 32, 72, 255),
        "plate_mid": (72, 46, 94, 255),
        "visor": (255, 130, 220, 255),
        "visor_dark": (158, 48, 128, 255),
        "steel": (104, 94, 124, 255),
        "steel_light": (170, 158, 194, 255),
        "steel_dark": (58, 50, 78, 255),
        "steel_darker": (34, 28, 48, 255),
        "glass": (20, 8, 22, 255),
        "leather": (68, 44, 78, 255),
        "face": (94, 64, 108, 255),
        "glow_light": (255, 170, 230, 255),
        "glow": (230, 70, 160, 255),
        "glow_dark": (170, 34, 118, 255),
        "glow_darker": (96, 14, 70, 255),
    },
}


def skin_map(act):
    p = SKINS.get(act)
    if not p:
        return {}
    return {
        C["RED"]: p["armor"],
        C["RED_LIGHT"]: p["armor_light"],
        C["RED_DARK"]: p["armor_dark"],
        (120, 34, 44, 255): p["armor_dark"],
        (104, 28, 40, 255): p["armor_darker"],
        C["OLIVE"]: p["plate"],
        C["OLIVE_LIGHT"]: p["plate_light"],
        C["OLIVE_DARK"]: p["plate_dark"],
        C["CYAN"]: p["visor"],
        C["CYAN_DARK"]: p["visor_dark"],
        C["STEEL"]: p["steel"],
        C["STEEL_LIGHT"]: p["steel_light"],
        C["STEEL_DARK"]: p["steel_dark"],
        C["STEEL_DARKER"]: p["steel_darker"],
        C["BROWN_DARK"]: p["leather"],
        C["SKIN_DARK"]: p["face"],
        (96, 108, 96, 255): p["plate_mid"],
        (26, 22, 28, 255): p["glass"],
        (28, 24, 30, 255): p["glass"],
        C["FIRE_Y"]: p["glow_light"],
        C["FIRE_O"]: p["glow"],
        C["FIRE_R"]: p["glow_dark"],
        C["FIRE_D"]: p["glow_darker"],
    }


def recolor(im, act):
    mapping = skin_map(act)
    if not mapping:
        return im.copy()
    out = im.copy()
    px = out.load()
    for y in range(out.height):
        for x in range(out.width):
            color = px[x, y]
            if color in mapping:
                px[x, y] = mapping[color]
    return out


def img(w, h):
    return Image.new("RGBA", (w, h), (0, 0, 0, 0))


def R(im, x, y, w, h, c):
    if w <= 0 or h <= 0:
        return
    ImageDraw.Draw(im).rectangle([int(x), int(y), int(x + w - 1), int(y + h - 1)], fill=c)


def PX(im, x, y, c):
    if 0 <= x < im.width and 0 <= y < im.height:
        im.putpixel((int(x), int(y)), c)


def seg(im, x0, y0, x1, y1, w, c):
    steps = int(max(abs(x1 - x0), abs(y1 - y0))) + 1
    for i in range(steps):
        t = i / max(1, steps - 1)
        x = round(x0 + (x1 - x0) * t)
        y = round(y0 + (y1 - y0) * t)
        R(im, x - w // 2, y - w // 2, w, w, c)


def bevel(im, x, y, w, h, c, cut=2):
    R(im, x + cut, y, w - cut * 2, h, c)
    R(im, x, y + cut, w, h - cut * 2, c)


def plate(im, x, y, w, h, base, light, dark, cut=2):
    bevel(im, x, y, w, h, base, cut)
    R(im, x + cut, y, w - cut * 2, 1, light)
    R(im, x + cut, y + h - 1, w - cut * 2, 1, dark)
    R(im, x, y + cut, 1, h - cut * 2, light)
    R(im, x + w - 1, y + cut, 1, h - cut * 2, dark)


def rivet(im, x, y):
    PX(im, x, y, C["STEEL_LIGHT"])
    PX(im, x + 1, y, C["STEEL_DARK"])
    PX(im, x, y + 1, C["STEEL_DARK"])
    PX(im, x + 1, y + 1, C["STEEL_DARKER"])


def outline(im, color=None, radius=1):
    color = color or C["OUTLINE"]
    alpha = im.split()[3].filter(ImageFilter.MaxFilter(radius * 2 + 1))
    layer = Image.new("RGBA", im.size, color)
    layer.putalpha(alpha)
    return Image.alpha_composite(layer, im)


def save(im, name):
    im.save(os.path.join(ASSETS, name))


# ---------------------------------------------------------------- font

G = {
    "A": ["01110", "10001", "10001", "11111", "10001", "10001", "10001"],
    "B": ["11110", "10001", "10001", "11110", "10001", "10001", "11110"],
    "C": ["01110", "10001", "10000", "10000", "10000", "10001", "01110"],
    "D": ["11110", "10001", "10001", "10001", "10001", "10001", "11110"],
    "E": ["11111", "10000", "10000", "11110", "10000", "10000", "11111"],
    "F": ["11111", "10000", "10000", "11110", "10000", "10000", "10000"],
    "G": ["01110", "10001", "10000", "10111", "10001", "10001", "01110"],
    "H": ["10001", "10001", "10001", "11111", "10001", "10001", "10001"],
    "I": ["11111", "00100", "00100", "00100", "00100", "00100", "11111"],
    "J": ["00111", "00010", "00010", "00010", "10010", "10010", "01100"],
    "K": ["10001", "10010", "10100", "11000", "10100", "10010", "10001"],
    "L": ["10000", "10000", "10000", "10000", "10000", "10000", "11111"],
    "M": ["10001", "11011", "10101", "10101", "10001", "10001", "10001"],
    "N": ["10001", "11001", "10101", "10011", "10001", "10001", "10001"],
    "O": ["01110", "10001", "10001", "10001", "10001", "10001", "01110"],
    "P": ["11110", "10001", "10001", "11110", "10000", "10000", "10000"],
    "Q": ["01110", "10001", "10001", "10001", "10101", "10010", "01101"],
    "R": ["11110", "10001", "10001", "11110", "10100", "10010", "10001"],
    "S": ["01111", "10000", "10000", "01110", "00001", "00001", "11110"],
    "T": ["11111", "00100", "00100", "00100", "00100", "00100", "00100"],
    "U": ["10001", "10001", "10001", "10001", "10001", "10001", "01110"],
    "V": ["10001", "10001", "10001", "10001", "10001", "01010", "00100"],
    "W": ["10001", "10001", "10001", "10101", "10101", "11011", "10001"],
    "X": ["10001", "10001", "01010", "00100", "01010", "10001", "10001"],
    "Y": ["10001", "10001", "01010", "00100", "00100", "00100", "00100"],
    "Z": ["11111", "00001", "00010", "00100", "01000", "10000", "11111"],
    "0": ["01110", "10011", "10101", "10101", "10101", "11001", "01110"],
    "1": ["00100", "01100", "00100", "00100", "00100", "00100", "01110"],
    "2": ["01110", "10001", "00001", "00010", "00100", "01000", "11111"],
    "3": ["11110", "00001", "00001", "01110", "00001", "00001", "11110"],
    "4": ["00010", "00110", "01010", "10010", "11111", "00010", "00010"],
    "5": ["11111", "10000", "11110", "00001", "00001", "10001", "01110"],
    "6": ["01110", "10000", "10000", "11110", "10001", "10001", "01110"],
    "7": ["11111", "00001", "00010", "00100", "01000", "01000", "01000"],
    "8": ["01110", "10001", "10001", "01110", "10001", "10001", "01110"],
    "9": ["01110", "10001", "10001", "01111", "00001", "00001", "01110"],
    ".": ["00000", "00000", "00000", "00000", "00000", "00110", "00110"],
    ":": ["00000", "00110", "00110", "00000", "00110", "00110", "00000"],
    "-": ["00000", "00000", "00000", "01110", "00000", "00000", "00000"],
    "/": ["00001", "00010", "00010", "00100", "01000", "01000", "10000"],
    "'": ["00100", "00100", "00000", "00000", "00000", "00000", "00000"],
    "!": ["00100", "00100", "00100", "00100", "00100", "00000", "00100"],
    "?": ["01110", "10001", "00001", "00010", "00100", "00000", "00100"],
    " ": ["00000"] * 7,
    ",": ["00000", "00000", "00000", "00000", "00110", "00110", "01000"],
    "\"": ["01010", "01010", "00000", "00000", "00000", "00000", "00000"],
}

FONT_ORDER = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789.:-/'!? ,\""


def draw_text(im, text, x, y, scale, color, spacing=1):
    cx = x
    for ch in text.upper():
        glyph = G.get(ch, G[" "])
        for gy, row in enumerate(glyph):
            for gx, v in enumerate(row):
                if v == "1":
                    R(im, cx + gx * scale, y + gy * scale, scale, scale, color)
        cx += (5 + spacing) * scale
    return cx


def make_font():
    im = img(16 * 6, 6 * 8)
    for i, ch in enumerate(FONT_ORDER):
        col, row = i % 16, i // 16
        draw_text(im, ch, col * 6, row * 8, 1, C["WHITE"], spacing=0)
    save(im, "font.png")


def star(size, color, outline_color=None):
    im = img(size, size)
    cx = cy = size / 2.0
    pts = []
    for i in range(10):
        ang = -math.pi / 2 + i * math.pi / 5
        r = size * (0.48 if i % 2 == 0 else 0.2)
        pts.append((cx + math.cos(ang) * r, cy + math.sin(ang) * r))
    ImageDraw.Draw(im).polygon(pts, fill=color)
    return outline(im, outline_color) if outline_color else im


def make_logo():
    text = "IRON TIDE"
    scale = 6
    tw = len(text) * 6 * scale
    th = 7 * scale
    canvas = img(tw + 46, th + 14)
    star_im = star(40, C["RED"], C["OUTLINE"])
    canvas.alpha_composite(star_im, (2, (canvas.height - 40) // 2))
    mask = img(tw, th)
    draw_text(mask, text, 0, 0, scale, C["WHITE"], spacing=1)
    metal = [(255, 255, 255, 255), (255, 240, 190, 255), (255, 214, 110, 255),
             (246, 176, 56, 255), (214, 132, 36, 255), (150, 88, 26, 255)]
    src = mask.load()
    tinted = img(tw, th)
    dst = tinted.load()
    for y in range(th):
        col = metal[min(len(metal) - 1, y * len(metal) // th)]
        for x in range(tw):
            if src[x, y][3] > 0:
                dst[x, y] = col
    tinted = outline(tinted, C["OUTLINE"], 2)
    canvas.alpha_composite(tinted, (42, 4))
    save(canvas, "logo.png")
    return canvas


# ---------------------------------------------------------------- player

def player_leg(im, hip, foot, color, boot_color):
    knee = ((hip[0] + foot[0]) // 2 + 1, (hip[1] + foot[1]) // 2)
    seg(im, hip[0], hip[1], knee[0], knee[1], 6, color)
    seg(im, knee[0], knee[1], foot[0], foot[1] - 2, 5, color)
    R(im, foot[0] - 4, foot[1] - 2, 9, 4, boot_color)
    R(im, foot[0] - 4, foot[1] + 1, 9, 1, C["STEEL_DARKER"])


def draw_player(frame):
    im = img(42, 50)
    bob = -1 if frame in ("run1", "run3") else 0
    lean = 1 if frame in ("shoot", "run0", "run2") else 0
    if frame == "run0":
        feet = [(11, 46), (28, 45)]
    elif frame == "run1":
        feet = [(16, 46), (24, 46)]
    elif frame == "run2":
        feet = [(28, 46), (11, 45)]
    elif frame == "run3":
        feet = [(25, 46), (15, 46)]
    elif frame == "jump":
        feet = [(14, 40), (27, 41)]
    else:
        feet = [(15, 46), (25, 46)]

    hip_y = 31 + bob
    player_leg(im, (17, hip_y), feet[0], C["NAVY_DARK"], C["BROWN_DARK"])
    player_leg(im, (22, hip_y), feet[1], C["NAVY"], C["BROWN_DARK"])

    # torso
    tx = 14 + lean
    R(im, tx, 16 + bob, 13, 15, C["OLIVE"])
    R(im, tx, 16 + bob, 3, 15, C["OLIVE_DARK"])
    R(im, tx + 2, 17 + bob, 9, 2, C["OLIVE_LIGHT"])
    R(im, tx + 4, 16 + bob, 5, 2, C["STEEL_DARK"])
    R(im, tx, 29 + bob, 13, 3, C["BROWN_DARK"])
    R(im, tx + 5, 29 + bob, 3, 3, C["GOLD"])
    R(im, tx + 2, 23 + bob, 4, 4, C["OLIVE_DARK"])
    R(im, tx + 8, 23 + bob, 4, 4, C["OLIVE_DARK"])
    PX(im, tx + 3, 24 + bob, C["GOLD_DARK"])
    PX(im, tx + 9, 24 + bob, C["GOLD_DARK"])

    # back arm
    seg(im, tx + 1, 19 + bob, tx - 2, 26 + bob, 5, C["OLIVE_DARK"])
    R(im, tx - 4, 25 + bob, 3, 3, C["SKIN_MID"])

    # head
    hx = 16 + lean
    hy = 5 + bob
    R(im, hx, hy + 2, 10, 9, C["SKIN"])
    R(im, hx, hy + 8, 10, 2, C["SKIN_MID"])
    R(im, hx, hy, 12, 3, C["RED"])
    R(im, hx, hy + 2, 12, 1, C["RED_DARK"])
    R(im, hx + 1, hy, 10, 1, C["RED_LIGHT"])
    R(im, hx - 2, hy + 2, 3, 3, C["RED_DARK"])
    # bandana tails, waved per frame
    wave = {"run0": 1, "run1": 0, "run2": -1, "run3": 0}.get(frame, 0)
    seg(im, hx - 2, hy + 3, hx - 8, hy + 1 + wave, 2, C["RED_DARK"])
    seg(im, hx - 2, hy + 5, hx - 7, hy + 6 - wave, 2, C["RED"])
    PX(im, hx + 6, hy + 5, C["OUTLINE"])
    PX(im, hx + 7, hy + 5, C["OUTLINE"])
    PX(im, hx + 6, hy + 6, C["WHITE"])
    R(im, hx + 5, hy + 4, 3, 1, C["OUTLINE"])
    R(im, hx + 5, hy + 9, 3, 1, C["SKIN_DARK"])
    R(im, hx - 1, hy + 5, 2, 2, C["SKIN_MID"])

    if frame == "aimup":
        # right arm raised, vertical rifle
        seg(im, tx + 10, 19 + bob, tx + 12, 13 + bob, 5, C["OLIVE"])
        R(im, tx + 10, 11 + bob, 3, 3, C["SKIN"])
        R(im, tx + 11, 6 + bob, 4, 8, C["STEEL"])
        R(im, tx + 12, 6 + bob, 1, 8, C["STEEL_LIGHT"])
        R(im, tx + 12, 1 + bob, 2, 5, C["STEEL_DARK"])
        R(im, tx + 11, 14 + bob, 4, 3, C["BROWN"])
        R(im, tx + 8, 10 + bob, 3, 4, C["STEEL_DARK"])
    else:
        # front arm
        seg(im, tx + 10, 19 + bob, tx + 13, 24 + bob, 5, C["OLIVE"])
        R(im, tx + 12, 22 + bob, 4, 4, C["SKIN"])
        # rifle
        R(im, tx + 8, 21 + bob, 5, 4, C["BROWN"])
        R(im, tx + 13, 21 + bob, 8, 4, C["STEEL"])
        R(im, tx + 13, 21 + bob, 8, 1, C["STEEL_LIGHT"])
        R(im, tx + 21, 22 + bob, 6, 2, C["STEEL_DARK"])
        R(im, tx + 26, 21 + bob, 2, 4, C["STEEL_DARKER"])
        R(im, tx + 16, 25 + bob, 3, 5, C["STEEL_DARK"])
        R(im, tx + 12, 25 + bob, 2, 3, C["BROWN_DARK"])
        R(im, tx + 19, 19 + bob, 2, 2, C["STEEL_DARK"])
        R(im, tx + 11, 24 + bob, 4, 4, C["SKIN"])
        PX(im, tx + 11, 24 + bob, C["SKIN_MID"])
        PX(im, tx + 14, 25 + bob, C["SKIN_MID"])

    im = outline(im)
    return im


def make_player():
    for frame in ("idle", "run0", "run1", "run2", "run3", "jump", "shoot", "aimup"):
        save(draw_player(frame), "player_%s.png" % frame)


# ---------------------------------------------------------------- enemies

def draw_grunt(frame):
    im = img(34, 44)
    if frame == "walk0":
        feet = [(10, 42), (23, 42)]
    elif frame == "walk1":
        feet = [(13, 42), (20, 42)]
    else:
        feet = [(11, 42), (22, 42)]
    for i, foot in enumerate(feet):
        color = C["RED_DARK"] if i == 0 else (120, 34, 44, 255)
        seg(im, 13 if i == 0 else 20, 29, foot[0], 38, 5, color)
        R(im, foot[0] - 3, 38, 7, 4, C["STEEL_DARKER"])

    R(im, 10, 16, 14, 14, C["RED_DARK"])
    R(im, 10, 16, 3, 14, (104, 28, 40, 255))
    R(im, 12, 18, 10, 3, C["STEEL_DARK"])
    R(im, 13, 18, 8, 1, C["STEEL"])
    R(im, 10, 28, 14, 2, C["STEEL_DARKER"])
    R(im, 12, 24, 9, 3, C["BROWN_DARK"])

    # helmet
    R(im, 9, 4, 16, 8, C["STEEL_DARK"])
    R(im, 9, 4, 14, 3, C["STEEL"])
    R(im, 9, 4, 10, 1, C["STEEL_LIGHT"])
    R(im, 7, 11, 19, 2, C["STEEL_DARKER"])
    # goggles
    R(im, 12, 8, 8, 3, C["CYAN_DARK"])
    R(im, 13, 8, 6, 2, C["CYAN"])
    R(im, 14, 8, 2, 1, C["WHITE"])
    R(im, 18, 8, 1, 3, C["STEEL_DARKER"])
    # mask
    R(im, 12, 12, 7, 4, C["SKIN_DARK"])
    R(im, 11, 14, 4, 3, C["STEEL_DARK"])
    PX(im, 12, 15, C["STEEL_LIGHT"])

    # rifle pointing left
    R(im, 14, 22, 6, 4, C["BROWN_DARK"])
    R(im, 0, 22, 15, 4, C["STEEL_DARKER"])
    R(im, 2, 23, 10, 1, C["STEEL"])
    R(im, 0, 22, 2, 4, C["BLACK"])
    R(im, 5, 26, 3, 4, C["STEEL_DARKER"])
    R(im, 1, 20, 2, 2, C["STEEL_DARK"])
    R(im, 12, 25, 3, 2, C["SKIN_DARK"])
    im = outline(im)
    return im


def make_grunt():
    for act in range(1, 6):
        for frame in ("walk0", "walk1", "shoot"):
            save(recolor(draw_grunt(frame), act), "grunt_a%d_%s.png" % (act, frame))


def make_turret():
    im = img(40, 34)
    # outrigger feet
    R(im, 2, 27, 11, 6, C["STEEL_DARKER"])
    R(im, 27, 27, 11, 6, C["STEEL_DARKER"])
    R(im, 4, 27, 7, 2, C["STEEL"])
    R(im, 29, 27, 7, 2, C["STEEL"])
    # base
    plate(im, 8, 20, 24, 9, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    R(im, 15, 15, 10, 7, C["STEEL_DARKER"])
    # armored head
    plate(im, 6, 5, 28, 14, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 3)
    # twin barrels with a gap
    R(im, 0, 8, 13, 3, C["STEEL_DARKER"])
    R(im, 0, 14, 13, 3, C["STEEL_DARKER"])
    R(im, 0, 8, 2, 3, C["BLACK"])
    R(im, 0, 14, 2, 3, C["BLACK"])
    R(im, 1, 8, 9, 1, C["STEEL"])
    R(im, 1, 14, 9, 1, C["STEEL"])
    R(im, 10, 7, 3, 5, C["STEEL_DARK"])
    R(im, 10, 13, 3, 5, C["STEEL_DARK"])
    # sensor
    R(im, 15, 3, 7, 4, C["STEEL_DARKER"])
    R(im, 16, 4, 5, 2, C["RED"])
    R(im, 16, 4, 2, 1, C["RED_LIGHT"])
    # side ammo box
    R(im, 30, 12, 8, 9, C["OLIVE_DARK"])
    R(im, 31, 13, 6, 7, C["OLIVE"])
    R(im, 32, 14, 4, 1, C["OLIVE_LIGHT"])
    for x in (8, 31):
        rivet(im, x, 7)
        rivet(im, x, 16)
    im = outline(im)
    for act in range(1, 6):
        save(recolor(im, act), "turret_a%d.png" % act)


def make_drone():
    im = img(38, 20)
    R(im, 1, 2, 11, 2, C["STEEL_LIGHT"])
    R(im, 26, 2, 11, 2, C["STEEL_LIGHT"])
    R(im, 10, 4, 4, 4, C["STEEL_DARK"])
    R(im, 24, 4, 4, 4, C["STEEL_DARK"])
    plate(im, 11, 6, 16, 10, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARKER"])
    R(im, 13, 9, 5, 3, C["RED"])
    R(im, 13, 9, 2, 1, C["RED_LIGHT"])
    R(im, 17, 14, 5, 3, C["STEEL_DARKER"])
    R(im, 18, 0, 1, 6, C["STEEL_DARK"])
    PX(im, 18, 0, C["RED"])
    im = outline(im)
    for act in range(1, 6):
        save(recolor(im, act), "drone_a%d.png" % act)


# ---------------------------------------------------------------- boss

def make_boss():
    im = img(170, 134)

    # exhaust stacks behind the torso
    for x in (122, 130):
        R(im, x, 10, 5, 18, C["STEEL_DARKER"])
        R(im, x + 1, 26, 3, 4, C["FIRE_D"])
        PX(im, x + 2, 27, C["FIRE_O"])

    # rear leg
    seg(im, 116, 80, 132, 100, 18, C["STEEL_DARK"])
    seg(im, 132, 100, 122, 122, 14, C["STEEL_DARKER"])
    plate(im, 104, 120, 40, 12, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    plate(im, 124, 92, 18, 18, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    seg(im, 120, 82, 131, 98, 3, C["STEEL"])
    for x in (108, 118, 128):
        R(im, x, 124, 4, 5, C["HAZARD"])

    # cannon arm
    plate(im, 14, 26, 30, 26, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    seg(im, 28, 50, 20, 62, 12, C["STEEL_DARKER"])
    plate(im, 0, 56, 34, 24, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 3)
    R(im, 0, 62, 16, 12, C["STEEL_DARKER"])
    R(im, 0, 60, 4, 16, C["STEEL_DARK"])
    R(im, 0, 64, 3, 3, C["BLACK"])
    R(im, 0, 69, 3, 3, C["BLACK"])
    for x in (12, 16):
        R(im, x, 60, 2, 16, C["STEEL_DARK"])
    ImageDraw.Draw(im).ellipse([17, 57, 37, 77], fill=C["STEEL_DARKER"])
    ImageDraw.Draw(im).ellipse([20, 60, 34, 74], fill=C["GOLD_DARK"])
    R(im, 23, 63, 8, 8, C["FIRE_O"])
    R(im, 25, 65, 4, 4, C["FIRE_Y"])
    for x in range(6, 30, 7):
        R(im, x, 76, 4, 3, C["YELLOW"])

    # torso
    plate(im, 40, 24, 94, 52, (96, 108, 96, 255), C["STEEL_LIGHT"], C["STEEL_DARKER"], 5)
    plate(im, 44, 26, 86, 20, C["OLIVE"], C["OLIVE_LIGHT"], C["OLIVE_DARK"], 3)
    R(im, 48, 30, 76, 2, C["OLIVE_LIGHT"])
    R(im, 48, 40, 20, 6, C["OLIVE_DARK"])
    R(im, 110, 40, 16, 6, C["OLIVE_DARK"])
    # cockpit
    R(im, 76, 34, 28, 26, C["STEEL_DARKER"])
    R(im, 78, 36, 24, 22, (26, 22, 28, 255))
    R(im, 80, 41, 20, 4, C["RED_DARK"])
    R(im, 81, 41, 16, 2, C["RED"])
    R(im, 82, 41, 8, 1, C["RED_LIGHT"])
    R(im, 80, 47, 20, 2, C["STEEL_DARK"])
    for x in (81, 87, 93):
        R(im, x, 51, 4, 3, C["STEEL_DARK"])
    # chest vents and rivets
    for y in (58, 62):
        for x in range(50, 70, 4):
            R(im, x, y, 2, 2, C["STEEL_DARKER"])
    for x in range(48, 132, 12):
        rivet(im, x, 28)
        rivet(im, x, 66)

    # pelvis
    plate(im, 48, 72, 76, 16, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    R(im, 52, 76, 68, 2, C["STEEL"])

    # front leg
    seg(im, 58, 84, 44, 104, 20, C["STEEL"])
    seg(im, 44, 104, 54, 122, 15, C["STEEL_DARK"])
    plate(im, 34, 118, 40, 12, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 2)
    plate(im, 36, 94, 18, 18, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 3)
    seg(im, 60, 86, 47, 101, 3, C["STEEL_LIGHT"])
    for x in (40, 50, 60):
        R(im, x, 122, 4, 5, C["HAZARD"])

    # missile pod (right shoulder)
    plate(im, 132, 26, 28, 28, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    for y in (32, 40, 48):
        R(im, 134, y, 18, 5, C["STEEL_DARKER"])
        R(im, 136, y + 1, 14, 3, C["BLACK"])
        R(im, 136, y + 1, 5, 2, C["RED_DARK"])
        PX(im, 137, y + 2, C["RED"])

    # claw arm (right)
    seg(im, 148, 54, 152, 70, 10, C["STEEL_DARK"])
    plate(im, 140, 66, 22, 20, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 3)
    R(im, 142, 86, 16, 8, C["STEEL_DARK"])
    for x in (138, 146, 154):
        R(im, x, 92, 4, 8, C["STEEL_DARKER"])
        R(im, x - 2, 98, 6, 3, C["STEEL"])

    # sensor head and antenna
    R(im, 84, 14, 12, 10, C["STEEL_DARKER"])
    R(im, 86, 16, 8, 3, C["RED"])
    R(im, 87, 16, 3, 1, C["RED_LIGHT"])
    R(im, 89, 6, 2, 8, C["STEEL_DARK"])
    PX(im, 89, 5, C["RED"])

    # panel seams
    R(im, 44, 46, 1, 26, C["STEEL_DARKER"])
    R(im, 130, 26, 1, 44, C["STEEL_DARKER"])
    for x in (20, 32):
        rivet(im, x, 30)
        rivet(im, x, 52)
    for y in (34, 46, 58):
        rivet(im, 143, y)
    im = outline(im)
    for act in range(1, 6):
        save(recolor(im, act), "boss_mammoth_a%d.png" % act)


def make_gunship():
    im = img(160, 96)
    # tail boom and fin
    R(im, 106, 32, 38, 10, C["STEEL_DARKER"])
    R(im, 106, 32, 38, 2, C["STEEL_DARK"])
    plate(im, 138, 14, 16, 26, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    R(im, 146, 4, 2, 12, C["STEEL_DARKER"])
    R(im, 142, 3, 10, 2, C["STEEL"])
    PX(im, 143, 3, C["STEEL_LIGHT"])
    for x in range(110, 138, 7):
        R(im, x, 34, 4, 2, C["YELLOW"])

    # main fuselage
    plate(im, 20, 22, 94, 38, C["OLIVE"], C["OLIVE_LIGHT"], C["OLIVE_DARK"], 3)
    plate(im, 8, 30, 24, 24, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 3)
    R(im, 30, 26, 60, 2, C["OLIVE_LIGHT"])

    # cockpit
    R(im, 18, 29, 32, 17, C["STEEL_DARKER"])
    R(im, 20, 31, 28, 13, (28, 24, 30, 255))
    R(im, 22, 34, 22, 4, C["RED_DARK"])
    R(im, 23, 34, 18, 2, C["RED"])
    R(im, 24, 34, 8, 1, C["RED_LIGHT"])
    R(im, 20, 40, 28, 2, C["STEEL_DARK"])

    # rotor
    R(im, 62, 8, 5, 15, C["STEEL_DARKER"])
    R(im, 16, 4, 124, 3, C["STEEL_LIGHT"])
    R(im, 16, 7, 124, 1, C["STEEL_DARK"])
    R(im, 58, 3, 14, 4, C["STEEL_DARK"])
    PX(im, 64, 3, C["STEEL_LIGHT"])

    # side missile pods
    plate(im, 46, 54, 40, 18, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    for x in (50, 60, 70):
        R(im, x, 59, 10, 5, C["STEEL_DARKER"])
        R(im, x + 1, 60, 8, 3, C["BLACK"])
        R(im, x + 1, 60, 3, 2, C["RED_DARK"])
        PX(im, x + 2, 60, C["RED"])

    # chin gun
    R(im, 4, 60, 28, 6, C["STEEL_DARKER"])
    R(im, 0, 61, 6, 4, C["STEEL_DARK"])
    R(im, 8, 62, 16, 1, C["STEEL"])
    R(im, 0, 61, 2, 4, C["BLACK"])

    # skids
    R(im, 34, 82, 64, 4, C["STEEL_DARKER"])
    R(im, 34, 82, 64, 1, C["STEEL"])
    R(im, 40, 74, 3, 8, C["STEEL_DARK"])
    R(im, 88, 74, 3, 8, C["STEEL_DARK"])

    for x in (52, 66, 80, 94):
        rivet(im, x, 26)
        rivet(im, x, 50)
    im = outline(im)
    for act in range(1, 6):
        save(recolor(im, act), "boss_gunship_a%d.png" % act)


def make_tank():
    im = img(150, 96)

    # treads
    R(im, 6, 68, 138, 24, C["STEEL_DARKER"])
    R(im, 8, 70, 134, 4, C["STEEL_DARK"])
    for x in range(10, 140, 8):
        R(im, x, 86, 5, 4, C["STEEL_DARK"])
    for x in range(14, 134, 16):
        ImageDraw.Draw(im).ellipse([x, 74, x + 12, 88], fill=C["STEEL_DARK"])
        ImageDraw.Draw(im).ellipse([x + 2, 76, x + 10, 86], fill=C["STEEL"])
        PX(im, x + 5, 78, C["STEEL_LIGHT"])
        PX(im, x + 6, 79, C["STEEL_DARK"])

    # hull
    plate(im, 14, 44, 122, 28, C["OLIVE"], C["OLIVE_LIGHT"], C["OLIVE_DARK"], 3)
    plate(im, 8, 50, 22, 18, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 2)
    R(im, 22, 46, 100, 2, C["OLIVE_LIGHT"])
    for x in range(24, 128, 14):
        rivet(im, x, 48)
        rivet(im, x, 66)

    # turret
    plate(im, 48, 24, 66, 26, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 3)
    plate(im, 52, 26, 58, 10, C["OLIVE"], C["OLIVE_LIGHT"], C["OLIVE_DARK"], 2)
    R(im, 78, 20, 16, 8, C["STEEL_DARK"])
    R(im, 80, 21, 12, 4, C["STEEL"])
    PX(im, 84, 22, C["STEEL_LIGHT"])
    R(im, 96, 30, 9, 5, C["RED_DARK"])
    R(im, 97, 31, 7, 3, C["RED"])
    PX(im, 98, 31, C["RED_LIGHT"])

    # cannon
    R(im, 0, 34, 56, 10, C["STEEL_DARKER"])
    R(im, 0, 32, 8, 14, C["STEEL_DARK"])
    R(im, 0, 34, 3, 3, C["BLACK"])
    R(im, 0, 41, 3, 3, C["BLACK"])
    R(im, 12, 34, 3, 10, C["STEEL_DARK"])
    R(im, 28, 34, 3, 10, C["STEEL_DARK"])
    R(im, 6, 35, 42, 2, C["STEEL"])
    R(im, 50, 28, 8, 18, C["STEEL_DARK"])

    # AA gun on top
    R(im, 112, 16, 20, 4, C["STEEL_DARKER"])
    R(im, 116, 10, 3, 8, C["STEEL_DARK"])
    R(im, 124, 10, 3, 8, C["STEEL_DARK"])
    R(im, 110, 20, 6, 8, C["STEEL_DARK"])

    # antenna and front hazard
    R(im, 120, 4, 2, 14, C["STEEL_DARK"])
    PX(im, 120, 3, C["RED"])
    for x in range(16, 34, 6):
        R(im, x, 60, 4, 4, C["YELLOW"])

    im = outline(im)
    for act in range(1, 6):
        save(recolor(im, act), "boss_tank_a%d.png" % act)


def make_walker():
    im = img(150, 130)

    # rear leg
    seg(im, 98, 80, 118, 102, 12, C["STEEL_DARK"])
    seg(im, 118, 102, 106, 122, 10, C["STEEL_DARKER"])
    plate(im, 108, 94, 16, 16, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    plate(im, 94, 120, 28, 8, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    seg(im, 102, 82, 117, 98, 3, C["STEEL"])

    # front leg
    seg(im, 50, 80, 30, 104, 12, C["STEEL"])
    seg(im, 30, 104, 42, 122, 10, C["STEEL_DARK"])
    plate(im, 24, 96, 16, 16, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 2)
    plate(im, 30, 120, 28, 8, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 2)
    seg(im, 52, 82, 32, 100, 3, C["STEEL_LIGHT"])
    for x in (34, 44):
        R(im, x, 122, 4, 4, C["HAZARD"])

    # body
    plate(im, 36, 28, 80, 54, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 4)
    plate(im, 40, 30, 72, 18, C["OLIVE"], C["OLIVE_LIGHT"], C["OLIVE_DARK"], 3)
    R(im, 46, 34, 60, 2, C["OLIVE_LIGHT"])
    R(im, 42, 56, 16, 8, C["STEEL_DARKER"])
    R(im, 94, 56, 16, 8, C["STEEL_DARKER"])
    for x in range(48, 112, 12):
        rivet(im, x, 32)
        rivet(im, x, 70)

    # cockpit eye
    R(im, 54, 38, 22, 14, C["STEEL_DARKER"])
    R(im, 56, 40, 18, 10, (26, 22, 28, 255))
    R(im, 58, 43, 14, 3, C["RED_DARK"])
    R(im, 59, 43, 10, 2, C["RED"])
    R(im, 60, 43, 5, 1, C["RED_LIGHT"])

    # main cannon
    R(im, 0, 42, 58, 12, C["STEEL_DARKER"])
    R(im, 0, 40, 8, 16, C["STEEL_DARK"])
    R(im, 0, 44, 3, 3, C["BLACK"])
    R(im, 0, 51, 3, 3, C["BLACK"])
    R(im, 14, 42, 3, 12, C["STEEL_DARK"])
    R(im, 30, 42, 3, 12, C["STEEL_DARK"])
    R(im, 8, 44, 44, 2, C["STEEL"])
    R(im, 48, 36, 10, 22, C["STEEL_DARK"])

    # missile pod
    plate(im, 78, 12, 34, 22, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    for x in (82, 90, 98):
        R(im, x, 17, 8, 10, C["STEEL_DARKER"])
        R(im, x + 1, 18, 6, 8, C["BLACK"])
        R(im, x + 1, 18, 3, 3, C["RED_DARK"])
    # antenna
    R(im, 114, 4, 2, 16, C["STEEL_DARK"])
    PX(im, 114, 3, C["RED"])
    # hydraulic hoses
    R(im, 42, 82, 6, 10, C["STEEL_DARKER"])
    R(im, 96, 82, 6, 10, C["STEEL_DARKER"])

    im = outline(im)
    for act in range(1, 6):
        save(recolor(im, act), "boss_walker_a%d.png" % act)


# ---------------------------------------------------------------- tiles

def make_tiles():
    im = img(16, 16)
    R(im, 0, 0, 16, 16, C["DIRT"])
    for x, y in ((3, 7), (9, 6), (12, 11), (6, 12), (2, 14)):
        R(im, x, y, 2, 1, C["DIRT_DARK"])
        PX(im, x, y, C["DIRT_LIGHT"])
    R(im, 0, 0, 16, 5, C["GRASS"])
    R(im, 0, 0, 16, 2, C["GRASS_LIGHT"])
    R(im, 0, 4, 16, 1, C["GRASS_DARK"])
    for x in (1, 4, 7, 10, 14):
        R(im, x, 5, 1, 2, C["GRASS"])
    R(im, 0, 15, 16, 1, (70, 46, 34, 255))
    save(im, "tile_grass.png")

    im = img(16, 16)
    R(im, 0, 0, 16, 16, C["DIRT"])
    for x, y in ((2, 2), (8, 5), (12, 8), (5, 10), (10, 13), (14, 3)):
        R(im, x, y, 2, 1, C["DIRT_DARK"])
    R(im, 0, 0, 16, 1, (100, 66, 46, 255))
    R(im, 0, 15, 16, 1, (70, 46, 34, 255))
    save(im, "tile_dirt.png")

    im = img(16, 16)
    R(im, 0, 0, 16, 16, C["STEEL"])
    R(im, 0, 0, 16, 1, C["STEEL_LIGHT"])
    R(im, 0, 1, 16, 1, (150, 160, 174, 255))
    R(im, 0, 13, 16, 3, C["STEEL_DARK"])
    R(im, 0, 13, 16, 1, C["STEEL_DARKER"])
    for x in (3, 11):
        rivet(im, x, 3)
        rivet(im, x, 10)
    R(im, 7, 4, 1, 7, C["STEEL_DARK"])
    R(im, 8, 5, 1, 5, C["STEEL_LIGHT"])
    save(im, "tile_metal.png")

    im = img(16, 16)
    R(im, 0, 0, 16, 16, C["OLIVE_DARK"])
    R(im, 1, 1, 14, 14, C["OLIVE"])
    R(im, 1, 1, 14, 2, C["OLIVE_LIGHT"])
    R(im, 1, 13, 14, 2, (38, 66, 34, 255))
    R(im, 2, 2, 12, 1, C["SAND"])
    seg(im, 3, 12, 12, 3, 2, C["OLIVE_DARK"])
    seg(im, 3, 3, 12, 12, 2, C["OLIVE_DARK"])
    rivet(im, 2, 2)
    rivet(im, 12, 2)
    rivet(im, 2, 12)
    rivet(im, 12, 12)
    save(im, "tile_crate.png")

    im = img(16, 16)
    R(im, 0, 0, 16, 16, C["CONCRETE_DARK"])
    R(im, 1, 1, 14, 7, C["CONCRETE"])
    R(im, 1, 1, 14, 1, C["CONCRETE_LIGHT"])
    R(im, 1, 9, 14, 6, (92, 96, 106, 255))
    R(im, 1, 9, 14, 1, C["CONCRETE"])
    R(im, 0, 8, 16, 1, C["CONCRETE_DARK"])
    save(im, "tile_concrete.png")

    im = img(16, 16)
    for y in range(16):
        for x in range(16):
            c = C["YELLOW"] if ((x + y) // 5) % 2 == 0 else C["HAZARD"]
            PX(im, x, y, c)
    R(im, 0, 0, 16, 1, C["STEEL_DARK"])
    R(im, 0, 15, 16, 1, C["STEEL_DARK"])
    save(im, "tile_hazard.png")

    im = img(16, 16)
    R(im, 0, 0, 16, 16, C["STEEL_DARKER"])
    R(im, 1, 3, 14, 10, C["STEEL"])
    R(im, 1, 3, 14, 2, C["STEEL_LIGHT"])
    R(im, 1, 11, 14, 2, C["STEEL_DARK"])
    R(im, 4, 4, 2, 8, C["STEEL_LIGHT"])
    R(im, 12, 4, 1, 8, C["STEEL_DARK"])
    save(im, "tile_pipe.png")

    im = img(12, 20)
    R(im, 1, 1, 10, 18, C["RED_DARK"])
    R(im, 1, 1, 3, 18, C["RED"])
    R(im, 1, 1, 10, 2, C["RED_LIGHT"])
    R(im, 1, 6, 10, 2, C["STEEL_DARK"])
    R(im, 1, 13, 10, 2, C["STEEL_DARK"])
    R(im, 3, 8, 6, 4, C["YELLOW"])
    R(im, 4, 9, 1, 2, C["HAZARD"])
    R(im, 6, 9, 1, 2, C["HAZARD"])
    im = outline(im)
    save(im, "deco_barrel.png")

    im = img(26, 12)
    R(im, 0, 6, 26, 6, C["SAND_DARK"])
    R(im, 1, 3, 11, 6, C["SAND"])
    R(im, 12, 4, 13, 5, C["SAND"])
    R(im, 1, 3, 11, 1, C["WHITE"])
    R(im, 13, 4, 11, 1, (236, 220, 180, 255))
    R(im, 5, 7, 1, 2, C["SAND_DARK"])
    R(im, 17, 7, 1, 2, C["SAND_DARK"])
    im = outline(im)
    save(im, "deco_sandbag.png")

    im = img(16, 34)
    R(im, 3, 1, 2, 31, C["STEEL_DARK"])
    R(im, 3, 1, 1, 31, C["STEEL_LIGHT"])
    R(im, 1, 31, 9, 3, C["STEEL_DARKER"])
    R(im, 5, 3, 9, 7, C["RED"])
    R(im, 5, 3, 9, 1, C["RED_LIGHT"])
    R(im, 5, 3, 1, 7, C["RED_LIGHT"])
    R(im, 12, 5, 3, 5, C["RED_DARK"])
    R(im, 9, 5, 3, 3, C["RED_DARK"])
    save(im, "flag.png")


# ---------------------------------------------------------------- backgrounds

def lerp(a, b, t):
    return tuple(int(a[i] + (b[i] - a[i]) * t) for i in range(3))


def pixel_blob(im, cx, cy, rx, ry, base, light, rnd, density=0.82):
    for y in range(cy - ry, cy + ry, 2):
        t = (y - cy) / max(1, ry)
        w = int(rx * math.sqrt(max(0.0, 1.0 - t * t)))
        for x in range(cx - w, cx + w, 2):
            if rnd.random() < density:
                R(im, x, y, 2, 2, base)
                if rnd.random() < 0.18:
                    R(im, x, y, 2, 2, light)


def step_line(im, pts, color, w=2):
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        steps = int(max(abs(x1 - x0), abs(y1 - y0))) // 2 + 1
        for i in range(steps):
            t = i / max(1, steps - 1)
            x = int((x0 + (x1 - x0) * t) // 2 * 2)
            y = int((y0 + (y1 - y0) * t) // 2 * 2)
            R(im, x, y, w, 2, color)


def make_sky():
    im = img(480, 270)
    stops = [(0, (18, 24, 52)), (70, (34, 48, 92)), (140, (92, 62, 104)),
             (195, (204, 110, 88)), (270, (240, 160, 92))]
    for y in range(270):
        seg_i = 0
        while seg_i < len(stops) - 2 and y > stops[seg_i + 1][0]:
            seg_i += 1
        y0, c0 = stops[seg_i]
        y1, c1 = stops[seg_i + 1]
        c = lerp(c0, c1, (y - y0) / max(1, y1 - y0))
        R(im, 0, y, 480, 1, c + (255,))

    # hard two-pixel dithering at the colour bands
    for y in range(270):
        for by, bc in stops:
            if 0 < by < 270 and abs(y - by) <= 5:
                for x in range((y // 2) % 2, 480, 2):
                    PX(im, x, y, bc + (255,))

    # pixel clouds: flat bottoms, stepped tops
    def cloud(x, y, w):
        R(im, x, y + 6, w, 3, (42, 34, 62, 255))
        R(im, x + 4, y + 3, w - 8, 5, (54, 44, 76, 255))
        R(im, x + 12, y, w - 26, 4, (70, 56, 90, 255))
        R(im, x + 20, y - 2, w - 44, 3, (84, 68, 104, 255))
        R(im, x + 2, y + 9, w - 4, 2, (34, 28, 52, 255))
        for i in range(x + 10, x + w - 10, 9):
            PX(im, i, y + 2, (62, 50, 84, 255))
            PX(im, i + 3, y + 7, (50, 40, 70, 255))

    cloud(28, 96, 92)
    cloud(196, 84, 126)
    cloud(330, 118, 76)
    cloud(404, 92, 54)
    cloud(112, 132, 58)

    # sun with a dithered retro rim
    sun = img(84, 84)
    d = ImageDraw.Draw(sun)
    for r, c in ((32, (255, 150, 100, 255)), (26, (255, 190, 110, 255)),
                 (19, (255, 226, 150, 255)), (12, (255, 246, 210, 255))):
        d.ellipse([42 - r, 42 - r, 42 + r, 42 + r], fill=c)
    for i in range(0, 360, 3):
        a = i * math.pi / 180
        x = int(42 + math.cos(a) * 30)
        y = int(42 + math.sin(a) * 30)
        if (i // 3) % 2 == 0:
            PX(sun, x, y, (255, 190, 110, 255))
    im.alpha_composite(sun, (326, 90))

    # birds
    for x, y in ((88, 74), (102, 68), (286, 54)):
        R(im, x, y, 2, 1, (26, 22, 44, 255))
        R(im, x + 2, y - 1, 2, 1, (26, 22, 44, 255))
        R(im, x + 4, y, 2, 1, (26, 22, 44, 255))
    save(im, "bg_sky.png")


def make_far():
    im = img(2400, 270)
    base = (34, 42, 74, 255)
    dark = (25, 31, 58, 255)
    edge = (48, 60, 100, 255)
    window = (226, 132, 70, 255)
    R(im, 0, 206, 2400, 64, base)
    rnd = random.Random(23)

    # jagged mountain ridges, stepped every 2 px
    x = -30
    while x < 2400:
        w = rnd.randint(90, 190)
        h = rnd.randint(36, 96)
        pts = [(x, 208), (x + w // 3, 208 - h // 2), (x + w // 2, 208 - h),
               (x + w * 2 // 3, 208 - h // 3), (x + w, 208)]
        ImageDraw.Draw(im).polygon(pts, fill=base)
        step_line(im, pts, edge, 2)
        for yy in range(208 - h, 208, 4):
            for xx in range(x + 4, x + w - 4, 4):
                if rnd.random() < 0.20:
                    PX(im, xx, yy, dark)
        x += w + rnd.randint(24, 70)

    # distant treeline fills the horizon
    for x in range(0, 2400, 6):
        h = rnd.randint(4, 14)
        R(im, x, 206 - h, 6, h + 8, dark)
        if rnd.random() < 0.3:
            PX(im, x + 1, 205 - h, edge)

    # ruined industrial skyline
    for _ in range(30):
        x = rnd.randint(0, 2360)
        w = rnd.randint(12, 32)
        h = rnd.randint(38, 122)
        top = 206 - h
        R(im, x, top, w, h + 10, dark)
        R(im, x + 2, top - 4, w - 4, 4, base)
        R(im, x + 4, top - 7, max(2, w - 10), 3, dark)
        R(im, x + w - 3, top, 3, h, base)
        if rnd.random() < 0.55:
            R(im, x + w // 2, top - 14, 2, 10, dark)
            PX(im, x + w // 2, top - 15, (200, 84, 64, 255))
        for wy in range(top + 8, 200, 11):
            for wx in range(x + 4, x + w - 5, 7):
                if rnd.random() < 0.24:
                    R(im, wx, wy, 2, 2, window)

    # factory blocks, pipes and a crane
    for x in (180, 700, 1120, 1560, 1980, 2220):
        R(im, x, 158, 130, 52, dark)
        R(im, x, 154, 130, 5, base)
        for px in range(x + 12, x + 118, 26):
            R(im, px, 168, 10, 30, base)
            R(im, px + 2, 170, 6, 3, window)
        R(im, x + 40, 128, 8, 32, dark)
        R(im, x + 37, 124, 14, 5, base)
        for sx in range(x + 8, x + 126, 20):
            R(im, sx, 208, 3, 20, dark)
        # pixel smoke
        for sy in range(96, 124, 4):
            R(im, x + 39 + (sy // 4) % 3, sy, 8, 3, (56, 50, 70, 255))
            R(im, x + 42, sy + 1, 4, 1, (42, 38, 58, 255))

    R(im, 1560, 96, 4, 112, dark)
    R(im, 1516, 96, 48, 4, dark)
    R(im, 1516, 100, 2, 26, base)
    R(im, 1560, 70, 2, 26, dark)

    # haze at the base
    for y in range(196, 214):
        for x in range((y // 2) % 4, 2400, 4):
            if rnd.random() < 0.4:
                PX(im, x, y, (46, 48, 78, 255))
    save(im, "bg_far.png")


def make_mid():
    im = img(2800, 270)
    deep = (12, 26, 30, 255)
    dark = (19, 38, 38, 255)
    base = (28, 56, 48, 255)
    light = (44, 82, 64, 255)
    moss = (56, 104, 70, 255)
    ruin = (44, 54, 56, 255)
    ruin_light = (64, 78, 76, 255)
    R(im, 0, 206, 2800, 64, deep)
    rnd = random.Random(11)

    # continuous distant canopy wall
    for x in range(-40, 2860, 24):
        cy = rnd.randint(136, 158)
        pixel_blob(im, x, cy, rnd.randint(32, 48), rnd.randint(14, 22), deep, dark, rnd, 0.85)
    # emergent trees breaking the skyline
    for _ in range(12):
        x = rnd.randint(0, 2800)
        pixel_blob(im, x, rnd.randint(92, 126), rnd.randint(22, 38), rnd.randint(12, 20), deep, dark, rnd, 0.8)
    # mid canopy
    for x in range(-30, 2860, 26):
        cy = rnd.randint(158, 182)
        pixel_blob(im, x, cy, rnd.randint(28, 44), rnd.randint(14, 20), dark, base, rnd, 0.86)

    # stone ruins, arches and pipes read between the leaves
    for x in (140, 620, 1120, 1620, 2120, 2580):
        R(im, x, 96, 18, 124, ruin)
        R(im, x + 2, 92, 14, 6, ruin_light)
        R(im, x + 2, 100, 14, 3, dark)
        R(im, x + 2, 150, 14, 3, dark)
        R(im, x + 2, 190, 14, 3, dark)
        R(im, x + 24, 124, 16, 96, ruin)
        R(im, x + 26, 120, 12, 6, ruin_light)
        R(im, x + 40, 108, 44, 10, ruin)
        R(im, x + 42, 104, 40, 5, ruin_light)
        for yy in range(112, 216, 9):
            for xx in range(x + 4, x + 64, 8):
                if rnd.random() < 0.3:
                    PX(im, xx, yy, moss)
        R(im, x + 8, 130, 3, 50, dark)
        R(im, x + 30, 140, 3, 40, dark)

    for x in (980, 2140):
        for yy in (172, 184):
            R(im, x, yy, 240, 5, dark)
            R(im, x + 2, yy, 236, 1, base)
        for sx in range(x, x + 240, 40):
            R(im, sx, 166, 4, 30, dark)
            R(im, sx + 1, 166, 1, 30, base)

    # trunks
    for _ in range(42):
        x = rnd.randint(0, 2780)
        top = rnd.randint(150, 195)
        R(im, x, top, 4, 216 - top, dark)
        R(im, x + 1, top, 1, 216 - top, base)
        R(im, x - 8, top + 12, 10, 3, dark)
        R(im, x + 4, top + 26, 12, 3, dark)
        R(im, x - 6, top + 10, 3, 3, base)

    # foreground canopy
    for x in range(-20, 2860, 30):
        cy = rnd.randint(186, 204)
        pixel_blob(im, x, cy, rnd.randint(24, 38), rnd.randint(12, 18), base, light, rnd, 0.85)

    # ferns and undergrowth
    for _ in range(120):
        x = rnd.randint(0, 2800)
        y = rnd.randint(196, 216)
        for i in range(rnd.randint(3, 6)):
            R(im, x + i * 2, y - i, 2, 2 + i * 2, moss if i % 2 else base)

    # hanging vines
    for _ in range(120):
        x = rnd.randint(0, 2800)
        y = rnd.randint(140, 200)
        h = rnd.randint(6, 28)
        R(im, x, y, 1, h, (38, 70, 54, 255))
        PX(im, x, y + h, (48, 88, 62, 255))

    # speckle the base
    for y in range(206, 270, 2):
        for x in range((y // 2) % 4, 2800, 4):
            if rnd.random() < 0.22:
                PX(im, x, y, (16, 32, 34, 255))
    save(im, "bg_mid.png")


# ---------------------------------------------------------------- effects

def make_effects():
    im = img(14, 12)
    cx, cy = 4, 6
    for r, c in ((7, C["FIRE_R"]), (5, C["FIRE_O"]), (3, C["FIRE_Y"]), (1, C["WHITE"])):
        ImageDraw.Draw(im).ellipse([cx - r, cy - r, cx + r, cy + r], fill=c)
    for dx, dy in ((11, 1), (12, 6), (10, 10), (-1, 0), (0, 11)):
        PX(im, dx, dy, C["FIRE_O"])
    save(im, "fx_flash.png")

    sizes = [7, 12, 16, 15, 12]
    for f in range(5):
        rnd = random.Random(140 + f)
        im = img(44, 44)
        cx = cy = 22
        base = sizes[f]
        if f < 4:
            layers = [(C["FIRE_D"], 1.0, 9), (C["FIRE_R"], 0.74, 8),
                      (C["FIRE_O"], 0.5, 7), (C["FIRE_Y"], 0.28, 5)]
            if f >= 2:
                layers = layers[:2]
            for color, scale, count in layers:
                for i in range(count):
                    ang = rnd.random() * math.tau
                    dist = rnd.random() * base * 0.55
                    r = base * scale * (0.45 + rnd.random() * 0.6)
                    x = cx + math.cos(ang) * dist
                    y = cy + math.sin(ang) * dist * 0.85
                    ImageDraw.Draw(im).ellipse([x - r, y - r * 0.9, x + r, y + r * 0.9], fill=color)
            if f < 2:
                R(im, cx - 4, cy - 4, 8, 8, C["FIRE_Y"])
                R(im, cx - 2, cy - 2, 4, 4, C["WHITE"])
        if f >= 2:
            for i in range(10 + f * 4):
                ang = rnd.random() * math.tau
                dist = base * (0.8 + rnd.random() * 0.7)
                r = 2 + rnd.random() * (4 + f)
                x = cx + math.cos(ang) * dist
                y = cy + math.sin(ang) * dist * 0.8
                ImageDraw.Draw(im).ellipse(
                    [x - r, y - r, x + r, y + r],
                    fill=C["SMOKE_DARK"] if f == 4 else C["SMOKE"])
        for i in range(8):
            ang = rnd.random() * math.tau
            dist = base + rnd.randint(4, 12)
            x = cx + math.cos(ang) * dist
            y = cy + math.sin(ang) * dist
            PX(im, x, y, C["FIRE_O"] if f < 3 else C["FIRE_R"])
        save(im, "fx_explosion%d.png" % f)

    im = img(9, 3)
    R(im, 0, 1, 6, 1, C["FIRE_O"])
    R(im, 4, 0, 4, 3, C["FIRE_Y"])
    PX(im, 8, 1, C["WHITE"])
    save(im, "fx_bullet.png")

    im = img(7, 5)
    R(im, 1, 1, 5, 3, C["RED_DARK"])
    R(im, 2, 1, 3, 2, C["RED"])
    PX(im, 3, 1, C["WHITE"])
    save(im, "fx_ebullet.png")

    im = img(16, 7)
    R(im, 4, 1, 10, 5, C["STEEL"])
    R(im, 4, 1, 10, 1, C["STEEL_LIGHT"])
    R(im, 2, 2, 4, 3, C["RED"])
    PX(im, 2, 2, C["RED_LIGHT"])
    R(im, 14, 2, 2, 3, C["STEEL_DARK"])
    R(im, 0, 2, 3, 3, C["FIRE_O"])
    PX(im, 0, 1, C["FIRE_Y"])
    save(im, "fx_missile.png")

    im = img(3, 3)
    R(im, 0, 0, 3, 3, C["GOLD"])
    PX(im, 0, 0, C["FIRE_Y"])
    save(im, "fx_shell.png")

    im = img(12, 8)
    for x, y, s in ((0, 3, 4), (3, 1, 5), (7, 2, 4), (5, 5, 4)):
        ImageDraw.Draw(im).ellipse([x, y, x + s, y + s], fill=C["SMOKE"])
    save(im, "fx_dust.png")

    im = img(48, 20)
    d = ImageDraw.Draw(im)
    for r, c in ((20, C["FIRE_R"]), (16, C["FIRE_O"]), (11, C["FIRE_Y"])):
        d.arc([24 - r, 10 - r, 24 + r, 10 + r], 190, 350, fill=c, width=3)
    save(im, "fx_shockwave.png")

    im = img(4, 4)
    R(im, 1, 0, 2, 4, C["FIRE_Y"])
    R(im, 0, 1, 4, 2, C["FIRE_Y"])
    PX(im, 1, 1, C["WHITE"])
    save(im, "fx_spark.png")

    save(star(12, C["RED"], C["OUTLINE"]), "hud_hp.png")

    im = img(10, 10)
    R(im, 2, 3, 6, 5, C["SKIN"])
    R(im, 1, 1, 8, 3, C["RED"])
    R(im, 1, 2, 8, 1, C["RED_DARK"])
    PX(im, 6, 4, C["OUTLINE"])
    PX(im, 7, 4, C["OUTLINE"])
    R(im, 2, 8, 6, 1, C["SKIN_MID"])
    im = outline(im)
    save(im, "hud_try.png")

    im = img(10, 10)
    R(im, 3, 1, 4, 6, C["GOLD"])
    R(im, 3, 1, 2, 2, C["FIRE_Y"])
    R(im, 3, 7, 4, 2, C["GOLD_DARK"])
    save(im, "hud_ammo.png")

    im = img(8, 8)
    for y in range(8):
        w = 3 + y if y < 4 else 3 + (7 - y)
        R(im, 1, y, w, 1, C["GOLD"])
    save(im, "cursor.png")


# ---------------------------------------------------------------- previews

def previews():
    sheet = img(900, 760)
    R(sheet, 0, 0, 900, 760, (28, 28, 38, 255))
    x, y = 10, 10
    for i, frame in enumerate(("idle", "run0", "run1", "run2", "run3", "jump", "shoot", "aimup")):
        im = Image.open(os.path.join(ASSETS, "player_%s.png" % frame))
        sheet.alpha_composite(im.resize((im.width * 3, im.height * 3), Image.NEAREST),
                              (x + (i % 8) * 130, y))
    x, y = 10, 180
    for i, name in enumerate(("grunt_a1_walk0", "grunt_a1_walk1", "grunt_a1_shoot", "turret_a1", "drone_a1")):
        im = Image.open(os.path.join(ASSETS, name + ".png"))
        sheet.alpha_composite(im.resize((im.width * 3, im.height * 3), Image.NEAREST),
                              (x + (i % 5) * 150, y))
    boss_sheet = img(720, 560)
    R(boss_sheet, 0, 0, 720, 560, (28, 28, 38, 255))
    for i, name in enumerate(("boss_gunship_a2", "boss_tank_a3", "boss_walker_a4", "boss_mammoth_a5")):
        im = Image.open(os.path.join(ASSETS, name + ".png"))
        boss_sheet.alpha_composite(im.resize((im.width * 2, im.height * 2), Image.NEAREST),
                                   (10 + (i % 2) * 350, 10 + (i // 2) * 275))
    boss_sheet.save(os.path.join(SCREENS, "preview_bosses.png"))
    tx, ty = 360, 340
    for i, name in enumerate(("tile_grass", "tile_dirt", "tile_metal", "tile_crate",
                              "tile_concrete", "tile_hazard", "tile_pipe")):
        im = Image.open(os.path.join(ASSETS, name + ".png"))
        sheet.alpha_composite(im.resize((64, 64), Image.NEAREST), (tx + (i % 4) * 72, ty + (i // 4) * 72))
    for i, name in enumerate(("fx_explosion0", "fx_explosion2", "fx_explosion4", "fx_flash",
                              "fx_shockwave", "deco_barrel", "deco_sandbag", "logo")):
        im = Image.open(os.path.join(ASSETS, name + ".png"))
        sc = 2 if name != "logo" else 1
        sheet.alpha_composite(im.resize((im.width * sc, im.height * sc), Image.NEAREST),
                              (10 + i * 110, 620))
    sheet.save(os.path.join(SCREENS, "preview_sprites.png"))

    bg = Image.open(os.path.join(ASSETS, "bg_sky.png")).copy()
    for name, yy in (("bg_far", 0), ("bg_mid", 0)):
        bg.alpha_composite(Image.open(os.path.join(ASSETS, name + ".png")).crop((0, 0, 480, 270)), (0, yy))
    bg.save(os.path.join(SCREENS, "preview_scene.png"))


def main():
    os.makedirs(ASSETS, exist_ok=True)
    os.makedirs(SCREENS, exist_ok=True)
    make_font()
    make_logo()
    make_player()
    make_grunt()
    make_turret()
    make_drone()
    make_boss()
    make_gunship()
    make_tank()
    make_walker()
    make_tiles()
    make_sky()
    make_far()
    make_mid()
    make_effects()
    previews()
    print("assets written:", len(os.listdir(ASSETS)))


if __name__ == "__main__":
    main()
