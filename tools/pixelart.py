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
    6: {  # The Iron Mammoth - reliquary brass and ash
        "armor": (150, 112, 52, 255),
        "armor_light": (224, 188, 110, 255),
        "armor_dark": (92, 64, 32, 255),
        "armor_darker": (60, 40, 22, 255),
        "plate": (78, 82, 92, 255),
        "plate_light": (142, 148, 158, 255),
        "plate_dark": (44, 48, 58, 255),
        "plate_mid": (62, 66, 76, 255),
        "visor": (255, 224, 150, 255),
        "visor_dark": (180, 138, 68, 255),
        "steel": (112, 106, 100, 255),
        "steel_light": (182, 174, 164, 255),
        "steel_dark": (64, 60, 58, 255),
        "steel_darker": (38, 36, 36, 255),
        "glass": (18, 14, 12, 255),
        "leather": (68, 48, 34, 255),
        "face": (108, 86, 66, 255),
        "glow_light": (255, 236, 160, 255),
        "glow": (244, 170, 64, 255),
        "glow_dark": (190, 92, 36, 255),
        "glow_darker": (110, 42, 24, 255),
    },
    7: {  # What Rises Next - black glass and cyan
        "armor": (42, 106, 126, 255),
        "armor_light": (126, 226, 238, 255),
        "armor_dark": (22, 62, 80, 255),
        "armor_darker": (12, 38, 52, 255),
        "plate": (34, 68, 86, 255),
        "plate_light": (86, 158, 176, 255),
        "plate_dark": (20, 42, 56, 255),
        "plate_mid": (28, 54, 70, 255),
        "visor": (210, 255, 255, 255),
        "visor_dark": (86, 190, 204, 255),
        "steel": (96, 120, 132, 255),
        "steel_light": (172, 208, 216, 255),
        "steel_dark": (54, 72, 84, 255),
        "steel_darker": (26, 38, 48, 255),
        "glass": (6, 14, 22, 255),
        "leather": (26, 52, 64, 255),
        "face": (42, 86, 98, 255),
        "glow_light": (230, 255, 255, 255),
        "glow": (120, 240, 250, 255),
        "glow_dark": (58, 168, 194, 255),
        "glow_darker": (22, 90, 120, 255),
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
    for act in range(1, 8):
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
    for act in range(1, 8):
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
    for act in range(1, 8):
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


# ---------------------------------------------------------------- expansion bosses

def E(im, box, fill):
    ImageDraw.Draw(im).ellipse([int(v) for v in box], fill=fill)


def POLY(im, pts, fill):
    ImageDraw.Draw(im).polygon([(int(x), int(y)) for x, y in pts], fill=fill)


def ARC(im, box, a0, a1, fill, width=2):
    ImageDraw.Draw(im).arc([int(v) for v in box], a0, a1, fill=fill, width=width)


def LINE(im, pts, fill, width=1):
    ImageDraw.Draw(im).line([(int(x), int(y)) for x, y in pts], fill=fill, width=width)


def finish_boss(im, name):
    save(outline(im), name)


def make_old_mule():
    im = img(104, 84)
    plate(im, 27, 68, 62, 12, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    plate(im, 17, 74, 15, 8, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    plate(im, 82, 74, 15, 8, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    plate(im, 42, 52, 36, 20, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 3)
    for x in range(48, 76, 6):
        R(im, x, 64, 4, 3, C["YELLOW"])
    # turret housing
    plate(im, 42, 18, 46, 36, C["OLIVE"], C["OLIVE_LIGHT"], C["OLIVE_DARK"], 4)
    plate(im, 48, 22, 18, 12, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    # twin coastal barrels pointing left
    for y in (24, 40):
        R(im, 0, y, 48, 9, C["STEEL_DARKER"])
        R(im, 0, y, 7, 9, C["STEEL_DARK"])
        R(im, 8, y + 1, 38, 2, C["STEEL"])
        R(im, 3, y + 2, 3, 2, C["BLACK"])
        R(im, 3, y + 5, 3, 2, C["BLACK"])
        R(im, 22, y, 3, 9, C["STEEL_DARK"])
        R(im, 38, y, 2, 9, C["STEEL_DARK"])
    # loader arm and shell hoist on the right
    seg(im, 86, 40, 96, 30, 5, C["STEEL_DARK"])
    seg(im, 96, 30, 98, 14, 4, C["STEEL"])
    plate(im, 88, 6, 16, 12, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    R(im, 95, 2, 5, 6, C["GOLD"])
    R(im, 96, 2, 2, 2, C["FIRE_Y"])
    R(im, 61, 30, 8, 4, C["RED"])
    PX(im, 62, 31, C["RED_LIGHT"])
    rivet(im, 46, 48)
    rivet(im, 82, 48)
    finish_boss(im, "boss_old_mule.png")


def make_stonemason():
    im = img(104, 104)
    # crane walker legs
    seg(im, 40, 66, 30, 92, 10, C["STEEL_DARK"])
    seg(im, 30, 92, 36, 100, 8, C["STEEL"])
    seg(im, 66, 66, 78, 92, 10, C["STEEL_DARKER"])
    seg(im, 78, 92, 72, 100, 8, C["STEEL_DARK"])
    plate(im, 22, 96, 24, 7, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    plate(im, 62, 96, 24, 7, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    # torso
    plate(im, 30, 40, 50, 34, C["CONCRETE"], C["CONCRETE_LIGHT"], C["CONCRETE_DARK"], 4)
    plate(im, 34, 44, 42, 12, C["OLIVE"], C["OLIVE_LIGHT"], C["OLIVE_DARK"], 2)
    plate(im, 36, 18, 28, 22, C["OLIVE_DARK"], C["OLIVE"], C["CONCRETE_DARKER"] if "CONCRETE_DARKER" in C else C["CONCRETE_DARK"], 3)
    R(im, 40, 24, 18, 5, C["CYAN_DARK"])
    R(im, 42, 25, 12, 3, C["CYAN"])
    R(im, 43, 25, 4, 1, C["WHITE"])
    # main boom and hydraulic chisel (left)
    seg(im, 48, 42, 20, 27, 7, C["STEEL_DARK"])
    seg(im, 48, 42, 30, 31, 3, C["STEEL_LIGHT"])
    plate(im, 6, 24, 18, 24, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 3)
    R(im, 10, 48, 8, 10, C["STEEL_DARKER"])
    R(im, 11, 48, 6, 4, C["YELLOW"])
    R(im, 12, 58, 4, 12, C["STEEL_DARK"])
    R(im, 11, 64, 6, 4, C["YELLOW"])
    PX(im, 13, 71, C["STEEL_LIGHT"])
    # slab hook on the right
    seg(im, 80, 42, 94, 33, 5, C["STEEL_DARK"])
    R(im, 78, 36, 18, 3, C["STEEL"])
    seg(im, 94, 34, 94, 50, 2, C["STEEL_DARK"])
    plate(im, 84, 52, 19, 34, C["CONCRETE"], C["CONCRETE_LIGHT"], C["CONCRETE_DARK"], 2)
    R(im, 89, 58, 7, 2, C["CONCRETE_DARK"])
    R(im, 87, 68, 12, 2, C["CONCRETE_DARK"])
    R(im, 91, 74, 8, 2, C["CONCRETE_DARK"])
    # exhaust and rivets
    R(im, 62, 34, 6, 12, C["STEEL_DARKER"])
    R(im, 62, 32, 6, 3, C["STEEL_DARK"])
    for x in (36, 68, 76):
        rivet(im, x, 56)
        rivet(im, x, 68)
    finish_boss(im, "boss_stonemason.png")


def make_echo_hound():
    im = img(88, 56)
    # legs
    for x0, x1, c in ((26, 12, C["STEEL_DARK"]), (34, 22, C["STEEL_DARKER"]),
                      (58, 72, C["STEEL_DARK"]), (66, 80, C["STEEL_DARKER"])):
        seg(im, x0, 34, x1, 50, 5, c)
        R(im, x1 - 4, 48, 9, 5, C["STEEL_DARKER"])
    # body shell
    plate(im, 24, 16, 42, 24, C["OLIVE"], C["OLIVE_LIGHT"], C["OLIVE_DARK"], 4)
    R(im, 30, 28, 28, 5, C["RED_DARK"])
    R(im, 34, 29, 18, 2, C["RED"])
    R(im, 38, 20, 20, 3, C["OLIVE_LIGHT"])
    # speaker jaw
    POLY(im, [(24, 18), (8, 12), (8, 42), (24, 36)], C["STEEL_DARK"])
    POLY(im, [(22, 22), (11, 17), (11, 37), (22, 32)], C["STEEL_DARKER"])
    E(im, (12, 21, 21, 33), C["BLACK"])
    for r in (8, 5):
        ARC(im, (14 - r // 2, 27 - r, 14 + r, 27 + r), 100, 260, C["STEEL"], 1)
    # sensor eye and antenna
    plate(im, 28, 8, 14, 9, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    R(im, 31, 11, 8, 3, C["RED"])
    R(im, 32, 11, 3, 1, C["RED_LIGHT"])
    R(im, 52, 2, 2, 14, C["STEEL_DARK"])
    PX(im, 52, 1, C["RED"])
    # cassette reel / recorder on the back
    E(im, (48, 22, 62, 36), C["GOLD_DARK"])
    E(im, (50, 24, 60, 34), C["STEEL_DARKER"])
    E(im, (53, 27, 57, 31), C["GOLD"])
    for dx, dy in ((0, 0), (4, 4), (4, -4), (-4, 4)):
        PX(im, 55 + dx, 29 + dy, C["STEEL_LIGHT"])
    # grille slits
    for x in (64, 68, 72):
        R(im, x, 24, 2, 8, C["STEEL_DARKER"])
    finish_boss(im, "boss_echo_hound.png")


def make_listener():
    im = img(144, 128)
    # cliff-top base and cables
    plate(im, 22, 108, 100, 18, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 4)
    for x in range(30, 114, 12):
        rivet(im, x, 112)
        R(im, x, 118, 4, 4, C["YELLOW"] if ((x // 12) % 2 == 0) else C["HAZARD"])
    # central column
    plate(im, 58, 76, 28, 38, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 3)
    for y in range(82, 108, 6):
        R(im, 62, y, 20, 2, C["STEEL_DARK"])
    # six dish arms + dishes
    dishes = [(30, 32, 15), (114, 32, 15), (20, 68, 13), (124, 68, 13), (40, 92, 12), (104, 92, 12)]
    for cx, cy, r in dishes:
        seg(im, 72, 74, cx, cy, 5, C["STEEL_DARK"])
        seg(im, 72, 74, cx, cy, 1, C["STEEL"])
    for cx, cy, r in dishes:
        E(im, (cx - r, cy - r, cx + r, cy + r), C["STEEL_DARKER"])
        E(im, (cx - r + 3, cy - r + 3, cx + r - 3, cy + r - 3), C["STEEL"])
        E(im, (cx - r + 6, cy - r + 5, cx + r - 5, cy + r - 4), C["STEEL_DARK"])
        ARC(im, (cx - r + 2, cy - r + 2, cx + r - 2, cy + r - 2), 190, 310, C["STEEL_LIGHT"], 2)
        seg(im, cx, cy, cx + (3 if cx > 72 else -3), cy - (r + 7), 2, C["STEEL_LIGHT"])
        PX(im, cx + (3 if cx > 72 else -3), cy - (r + 8), C["RED_LIGHT"])
    # central microphone ear / bell
    E(im, (46, 46, 98, 98), C["STEEL_DARKER"])
    E(im, (50, 50, 94, 94), C["GOLD_DARK"])
    E(im, (56, 56, 88, 88), C["STEEL_DARK"])
    E(im, (62, 62, 82, 82), C["BLACK"])
    ARC(im, (52, 52, 92, 92), 200, 330, C["STEEL_LIGHT"], 2)
    E(im, (67, 67, 77, 77), C["CYAN"])
    E(im, (70, 70, 74, 74), C["WHITE"])
    for a in range(0, 360, 45):
        ang = math.radians(a)
        PX(im, 72 + math.cos(ang) * 18, 72 + math.sin(ang) * 18, C["GOLD"])
    # bell clapper and red warning lights
    R(im, 70, 96, 4, 8, C["GOLD"])
    E(im, (66, 102, 78, 114), C["GOLD_DARK"])
    for x, y in ((28, 100), (44, 118), (100, 118), (116, 100)):
        E(im, (x - 3, y - 3, x + 3, y + 3), C["RED_DARK"])
        E(im, (x - 1, y - 1, x + 1, y + 1), C["RED_LIGHT"])
    finish_boss(im, "boss_listener.png")


def make_parrot():
    im = img(112, 80)
    # wheels
    for cx in (24, 78):
        E(im, (cx - 11, 55, cx + 11, 77), C["STEEL_DARKER"])
        E(im, (cx - 7, 59, cx + 7, 73), C["STEEL_DARK"])
        E(im, (cx - 3, 63, cx + 3, 69), C["STEEL"])
    # chassis
    plate(im, 10, 46, 92, 17, C["OLIVE"], C["OLIVE_LIGHT"], C["OLIVE_DARK"], 3)
    # cab on the left
    plate(im, 12, 24, 28, 24, C["OLIVE_DARK"], C["OLIVE"], C["OLIVE_DARK"], 3)
    R(im, 16, 28, 18, 10, C["STEEL_DARK"])
    R(im, 18, 30, 14, 6, C["CYAN_DARK"])
    R(im, 19, 30, 5, 2, C["CYAN"])
    R(im, 14, 42, 22, 3, C["RED"])
    # horn array on the bed
    plate(im, 50, 30, 48, 16, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    for i, x in enumerate((58, 72, 86)):
        POLY(im, [(x, 30), (x + 10, 34), (x + 10, 42), (x, 46)], C["GOLD_DARK"])
        POLY(im, [(x + 2, 33), (x + 8, 36), (x + 8, 40), (x + 2, 43)], C["BLACK"])
        E(im, (x + 9, 35, x + 13, 41), C["STEEL"])
    # flak mount, barrels pointing up-left
    plate(im, 66, 14, 22, 16, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 3)
    seg(im, 70, 18, 52, 6, 4, C["STEEL_DARKER"])
    seg(im, 78, 18, 62, 4, 4, C["STEEL_DARKER"])
    R(im, 56, 34, 6, 4, C["RED"])
    # mast and warning stripe
    R(im, 94, 4, 2, 20, C["STEEL_DARK"])
    PX(im, 94, 3, C["RED_LIGHT"])
    for x in range(20, 100, 10):
        R(im, x, 52, 5, 2, C["YELLOW"])
    finish_boss(im, "boss_parrot.png")


def make_rough_draft():
    im = img(72, 88)
    # uneven legs
    seg(im, 26, 58, 20, 76, 8, C["OLIVE_DARK"])
    seg(im, 20, 76, 16, 84, 8, C["STEEL_DARKER"])
    seg(im, 44, 56, 50, 74, 8, C["OLIVE_DARK"])
    seg(im, 50, 74, 52, 84, 9, C["STEEL_DARKER"])
    plate(im, 10, 82, 18, 5, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 1)
    plate(im, 44, 82, 20, 5, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 1)
    # torso
    plate(im, 20, 38, 36, 26, C["OLIVE_DARK"], C["OLIVE"], C["OLIVE_DARK"], 4)
    R(im, 26, 46, 22, 8, C["STEEL_DARK"])
    R(im, 30, 48, 14, 4, C["RED_DARK"])
    # asymmetric arm and crude rifle
    seg(im, 22, 44, 10, 52, 7, C["OLIVE"])
    R(im, 0, 50, 28, 6, C["STEEL_DARKER"])
    R(im, 0, 50, 4, 6, C["BLACK"])
    R(im, 12, 56, 4, 8, C["STEEL_DARK"])
    # head, tilted and unfinished
    POLY(im, [(24, 12), (54, 8), (58, 32), (32, 40), (22, 30)], C["SKIN_DARK"])
    POLY(im, [(28, 16), (50, 12), (52, 28), (32, 34)], C["FACE_WRONG"] if False else C["SKIN_MID"])
    POLY(im, [(44, 14), (58, 12), (58, 32), (46, 34)], C["STEEL_DARK"])
    E(im, (30, 22, 39, 28), C["BLACK"])
    E(im, (32, 23, 38, 27), C["RED"])
    PX(im, 34, 24, C["WHITE"])
    R(im, 43, 21, 9, 5, C["STEEL_DARKER"])
    R(im, 45, 23, 5, 2, C["RED_DARK"])
    R(im, 32, 33, 14, 2, C["OUTLINE"])
    # oily rag bandana tied wrong
    POLY(im, [(20, 18), (58, 10), (60, 18), (24, 27), (20, 26)], C["RED_DARK"])
    POLY(im, [(22, 19), (56, 12), (57, 16), (24, 24)], C["RED"])
    POLY(im, [(20, 20), (8, 28), (6, 44), (14, 38), (14, 28)], C["RED_DARK"])
    R(im, 8, 34, 3, 10, C["FIRE_D"] if False else C["RED_DARK"])
    # seams and frayed edges
    for x, y in ((24, 42), (48, 40), (24, 56), (54, 58)):
        PX(im, x, y, C["STEEL_LIGHT"])
    PX(im, 10, 50, C["RED_DARK"])
    finish_boss(im, "boss_rough_draft.png")


def make_cinder():
    im = img(116, 92)
    # six legs
    for side in (-1, 1):
        for i, dx in enumerate((-26, 0, 26)):
            x0 = 58 + dx
            x1 = x0 + (-18 if side < 0 else 18)
            y1 = 66 + i * 4
            seg(im, x0, 48, x1, y1, 5, C["STEEL_DARK"] if side < 0 else C["STEEL_DARKER"])
            seg(im, x1, y1, x1 + (-4 if side < 0 else 4), 84, 4, C["STEEL_DARKER"])
            plate(im, x1 - 5 + (-4 if side < 0 else 4), 82, 10, 5, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 1)
    # boiler body
    plate(im, 32, 20, 56, 36, C["RED_DARK"], C["RED"], C["RED_DARK"], 5)
    plate(im, 38, 16, 44, 14, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 3)
    for x in range(44, 76, 8):
        R(im, x, 20, 4, 4, C["FIRE_O"])
    # hazard chest band
    for x in range(36, 84, 8):
        R(im, x, 38, 4, 5, C["YELLOW"])
        R(im, x, 43, 4, 2, C["HAZARD"])
    # gauge
    E(im, (48, 26, 62, 40), C["STEEL_DARKER"])
    E(im, (50, 28, 60, 38), C["WHITE"])
    R(im, 55, 30, 1, 5, C["RED"])
    PX(im, 57, 32, C["BLACK"])
    # foam cannon on the left
    R(im, 0, 32, 36, 12, C["STEEL_DARKER"])
    R(im, 0, 30, 8, 16, C["STEEL_DARK"])
    R(im, 0, 34, 3, 3, C["BLACK"])
    R(im, 0, 39, 3, 3, C["BLACK"])
    R(im, 10, 33, 24, 2, C["STEEL_LIGHT"])
    E(im, (30, 30, 42, 46), C["CYAN_DARK"])
    E(im, (33, 33, 39, 43), C["CYAN"])
    R(im, 34, 34, 3, 3, C["WHITE"])
    # hose coils on the right
    ARC(im, (78, 20, 112, 56), 280, 110, C["STEEL_DARKER"], 4)
    ARC(im, (84, 26, 106, 50), 290, 100, C["STEEL_DARK"], 3)
    R(im, 88, 46, 16, 4, C["RED_LIGHT"])
    # beacon and top valve
    R(im, 58, 6, 10, 8, C["STEEL_DARK"])
    R(im, 60, 3, 6, 5, C["RED"])
    PX(im, 61, 4, C["RED_LIGHT"])
    R(im, 42, 8, 8, 8, C["STEEL_DARK"])
    R(im, 76, 8, 8, 8, C["STEEL_DARK"])
    for x in (36, 82):
        rivet(im, x, 24)
        rivet(im, x, 50)
    finish_boss(im, "boss_cinder.png")


def make_press9():
    im = img(92, 96)
    # base and bed
    plate(im, 6, 72, 80, 20, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 4)
    plate(im, 18, 68, 56, 8, C["CONCRETE_DARK"], C["CONCRETE"], C["STEEL_DARKER"], 2)
    for x in range(22, 70, 8):
        R(im, x, 76, 4, 6, C["YELLOW"] if (x // 8) % 2 == 0 else C["HAZARD"])
    # pillars
    plate(im, 12, 18, 14, 56, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    plate(im, 66, 18, 14, 56, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    for y in range(28, 66, 10):
        rivet(im, 16, y)
        rivet(im, 70, y)
    # crown
    plate(im, 8, 8, 76, 22, C["OLIVE_DARK"], C["OLIVE"], C["OLIVE_DARK"], 4)
    plate(im, 30, 12, 32, 10, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    # hydraulic ram
    R(im, 38, 30, 16, 10, C["STEEL_DARKER"])
    R(im, 42, 30, 8, 18, C["STEEL_LIGHT"])
    R(im, 40, 38, 12, 3, C["STEEL_DARK"])
    # die head with hazard edge
    plate(im, 24, 48, 44, 18, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 4)
    for x in range(28, 64, 8):
        R(im, x, 60, 5, 4, C["YELLOW"])
    R(im, 30, 54, 32, 2, C["STEEL_LIGHT"])
    R(im, 42, 42, 8, 8, C["STEEL_DARK"])
    # warning beacon and sparks
    R(im, 44, 2, 4, 7, C["STEEL_DARK"])
    E(im, (40, 0, 52, 8), C["RED_DARK"])
    E(im, (42, 1, 50, 7), C["RED_LIGHT"])
    PX(im, 46, 2, C["WHITE"])
    for x, y in ((18, 44), (72, 40), (24, 60)):
        R(im, x, y, 2, 2, C["FIRE_O"])
    finish_boss(im, "boss_press9.png")


def make_registrar():
    im = img(92, 102)
    # hover skirt / thruster
    POLY(im, [(30, 78), (62, 78), (68, 94), (24, 94)], C["STEEL_DARK"])
    R(im, 26, 92, 40, 4, C["STEEL_DARKER"])
    E(im, (36, 92, 56, 100), C["CYAN_DARK"])
    E(im, (41, 94, 51, 99), C["CYAN"])
    # cabinet body
    plate(im, 20, 40, 52, 40, C["BROWN_DARK"], C["BROWN"], C["OUTLINE"], 4)
    for i, y in enumerate((46, 56, 66)):
        plate(im, 24, y, 44, 8, C["BROWN_DARK"], C["BROWN_LIGHT"], C["BROWN_DARK"], 2)
        R(im, 40, y + 3, 12, 2, C["GOLD"])
        R(im, 44, y + 2, 4, 4, C["GOLD_DARK"])
    # tall head / eye lantern
    plate(im, 30, 12, 32, 28, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 4)
    E(im, (36, 18, 56, 38), C["GOLD_DARK"])
    E(im, (39, 21, 53, 35), C["WHITE"])
    E(im, (43, 25, 49, 31), C["CYAN_DARK"])
    E(im, (45, 27, 47, 29), C["OUTLINE"])
    R(im, 44, 6, 4, 7, C["STEEL_DARK"])
    E(im, (40, 2, 52, 10), C["RED_DARK"])
    R(im, 46, 8, 4, 4, C["GOLD"])
    # arms: stamp on the left, paper scroll on the right
    seg(im, 22, 50, 8, 58, 6, C["STEEL_DARK"])
    plate(im, 2, 52, 14, 14, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    R(im, 4, 66, 10, 5, C["RED_DARK"])
    R(im, 6, 71, 6, 3, C["RED"])
    seg(im, 70, 48, 82, 40, 6, C["STEEL_DARK"])
    plate(im, 76, 32, 14, 16, C["WHITE"], C["WHITE"], C["SAND_DARK"], 2)
    R(im, 80, 36, 6, 2, C["CONCRETE_DARK"])
    R(im, 80, 40, 4, 2, C["CONCRETE_DARK"])
    # loose papers
    for x, y in ((10, 36), (74, 56), (18, 70)):
        R(im, x, y, 8, 6, C["WHITE"])
        R(im, x + 1, y + 2, 5, 1, C["CONCRETE_DARK"])
    finish_boss(im, "boss_registrar.png")


def make_tailor():
    im = img(86, 106)
    # slim legs and pointed feet
    seg(im, 36, 70, 28, 96, 6, C["STEEL_DARK"])
    seg(im, 28, 96, 22, 102, 5, C["STEEL_DARKER"])
    seg(im, 50, 70, 58, 96, 6, C["STEEL_DARKER"])
    seg(im, 58, 96, 64, 102, 5, C["STEEL_DARK"])
    # mannequin torso
    POLY(im, [(30, 38), (56, 38), (64, 62), (50, 74), (36, 74), (24, 62)], C["CONCRETE"])
    POLY(im, [(34, 42), (50, 42), (56, 62), (46, 70), (38, 70), (28, 60)], C["SAND"])
    R(im, 38, 50, 12, 2, C["SAND_DARK"])
    R(im, 40, 62, 14, 2, C["BROWN"])
    # shoulder spool / pincushion
    E(im, (50, 30, 70, 50), C["RED_DARK"])
    E(im, (54, 34, 66, 46), C["RED"])
    for x, y in ((57, 37), (62, 40), (58, 42)):
        PX(im, x, y, C["STEEL_LIGHT"])
    plate(im, 48, 28, 24, 8, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 2)
    # faceless head with single red eye
    E(im, (24, 10, 56, 42), C["SAND"])
    E(im, (28, 14, 52, 38), C["WHITE"])
    E(im, (32, 22, 42, 30), C["OUTLINE"])
    E(im, (34, 24, 40, 28), C["RED"])
    PX(im, 36, 25, C["RED_LIGHT"])
    R(im, 38, 34, 8, 1, C["CONCRETE_DARK"])
    # giant needle arm pointing left
    seg(im, 28, 46, 12, 38, 10, C["STEEL_DARK"])
    POLY(im, [(2, 34), (26, 38), (26, 44), (2, 40)], C["STEEL_LIGHT"])
    POLY(im, [(2, 36), (20, 39), (20, 42), (2, 39)], C["STEEL"])
    E(im, (14, 36, 20, 42), C["STEEL_DARKER"])
    E(im, (16, 38, 18, 40), C["CYAN"])
    # measuring tape arm on the right
    seg(im, 58, 48, 70, 58, 6, C["STEEL"])
    for i in range(5):
        x = 68 + i * 2
        y = 58 + i * 6
        R(im, x, y, 8, 5, C["GOLD"] if i % 2 == 0 else C["YELLOW"])
        PX(im, x + 2, y + 2, C["BROWN_DARK"])
        PX(im, x + 5, y + 2, C["BROWN_DARK"])
    # threads and patches
    seg(im, 24, 60, 14, 82, 1, C["RED_LIGHT"])
    seg(im, 64, 66, 74, 88, 1, C["CYAN"])
    R(im, 32, 58, 10, 8, C["NAVY"])
    R(im, 34, 60, 6, 4, C["NAVY_LIGHT"])
    finish_boss(im, "boss_tailor.png")


def make_ferryman():
    im = img(116, 88)
    # barge hull with prow to the left
    POLY(im, [(4, 58), (26, 48), (98, 50), (112, 62), (100, 82), (18, 82), (8, 72)], C["STEEL_DARKER"])
    POLY(im, [(12, 60), (28, 53), (94, 54), (101, 63), (92, 76), (22, 76)], C["STEEL_DARK"])
    R(im, 22, 76, 70, 4, C["STEEL"])
    R(im, 30, 64, 60, 3, C["NAVY_DARK"])
    # deck rail and lanterns
    R(im, 30, 44, 58, 3, C["STEEL"])
    for x in (34, 56, 82):
        R(im, x, 44, 2, 8, C["STEEL_DARK"])
    for x in (18, 94):
        R(im, x, 40, 2, 10, C["STEEL_DARK"])
        E(im, (x - 4, 32, x + 6, 42), C["GOLD_DARK"])
        E(im, (x - 1, 35, x + 3, 39), C["FIRE_Y"])
    # hooded ferryman at the helm
    POLY(im, [(50, 46), (54, 18), (68, 8), (80, 20), (78, 46)], C["NAVY_DARK"])
    POLY(im, [(56, 42), (58, 22), (68, 14), (76, 22), (74, 42)], C["PURPLE_DARK"])
    E(im, (60, 22, 76, 38), C["STEEL_DARKER"])
    E(im, (63, 25, 73, 35), C["BLACK"])
    E(im, (66, 28, 70, 32), C["CYAN"])
    PX(im, 67, 29, C["WHITE"])
    # ferry pole / oar slanting to the right
    seg(im, 84, 24, 110, 68, 4, C["BROWN_DARK"])
    seg(im, 84, 24, 106, 62, 1, C["BROWN_LIGHT"])
    # chain and hanging lantern on the prow
    for i in range(5):
        E(im, (24 - i, 44 + i * 4, 28 - i, 48 + i * 4), C["STEEL"])
    E(im, (14, 62, 24, 72), C["GOLD_DARK"])
    E(im, (17, 65, 21, 69), C["FIRE_Y"])
    # waterline foam
    for x in (12, 38, 70, 96):
        R(im, x, 82, 10, 2, C["CYAN_DARK"])
    finish_boss(im, "boss_ferryman.png")


def make_lamplighter():
    im = img(76, 120)
    # tripod legs
    seg(im, 34, 70, 16, 108, 6, C["STEEL_DARK"])
    seg(im, 42, 70, 60, 108, 6, C["STEEL_DARKER"])
    seg(im, 38, 74, 38, 114, 5, C["STEEL_DARK"])
    plate(im, 10, 108, 16, 6, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    plate(im, 54, 108, 16, 6, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    plate(im, 32, 112, 14, 6, C["STEEL_DARKER"], C["STEEL_DARK"], C["OUTLINE"], 2)
    # pole / body with ladder rungs
    plate(im, 30, 44, 16, 30, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    for y in range(48, 72, 6):
        R(im, 32, y, 12, 2, C["BROWN_LIGHT"] if (y // 6) % 2 == 0 else C["STEEL"])
    # arms with little lanterns
    seg(im, 30, 50, 12, 60, 4, C["STEEL_DARK"])
    E(im, (4, 58, 16, 70), C["GOLD_DARK"])
    E(im, (7, 61, 13, 67), C["FIRE_Y"])
    seg(im, 46, 54, 62, 68, 4, C["STEEL_DARK"])
    E(im, (58, 66, 68, 76), C["GOLD_DARK"])
    E(im, (61, 69, 65, 73), C["FIRE_Y"])
    # great lamp head
    plate(im, 10, 18, 56, 28, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 4)
    E(im, (14, 12, 62, 52), C["STEEL_DARKER"])
    E(im, (18, 16, 58, 48), C["GOLD_DARK"])
    E(im, (22, 20, 54, 44), C["FIRE_Y"])
    E(im, (30, 26, 46, 38), C["WHITE"])
    for x in (24, 34, 44, 54):
        R(im, x, 16, 2, 34, C["STEEL_DARK"])
    # cap and finial
    POLY(im, [(12, 18), (38, 2), (64, 18)], C["STEEL_DARK"])
    R(im, 18, 14, 40, 4, C["STEEL"])
    R(im, 36, 0, 4, 6, C["GOLD"])
    # glass shards / flare tips
    for x, y in ((8, 30), (66, 38), (10, 44)):
        R(im, x, y, 2, 2, C["FIRE_Y"])
    finish_boss(im, "boss_lamplighter.png")


def make_quiet_mile():
    im = img(136, 64)
    # long segmented road-crawler
    xs = [6 + i * 15 for i in range(9)]
    cols = [(104, 94), (96, 86), (88, 78), (80, 70), (72, 62), (64, 54), (56, 46), (48, 38), (40, 30)]
    for i, x in enumerate(xs):
        base, dark = cols[min(i, len(cols) - 1)]
        c = (base, base + 10, dark, 255)
        w = 18 if i == 0 else 17
        h = 26 if i == 0 else (26 - abs(4 - i))
        y0 = 52 - h
        plate(im, x, y0, w, h, c, (min(255, base + 46), min(255, base + 46), dark + 20, 255), (dark, dark, dark, 255), 3)
        R(im, x + 3, y0 + 4, w - 6, 3, (160, 152, 140, 255))
        if i % 2 == 0:
            R(im, x + 4, y0 + 12, w - 8, 4, C["YELLOW"] if i % 4 == 0 else C["HAZARD"])
        if i < 8:
            R(im, x + w, 46, 2, 6, (40, 38, 44, 255))
        # legs
        if i % 2 == 0:
            seg(im, x + 6, 48, x + 2, 58, 4, C["STEEL_DARK"])
            seg(im, x + 12, 48, x + 15, 58, 4, C["STEEL_DARKER"])
    # head at the right end, sensor eye looking right
    plate(im, 118, 32, 18, 22, (70, 76, 86, 255), (130, 138, 148, 255), (36, 40, 48, 255), 4)
    E(im, (122, 36, 134, 48), C["STEEL_DARKER"])
    E(im, (125, 39, 132, 46), C["RED"])
    PX(im, 127, 40, C["RED_LIGHT"])
    R(im, 126, 26, 3, 8, C["STEEL_DARK"])
    PX(im, 127, 25, C["RED_LIGHT"])
    # dust cloud suggestion
    for x in (2, 10, 130):
        R(im, x, 60, 4, 2, (150, 140, 122, 255))
    finish_boss(im, "boss_quiet_mile.png")


def make_announcer():
    im = img(96, 112)
    # base
    plate(im, 20, 92, 56, 16, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 4)
    for x in range(26, 70, 8):
        R(im, x, 98, 4, 4, C["YELLOW"] if (x // 8) % 2 == 0 else C["HAZARD"])
    # towering speaker cabinet
    plate(im, 28, 26, 40, 68, C["BROWN_DARK"], C["BROWN"], C["OUTLINE"], 4)
    R(im, 24, 28, 6, 66, C["STEEL_DARK"])
    R(im, 66, 28, 6, 66, C["STEEL_DARK"])
    # top horn pointing left
    POLY(im, [(20, 10), (68, 4), (74, 22), (42, 30), (20, 26)], C["GOLD_DARK"])
    POLY(im, [(24, 13), (64, 8), (68, 20), (44, 26), (24, 23)], C["STEEL_DARK"])
    POLY(im, [(28, 15), (60, 11), (62, 18), (44, 23), (28, 21)], C["BLACK"])
    E(im, (34, 10, 54, 26), C["RED_DARK"])
    E(im, (40, 13, 50, 23), C["RED"])
    # mid speaker cone
    E(im, (34, 36, 62, 64), C["STEEL_DARKER"])
    E(im, (37, 39, 59, 61), C["STEEL_DARK"])
    E(im, (42, 44, 54, 56), C["GOLD_DARK"])
    E(im, (45, 47, 51, 53), C["GOLD"])
    E(im, (47, 49, 49, 51), C["WHITE"])
    # low horn
    POLY(im, [(28, 70), (68, 70), (74, 92), (44, 96), (28, 90)], C["GOLD_DARK"])
    POLY(im, [(32, 73), (64, 73), (68, 88), (46, 92), (32, 88)], C["BLACK"])
    for y in (76, 81, 86):
        R(im, 38, y, 24, 2, C["STEEL_DARK"])
    # megaphone horn on top
    POLY(im, [(10, 18), (28, 10), (30, 26), (12, 30)], C["STEEL_DARK"])
    POLY(im, [(4, 16), (12, 14), (14, 30), (6, 32)], C["GOLD"])
    R(im, 10, 22, 16, 3, C["STEEL_LIGHT"])
    # cables and warning beacon
    R(im, 52, 0, 3, 8, C["STEEL_DARK"])
    E(im, (48, 0, 58, 8), C["RED_DARK"])
    E(im, (50, 1, 56, 6), C["RED_LIGHT"])
    LINE(im, [(76, 40), (88, 50), (86, 80), (78, 94)], C["STEEL_DARK"], 2)
    R(im, 76, 58, 16, 4, C["STEEL_DARK"])
    R(im, 78, 62, 12, 4, C["RED_DARK"])
    finish_boss(im, "boss_announcer.png")


def make_looper():
    im = img(92, 104)
    # legs
    seg(im, 34, 76, 28, 96, 7, C["STEEL_DARK"])
    seg(im, 28, 96, 24, 100, 7, C["STEEL_DARKER"])
    seg(im, 56, 76, 62, 96, 7, C["STEEL_DARK"])
    seg(im, 62, 96, 66, 100, 7, C["STEEL_DARKER"])
    # bulky shell torso
    plate(im, 22, 34, 48, 46, C["NAVY"], C["NAVY_LIGHT"], C["NAVY_DARK"], 5)
    plate(im, 28, 42, 36, 26, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    # twin tape reels in the chest
    for cx, cy in ((37, 55), (55, 55)):
        E(im, (cx - 8, cy - 8, cx + 8, cy + 8), C["GOLD_DARK"])
        E(im, (cx - 5, cy - 5, cx + 5, cy + 5), C["STEEL_DARKER"])
        E(im, (cx - 2, cy - 2, cx + 2, cy + 2), C["GOLD"])
        for a in range(0, 360, 90):
            ang = math.radians(a + 45)
            PX(im, cx + math.cos(ang) * 5, cy + math.sin(ang) * 5, C["STEEL_LIGHT"])
    LINE(im, [(37, 63), (45, 66), (55, 63)], C["BROWN_DARK"], 2)
    # tape loop arcing from the shoulder around the body
    ARC(im, (10, 20, 82, 92), 200, 420, C["CYAN_DARK"], 2)
    ARC(im, (14, 24, 78, 88), 205, 415, C["CYAN"], 1)
    # head with visor
    plate(im, 28, 12, 36, 24, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 4)
    R(im, 32, 20, 28, 7, C["STEEL_DARKER"])
    R(im, 34, 22, 24, 3, C["CYAN"])
    R(im, 36, 22, 8, 1, C["WHITE"])
    # antennae and glitch pixels
    R(im, 34, 4, 2, 9, C["STEEL_DARK"])
    PX(im, 35, 3, C["RED_LIGHT"])
    R(im, 56, 6, 2, 7, C["STEEL_DARK"])
    PX(im, 56, 5, C["CYAN"])
    for x, y in ((12, 40), (80, 52), (16, 72), (74, 82), (22, 30)):
        PX(im, x, y, C["CYAN"])
    # arms
    seg(im, 22, 46, 10, 58, 6, C["STEEL_DARK"])
    E(im, (4, 54, 16, 66), C["STEEL_DARKER"])
    E(im, (7, 57, 13, 63), C["CYAN_DARK"])
    seg(im, 70, 46, 82, 58, 6, C["STEEL_DARK"])
    E(im, (76, 54, 88, 66), C["STEEL_DARKER"])
    E(im, (79, 57, 85, 63), C["CYAN_DARK"])
    finish_boss(im, "boss_looper.png")


def make_cantor():
    im = img(112, 116)
    # organ pipes rising behind
    pipe_x = [10, 20, 30, 40, 46, 52, 58, 64, 70, 80, 90]
    pipe_h = [44, 62, 78, 92, 100, 104, 100, 92, 78, 62, 44]
    for x, h in zip(pipe_x, pipe_h):
        y0 = 98 - h
        R(im, x, y0, 7, h, C["GOLD_DARK"])
        R(im, x + 1, y0, 3, h, C["GOLD"])
        R(im, x + 2, y0 + 2, 1, h - 4, C["FIRE_Y"])
        R(im, x, y0, 7, 3, C["STEEL"])
        R(im, x, y0 + 12, 7, 2, C["STEEL_DARK"])
    # dark base
    plate(im, 6, 96, 100, 16, C["PURPLE_DARK"], C["PURPLE"], C["OUTLINE"], 4)
    for x in range(12, 102, 8):
        R(im, x, 102, 4, 3, C["GOLD_DARK"])
    # central robed cantor
    POLY(im, [(44, 96), (48, 58), (56, 48), (66, 48), (74, 58), (78, 96)], C["PURPLE_DARK"])
    POLY(im, [(48, 92), (52, 60), (58, 52), (66, 52), (70, 60), (74, 92)], C["PURPLE"])
    # stole
    POLY(im, [(56, 54), (66, 54), (64, 92), (58, 92)], C["WHITE"])
    for y in (62, 72, 82):
        R(im, 60, y, 4, 4, C["GOLD"])
    # hood and mask
    POLY(im, [(48, 52), (50, 24), (61, 14), (72, 24), (74, 52)], C["PURPLE_DARK"])
    E(im, (52, 22, 70, 44), C["SAND"])
    E(im, (55, 25, 67, 41), C["WHITE"])
    E(im, (57, 31, 65, 34), C["BLACK"])
    R(im, 58, 34, 6, 1, C["GOLD_DARK"])
    R(im, 62, 23, 2, 4, C["GOLD"])
    # halo ring
    ARC(im, (34, 8, 88, 52), 190, 350, C["GOLD"], 3)
    ARC(im, (38, 12, 84, 48), 195, 345, C["FIRE_Y"], 1)
    # raised arms and open book
    seg(im, 48, 60, 28, 50, 6, C["PURPLE_DARK"])
    seg(im, 28, 50, 20, 58, 5, C["PURPLE_DARK"])
    plate(im, 4, 54, 26, 8, C["WHITE"], C["WHITE"], C["SAND_DARK"], 2)
    R(im, 16, 54, 2, 8, C["GOLD_DARK"])
    seg(im, 74, 60, 92, 52, 6, C["PURPLE_DARK"])
    E(im, (88, 44, 102, 58), C["GOLD_DARK"])
    E(im, (92, 48, 98, 54), C["FIRE_Y"])
    # floating notes
    for x, y in ((4, 26), (100, 22), (18, 14)):
        E(im, (x, y, x + 5, y + 4), C["GOLD"])
        R(im, x + 4, y - 6, 1, 7, C["GOLD"])
    finish_boss(im, "boss_cantor.png")


def make_choir():
    im = img(152, 134)
    bone = (224, 214, 194, 255)
    violet = (86, 54, 128, 255)
    violet_d = (46, 30, 76, 255)
    violet_l = (140, 104, 190, 255)
    # pipes/speakers sprouting on both sides
    for side in (-1, 1):
        bx = 76 + side * 54
        for i in range(4):
            x = bx + side * i * 7 - 4
            y0 = 32 + i * 8
            R(im, x, y0, 7, 68 - i * 4, C["GOLD_DARK"] if i % 2 == 0 else C["STEEL_DARK"])
            R(im, x + 1, y0, 3, 64 - i * 4, C["GOLD"] if i % 2 == 0 else C["STEEL"])
            R(im, x, y0, 7, 3, C["STEEL_LIGHT"])
        E(im, (bx - 12, 18, bx + 12, 46), C["STEEL_DARKER"])
        E(im, (bx - 8, 22, bx + 8, 42), C["STEEL_DARK"])
        E(im, (bx - 3, 27, bx + 3, 37), C["RED_DARK"])
    # great robe
    POLY(im, [(46, 128), (50, 76), (40, 58), (54, 42), (76, 36), (98, 42), (112, 58), (102, 76), (106, 128)], violet_d)
    POLY(im, [(52, 126), (56, 78), (48, 62), (60, 48), (76, 42), (92, 48), (104, 62), (96, 78), (100, 126)], violet)
    # tattered hem
    for x in range(50, 102, 8):
        R(im, x, 120, 4, 8, violet_d)
        R(im, x + 4, 124, 4, 6, C["OUTLINE"])
    # shoulders / arms
    POLY(im, [(42, 60), (26, 74), (18, 100), (28, 102), (40, 82), (52, 70)], violet_d)
    POLY(im, [(110, 60), (126, 74), (134, 100), (124, 102), (112, 82), (100, 70)], violet_d)
    E(im, (12, 96, 30, 112), C["STEEL_DARK"])
    E(im, (122, 96, 140, 112), C["STEEL_DARK"])
    for i in (-1, 0, 1):
        R(im, 20 + i * 4, 108, 3, 10, C["STEEL"])
        R(im, 128 + i * 4, 108, 3, 10, C["STEEL"])
    # central speaker chest
    E(im, (60, 72, 92, 104), C["GOLD_DARK"])
    E(im, (64, 76, 88, 100), C["STEEL_DARKER"])
    E(im, (68, 80, 84, 96), C["GOLD"])
    E(im, (72, 84, 80, 92), C["CYAN"])
    for a in range(0, 360, 45):
        ang = math.radians(a)
        PX(im, 76 + math.cos(ang) * 11, 88 + math.sin(ang) * 11, C["GOLD"])
    # hood
    POLY(im, [(50, 58), (48, 26), (76, 6), (104, 26), (102, 58), (88, 44), (64, 44)], violet_d)
    POLY(im, [(56, 54), (54, 30), (76, 12), (98, 30), (96, 54), (86, 42), (66, 42)], violet)
    ARC(im, (58, 20, 94, 54), 190, 350, violet_l, 2)
    # bone mask
    POLY(im, [(64, 26), (74, 20), (78, 24), (82, 20), (92, 26), (90, 42), (78, 48), (66, 42)], C["STEEL_DARKER"])
    POLY(im, [(67, 28), (75, 23), (78, 27), (81, 23), (89, 28), (87, 40), (78, 45), (69, 40)], bone)
    # asymmetric eyes and forehead gem
    E(im, (70, 30, 78, 36), C["OUTLINE"])
    E(im, (72, 32, 76, 35), C["RED_LIGHT"])
    E(im, (80, 30, 88, 36), C["OUTLINE"])
    E(im, (82, 32, 86, 35), C["CYAN"])
    POLY(im, [(76, 25), (80, 28), (78, 33), (74, 30)], violet_l)
    R(im, 75, 39, 8, 2, C["STEEL_DARK"])
    # inner glow accents
    for x, y in ((58, 86), (94, 86), (70, 112), (84, 112)):
        PX(im, x, y, C["CYAN"])
    finish_boss(im, "boss_choir.png")


def make_archivist():
    im = img(96, 112)
    # legs
    plate(im, 28, 90, 16, 16, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    plate(im, 52, 90, 16, 16, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    R(im, 32, 96, 8, 3, C["STEEL_LIGHT"])
    R(im, 56, 96, 8, 3, C["STEEL_LIGHT"])
    # cabinet body
    plate(im, 24, 34, 48, 60, C["BROWN_DARK"], C["BROWN"], C["OUTLINE"], 4)
    plate(im, 28, 38, 40, 52, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    for y in (44, 54, 64, 74):
        plate(im, 31, y, 34, 8, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
        R(im, 44, y + 3, 8, 2, C["GOLD"])
        R(im, 46, y + 2, 4, 4, C["GOLD_DARK"])
        R(im, 33, y + 2, 10, 2, C["STEEL_LIGHT"])
    # head: brass reading lamp with an eye
    plate(im, 34, 12, 28, 24, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 4)
    E(im, (38, 16, 58, 36), C["GOLD_DARK"])
    E(im, (41, 19, 55, 33), C["FIRE_Y"])
    E(im, (45, 23, 51, 29), C["OUTLINE"])
    E(im, (46, 24, 49, 27), C["GOLD"])
    POLY(im, [(28, 14), (46, 4), (62, 14), (54, 18), (38, 18)], C["STEEL_DARK"])
    # left arm: fan of pages
    seg(im, 24, 48, 12, 56, 5, C["STEEL_DARK"])
    for i in range(4):
        POLY(im, [(2, 38 + i * 6), (18, 42 + i * 4), (20, 52 + i * 4), (4, 48 + i * 6)], C["WHITE"])
        R(im, 5, 43 + i * 6, 9, 1, C["CONCRETE_DARK"])
    # right arm: heavy ledger clamp
    seg(im, 72, 48, 84, 58, 6, C["STEEL_DARK"])
    plate(im, 78, 56, 16, 22, C["NAVY_DARK"], C["NAVY"], C["OUTLINE"], 2)
    R(im, 82, 62, 8, 2, C["GOLD"])
    R(im, 82, 68, 8, 2, C["GOLD"])
    # loose papers drifting
    for x, y in ((8, 76), (66, 22), (12, 22)):
        R(im, x, y, 7, 5, C["WHITE"])
        R(im, x + 1, y + 2, 4, 1, C["CONCRETE_DARK"])
    finish_boss(im, "boss_archivist.png")


def make_mapper():
    im = img(104, 98)
    # hovering gyroscope rings
    ARC(im, (10, 12, 94, 86), 160, 380, C["STEEL_DARK"], 4)
    ARC(im, (18, 4, 86, 90), 200, 520, C["CYAN_DARK"], 2)
    E(im, (26, 16, 78, 76), C["STEEL_DARKER"])
    E(im, (30, 20, 74, 72), C["STEEL_DARK"])
    E(im, (34, 24, 70, 68), C["STEEL"])
    # big projector lens facing left
    E(im, (34, 30, 70, 64), C["GOLD_DARK"])
    E(im, (38, 34, 66, 60), C["CYAN_DARK"])
    E(im, (42, 38, 62, 56), C["CYAN"])
    E(im, (47, 42, 57, 52), C["WHITE"])
    E(im, (50, 45, 54, 49), C["CYAN_DARK"])
    ARC(im, (40, 36, 64, 58), 200, 330, C["WHITE"], 1)
    # side emitters
    plate(im, 4, 38, 22, 18, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    E(im, (6, 41, 16, 53), C["CYAN_DARK"])
    E(im, (9, 44, 13, 50), C["CYAN"])
    plate(im, 78, 38, 22, 18, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    E(im, (88, 41, 98, 53), C["CYAN_DARK"])
    E(im, (91, 44, 95, 50), C["CYAN"])
    # top antenna and brass details
    R(im, 50, 4, 4, 14, C["STEEL_DARK"])
    E(im, (46, 0, 58, 8), C["RED_DARK"])
    E(im, (49, 2, 55, 6), C["RED_LIGHT"])
    for a in range(0, 360, 60):
        ang = math.radians(a)
        PX(im, 52 + math.cos(ang) * 24, 46 + math.sin(ang) * 24, C["GOLD"])
    # thruster / hover cone
    POLY(im, [(34, 76), (70, 76), (62, 92), (42, 92)], C["STEEL_DARK"])
    R(im, 40, 88, 24, 4, C["CYAN_DARK"])
    R(im, 44, 92, 16, 3, C["CYAN"])
    # projected grid pixels below
    for x in range(14, 92, 10):
        PX(im, x, 94, C["CYAN_DARK"])
        PX(im, x + 4, 94, C["CYAN"])
    finish_boss(im, "boss_mapper.png")


def make_okoro():
    im = img(92, 112)
    navy = (46, 74, 134, 255)
    navy_d = (28, 44, 88, 255)
    navy_l = (76, 114, 178, 255)
    # legs
    seg(im, 32, 74, 28, 94, 10, C["STEEL_DARK"])
    seg(im, 28, 94, 26, 102, 8, C["STEEL_DARKER"])
    seg(im, 50, 74, 56, 94, 10, C["STEEL_DARK"])
    seg(im, 56, 94, 60, 102, 8, C["STEEL_DARKER"])
    plate(im, 18, 102, 22, 7, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    plate(im, 48, 102, 24, 7, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    # torso
    plate(im, 28, 34, 38, 42, navy_d, navy, navy_d, 5)
    plate(im, 34, 38, 24, 22, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    R(im, 38, 44, 16, 4, C["RED_DARK"])
    R(im, 40, 45, 10, 2, C["RED"])
    R(im, 44, 52, 6, 6, C["GOLD"])
    # shoulder pads with epaulettes
    plate(im, 18, 34, 16, 14, navy_d, navy, navy_d, 3)
    plate(im, 64, 34, 16, 14, navy_d, navy, navy_d, 3)
    R(im, 20, 35, 10, 2, C["GOLD"])
    R(im, 68, 35, 10, 2, C["GOLD"])
    # peaked cap head
    plate(im, 32, 12, 32, 22, navy_d, navy, navy_d, 4)
    POLY(im, [(26, 20), (42, 8), (58, 10), (66, 18), (62, 24), (32, 26)], navy_d)
    R(im, 32, 13, 28, 3, navy_l)
    R(im, 34, 22, 26, 6, C["STEEL_DARKER"])
    R(im, 37, 24, 19, 2, C["RED"])
    R(im, 40, 24, 7, 1, C["RED_LIGHT"])
    R(im, 44, 8, 8, 6, C["GOLD_DARK"])
    R(im, 46, 9, 4, 4, C["GOLD"])
    # riot shield held on the left
    plate(im, 2, 30, 24, 66, navy_d, navy, C["OUTLINE"], 5)
    plate(im, 5, 34, 18, 26, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 3)
    R(im, 8, 40, 12, 10, navy_l)
    R(im, 10, 43, 8, 4, C["CYAN_DARK"])
    R(im, 6, 66, 16, 3, C["GOLD"])
    R(im, 6, 74, 16, 2, C["GOLD_DARK"])
    R(im, 12, 80, 4, 4, C["RED"])
    for y in (38, 50, 62, 74, 86):
        rivet(im, 4, y)
    # right arm: baton / clamps
    seg(im, 72, 48, 84, 64, 6, C["STEEL_DARK"])
    plate(im, 78, 62, 12, 18, C["STEEL"], C["STEEL_LIGHT"], C["STEEL_DARK"], 3)
    seg(im, 84, 76, 80, 94, 4, C["STEEL_DARKER"])
    # backpack antenna
    R(im, 64, 8, 3, 28, C["STEEL_DARK"])
    PX(im, 65, 7, C["RED_LIGHT"])
    finish_boss(im, "boss_okoro.png")


def make_hollow_squad():
    im = img(152, 120)
    ghost = (60, 118, 138, 210)
    ghost_l = (118, 198, 218, 225)
    ghost_d = (26, 60, 78, 220)
    # three hollow echoes: pilot, engineer, scout
    # left: pilot echo with helmet streaks
    E(im, (8, 26, 66, 90), ghost_d)
    E(im, (14, 24, 58, 68), ghost)
    E(im, (20, 34, 52, 72), ghost_d)
    E(im, (26, 40, 46, 62), ghost_l)
    E(im, (28, 44, 44, 58), C["BLACK"])
    R(im, 31, 48, 10, 3, C["RED_LIGHT"])
    R(im, 20, 24, 8, 5, C["RED_DARK"])
    R(im, 44, 24, 8, 5, C["RED_DARK"])
    ARC(im, (18, 28, 54, 74), 200, 340, ghost_l, 2)
    # center: heavy engineer echo with goggles
    E(im, (44, 14, 108, 86), ghost_d)
    E(im, (52, 12, 100, 62), ghost)
    E(im, (58, 24, 94, 60), ghost_d)
    E(im, (64, 30, 76, 42), C["GOLD_DARK"])
    E(im, (80, 30, 92, 42), C["GOLD_DARK"])
    E(im, (66, 32, 74, 40), C["BLACK"])
    E(im, (82, 32, 90, 40), C["BLACK"])
    E(im, (68, 34, 72, 38), C["GOLD"])
    E(im, (84, 34, 88, 38), C["GOLD"])
    R(im, 76, 34, 4, 2, C["GOLD_DARK"])
    POLY(im, [(64, 50), (88, 50), (86, 78), (66, 78)], C["BROWN_DARK"])
    for x in (60, 70, 80, 90):
        R(im, x, 16, 4, 5, ghost_l)
    # right: scout echo with beanie/antenna
    E(im, (88, 24, 144, 88), ghost_d)
    E(im, (92, 22, 136, 64), ghost)
    E(im, (98, 32, 130, 68), ghost_d)
    E(im, (104, 38, 124, 60), ghost_l)
    E(im, (106, 42, 122, 56), C["BLACK"])
    R(im, 108, 47, 12, 3, C["CYAN"])
    ARC(im, (94, 26, 134, 68), 200, 340, ghost_l, 2)
    R(im, 132, 8, 2, 20, ghost_l)
    PX(im, 132, 7, C["CYAN"])
    # tether arcs into one cracked core
    ARC(im, (24, 70, 128, 128), 200, 340, C["CYAN_DARK"], 2)
    ARC(im, (34, 66, 118, 124), 210, 330, C["CYAN"], 1)
    # scanline glitches / hollow gaps
    for x, y, w in ((12, 70, 18), (30, 92, 14), (64, 86, 22), (100, 78, 16), (118, 94, 18)):
        R(im, x, y, w, 2, ghost_d)
        PX(im, x + w, y, C["CYAN"])
    for x, y in ((16, 44), (54, 50), (94, 44), (134, 54), (70, 108), (108, 108)):
        PX(im, x, y, C["WHITE"])
    finish_boss(im, "boss_hollow_squad.png")


def make_voice_horizon():
    im = img(172, 112)
    deep = (14, 38, 54, 255)
    deep2 = (22, 58, 78, 255)
    cyan = (100, 224, 240, 255)
    # rising dark tide silhouette
    POLY(im, [(6, 108), (18, 84), (38, 70), (54, 48), (72, 34), (92, 22), (112, 30), (124, 46), (138, 66), (154, 82), (166, 108)], deep)
    POLY(im, [(24, 108), (34, 88), (50, 76), (62, 56), (78, 42), (92, 32), (108, 36), (120, 52), (132, 72), (144, 86), (150, 108)], deep2)
    # wave spikes along the top silhouette
    for x, h in ((38, 14), (52, 22), (66, 18), (80, 26), (94, 20), (108, 24), (122, 18), (136, 12)):
        POLY(im, [(x, 46), (x + 5, 46 - h), (x + 10, 46)], deep2)
    # great eye
    E(im, (56, 38, 116, 78), C["STEEL_DARKER"])
    E(im, (60, 42, 112, 74), C["BLACK"])
    E(im, (72, 44, 100, 72), cyan)
    E(im, (82, 44, 90, 72), deep)
    E(im, (79, 50, 87, 62), C["WHITE"])
    ARC(im, (58, 40, 114, 76), 200, 340, C["STEEL_LIGHT"], 2)
    # radiated signal rings left and right
    for r in (26, 38, 50):
        ARC(im, (86 - r, 58 - r, 86 + r, 58 + r), 140, 220, cyan, 1 if r > 30 else 2)
        ARC(im, (86 - r, 58 - r, 86 + r, 58 + r), 320, 400, cyan, 1 if r > 30 else 2)
    # sound-wave ticks along the bottom
    for x in range(12, 164, 8):
        h = 4 + (x * 7 % 11)
        R(im, x, 108 - h, 2, h, C["CYAN_DARK"])
        PX(im, x, 107 - h, cyan)
    # small distant boat silhouette / red dot wearing a bandana
    R(im, 82, 86, 12, 3, C["OUTLINE"])
    R(im, 86, 78, 3, 8, C["OUTLINE"])
    PX(im, 88, 78, C["RED_LIGHT"])
    for x, y in ((46, 92), (120, 90), (58, 100), (134, 100)):
        PX(im, x, y, cyan)
    finish_boss(im, "boss_voice_horizon.png")


def make_calf():
    im = img(80, 72)
    body = (28, 74, 94, 255)
    body_l = (64, 146, 164, 255)
    body_d = (14, 42, 58, 255)
    cyan = (120, 240, 250, 255)
    # stubby legs / tendrils
    for x, dx in ((24, 18), (38, 36), (52, 54)):
        seg(im, x, 50, dx, 64, 6, body_d)
        E(im, (dx - 5, 60, dx + 5, 68), C["OUTLINE"])
    # rounded body
    E(im, (14, 18, 68, 62), body_d)
    E(im, (17, 20, 65, 58), body)
    E(im, (24, 18, 58, 46), body_l)
    # fins / ear nubs
    POLY(im, [(18, 32), (4, 24), (10, 42), (20, 44)], body_d)
    POLY(im, [(62, 30), (76, 22), (70, 42), (60, 44)], body_d)
    # one huge eye and one small eye
    E(im, (24, 26, 46, 48), C["BLACK"])
    E(im, (28, 30, 42, 44), cyan)
    E(im, (32, 32, 38, 46), body_d)
    E(im, (32, 33, 37, 38), C["WHITE"])
    E(im, (52, 32, 60, 40), C["BLACK"])
    E(im, (54, 34, 58, 38), cyan)
    # tiny tattered red bandana scrap (it has been copying Rook)
    POLY(im, [(22, 16), (58, 20), (54, 26), (26, 22)], C["RED_DARK"])
    POLY(im, [(48, 24), (60, 34), (54, 36), (44, 28)], C["RED_DARK"])
    # bioluminescent spots
    for x, y in ((30, 54), (42, 56), (54, 50), (20, 50), (60, 46)):
        PX(im, x, y, cyan)
    # horn nubs
    R(im, 28, 10, 3, 9, C["STEEL_DARK"])
    R(im, 48, 10, 3, 9, C["STEEL_DARK"])
    PX(im, 29, 9, cyan)
    PX(im, 49, 9, cyan)
    finish_boss(im, "boss_calf.png")


def make_fair_copy():
    im = img(108, 126)
    red = (126, 26, 38, 255)
    red_l = (206, 62, 64, 255)
    red_d = (72, 14, 26, 255)
    coat = (34, 44, 40, 255)
    coat_l = (58, 74, 60, 255)
    coat_d = (18, 24, 24, 255)
    skin = (154, 140, 128, 255)
    skin_d = (98, 88, 84, 255)
    cyan = (120, 240, 250, 255)
    # legs
    seg(im, 40, 88, 34, 112, 10, coat_d)
    seg(im, 34, 112, 30, 122, 9, C["STEEL_DARKER"])
    seg(im, 66, 88, 72, 112, 10, coat_d)
    seg(im, 72, 112, 76, 122, 9, C["STEEL_DARKER"])
    plate(im, 22, 120, 20, 6, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    plate(im, 66, 120, 22, 6, C["STEEL_DARK"], C["STEEL"], C["STEEL_DARKER"], 2)
    # long dark coat torso
    POLY(im, [(34, 42), (72, 42), (80, 82), (72, 98), (32, 98), (24, 80)], coat_d)
    POLY(im, [(38, 44), (68, 44), (72, 78), (64, 92), (38, 92), (32, 78)], coat)
    R(im, 36, 68, 40, 3, coat_l)
    # cyan crack core in the chest
    R(im, 52, 56, 3, 18, cyan)
    R(im, 46, 62, 15, 3, cyan)
    R(im, 48, 58, 5, 3, C["WHITE"])
    # shoulders
    plate(im, 24, 38, 18, 18, coat_d, coat, coat_d, 4)
    plate(im, 66, 38, 18, 18, coat_d, coat, coat_d, 4)
    R(im, 28, 40, 10, 2, coat_l)
    R(im, 70, 40, 10, 2, coat_l)
    # head with Rook's face but wrong
    POLY(im, [(38, 20), (64, 16), (72, 34), (66, 50), (46, 54), (36, 40)], skin_d)
    POLY(im, [(42, 24), (64, 20), (68, 34), (64, 48), (48, 50), (40, 38)], skin)
    # dark hair / shadowed half
    POLY(im, [(36, 22), (44, 8), (62, 6), (74, 16), (76, 32), (68, 20), (48, 18), (40, 28), (38, 46), (32, 34)], C["OUTLINE"])
    for x, y, w in ((40, 8, 10), (54, 5, 12), (66, 10, 8)):
        R(im, x, y, w, 5, C["OUTLINE"])
    # eyes: one human, one burning cyan
    R(im, 42, 32, 10, 3, C["OUTLINE"])
    R(im, 44, 33, 4, 2, C["WHITE"])
    R(im, 56, 32, 11, 3, C["OUTLINE"])
    R(im, 58, 33, 7, 2, cyan)
    PX(im, 60, 33, C["WHITE"])
    R(im, 46, 44, 16, 2, C["OUTLINE"])
    R(im, 50, 47, 10, 1, skin_d)
    # bandana: Rook's red rag, torn and glowing at the edges
    POLY(im, [(34, 22), (44, 16), (66, 14), (76, 22), (72, 28), (44, 27), (36, 30)], red_d)
    POLY(im, [(36, 23), (46, 18), (64, 16), (72, 22), (70, 26), (44, 25), (38, 28)], red)
    POLY(im, [(36, 24), (22, 34), (24, 52), (32, 42), (34, 32)], red_d)
    R(im, 24, 38, 3, 12, red_l)
    R(im, 42, 18, 18, 2, red_l)
    # rifle aimed left with cyan bayonet glow
    R(im, 2, 66, 44, 7, C["STEEL_DARKER"])
    R(im, 2, 66, 5, 7, C["BLACK"])
    R(im, 12, 67, 28, 2, C["STEEL"])
    R(im, 20, 73, 5, 10, C["STEEL_DARK"])
    R(im, 0, 60, 3, 16, cyan)
    PX(im, 1, 59, C["WHITE"])
    seg(im, 36, 70, 30, 78, 6, skin_d)
    seg(im, 66, 48, 80, 66, 7, coat_d)
    # cyan afterimage glitch on the right edge
    for x, y in ((82, 26), (86, 44), (86, 62), (80, 84), (88, 74), (20, 30), (18, 90)):
        R(im, x, y, 2, 5, cyan)
    finish_boss(im, "boss_fair_copy.png")


def make_expansion_bosses():
    make_old_mule()
    make_stonemason()
    make_echo_hound()
    make_listener()
    make_parrot()
    make_rough_draft()
    make_cinder()
    make_press9()
    make_registrar()
    make_tailor()
    make_ferryman()
    make_lamplighter()
    make_quiet_mile()
    make_announcer()
    make_looper()
    make_cantor()
    make_choir()
    make_archivist()
    make_mapper()
    make_okoro()
    make_hollow_squad()
    make_voice_horizon()
    make_calf()
    make_fair_copy()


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

    im = img(16, 16)
    R(im, 0, 0, 16, 16, (16, 28, 40, 255))
    R(im, 0, 0, 16, 2, (58, 112, 128, 255))
    R(im, 0, 1, 16, 1, (126, 196, 208, 255))
    R(im, 0, 14, 16, 2, (8, 16, 24, 255))
    for x, y in ((3, 4), (10, 5), (5, 10), (12, 11)):
        R(im, x, y, 3, 1, (44, 82, 98, 255))
        PX(im, x + 1, y - 1, (96, 178, 194, 255))
    seg(im, 6, 4, 11, 12, 1, (28, 56, 70, 255))
    seg(im, 11, 4, 8, 13, 1, (28, 56, 70, 255))
    PX(im, 4, 6, C["WHITE"])
    PX(im, 13, 9, (138, 224, 236, 255))
    save(im, "tile_glass.png")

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
    all_bosses = (
        "boss_old_mule", "boss_stonemason", "boss_echo_hound", "boss_listener",
        "boss_parrot", "boss_rough_draft", "boss_cinder", "boss_gunship_a2",
        "boss_press9", "boss_registrar", "boss_tailor", "boss_tank_a3",
        "boss_ferryman", "boss_lamplighter", "boss_quiet_mile", "boss_walker_a4",
        "boss_announcer", "boss_looper", "boss_cantor", "boss_choir",
        "boss_archivist", "boss_mapper", "boss_okoro", "boss_mammoth_a5",
        "boss_hollow_squad", "boss_voice_horizon", "boss_calf", "boss_fair_copy",
    )
    boss_sheet = img(1440, 1960)
    R(boss_sheet, 0, 0, 1440, 1960, (28, 28, 38, 255))
    for i, name in enumerate(all_bosses):
        path = os.path.join(ASSETS, name + ".png")
        if not os.path.exists(path):
            continue
        im = Image.open(path)
        boss_sheet.alpha_composite(im.resize((im.width * 2, im.height * 2), Image.NEAREST),
                                   (16 + (i % 4) * 355, 12 + (i // 4) * 275))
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
    make_expansion_bosses()
    make_tiles()
    make_sky()
    make_far()
    make_mid()
    make_effects()
    previews()
    print("assets written:", len(os.listdir(ASSETS)))


if __name__ == "__main__":
    main()
