"""Draws the supermarket's product labels: one atlas per kind of product, a grid of 4 x 4 labels, each of a made-up
brand, drawn at its product face's proportions and stretched into its square cell (the shapes stretch it back).

    python examples/supermarket/labels.py

writes examples/supermarket/textures/Labels_<Kind>.png. The shapes read a cell per product (aisle-groceries.slime
and the others): the atlas spans 1 m, a cell 0.25 m, the first row at the image's top. Seeded, so it draws the same
labels every time. Needs Pillow and the Windows fonts.
"""

import math
import os
import random

from PIL import Image, ImageDraw, ImageFont

GRID = 4
CELL = 512  # pixels per cell; the atlas is 2048, which the build scales to 1024
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "textures")
FONTS = "C:/Windows/Fonts/"
DISPLAY = ["impact.ttf", "arialbd.ttf", "georgiab.ttf", "comicbd.ttf", "courbd.ttf", "verdanab.ttf", "trebucbd.ttf",
           "segoeuib.ttf", "georgiaz.ttf", "ariblk.ttf"]
PLAIN = ["arial.ttf", "verdana.ttf", "georgia.ttf", "segoeui.ttf"]

SYLLABLES = ["ka", "lo", "mi", "ra", "ven", "su", "tor", "bel", "no", "fa", "zi", "pol", "dar", "ell", "qui", "mar",
             "sol", "tin", "ber", "gro", "vel", "pa", "ru", "do", "nix", "co", "lum", "fen", "ost", "wa"]
WORDS = {
    "cereal": ["Crunch", "Flakes", "Oat Rings", "Puffs", "Granola", "Muesli", "Bran", "Honey Os", "Choco Bits", "Corn Stars"],
    "can": ["Tomatoes", "Beans", "Soup", "Peas", "Sweetcorn", "Chickpeas", "Peaches", "Tuna", "Mushrooms", "Carrots"],
    "jar": ["Pasta Sauce", "Honey", "Pickles", "Jam", "Pesto", "Olives", "Salsa", "Mustard", "Peanut Butter", "Chutney"],
    "pasta": ["Spaghetti", "Penne", "Fusilli", "Rigatoni", "Farfalle", "Linguine", "Macaroni", "Orzo", "Tagliatelle"],
    "jug": ["Laundry Gel", "Softener", "Bleach", "Floor Clean", "Detergent", "Fabric Care", "Stain Out"],
    "pack": ["Soft Rolls", "Kitchen Towel", "Ultra Soft", "Tissues", "Quilted", "Super Absorb"],
    "spray": ["Glass Clean", "Multi Surface", "Kitchen Spray", "Bathroom", "Degreaser", "Antibac"],
    "soap": ["Dish Liquid", "Lemon Fresh", "Ultra Grease", "Gentle Hands", "Power Clean"],
    "drink": ["Cola", "Lemonade", "Orange", "Spring Water", "Iced Tea", "Ginger Ale", "Cherry Fizz", "Sparkling", "Energy"],
    "carton": ["Orange Juice", "Apple Juice", "Milk", "Multivitamin", "Oat Drink", "Pineapple"],
    "milk": ["Whole Milk", "Semi Skimmed", "Skimmed", "Oat Milk", "Chocolate Milk", "Lactose Free"],
    "pizza": ["Margherita", "Pepperoni", "Four Cheese", "Hawaiian", "Veggie Supreme", "BBQ Chicken", "Funghi"],
    "tub": ["Vanilla", "Chocolate", "Strawberry", "Mint Chip", "Cookie Dough", "Caramel", "Pistachio"],
    "candy": ["Gummy Bears", "Sour Worms", "Fruit Chews", "Toffees", "Jelly Beans", "Mints", "Licorice", "Cola Bottles"],
    "yoghurt": ["Strawberry", "Natural", "Vanilla", "Peach", "Greek Style", "Blueberry", "Cherry"],
}
TAGS = ["NEW!", "50% MORE", "FAMILY SIZE", "ORGANIC", "WHOLEGRAIN", "LOW FAT", "VALUE", "PREMIUM", "SALE", "BIG PACK",
        "ZERO SUGAR", "CLASSIC"]
WEIGHTS = {"solid": ["250 g", "400 g", "500 g", "750 g", "1 kg", "2 x 500 g"],
           "liquid": ["330 ml", "500 ml", "750 ml", "1 L", "1.5 L", "2 L"],
           "count": ["4 rolls", "6 rolls", "9 rolls", "12 rolls", "2 x 100 sheets"]}
MEASURE = {"cereal": "solid", "can": "solid", "jar": "solid", "pasta": "solid", "jug": "liquid", "pack": "count",
           "spray": "liquid", "soap": "liquid", "drink": "liquid", "carton": "liquid", "milk": "liquid", "yoghurt": "solid",
           "pizza": "solid", "tub": "liquid", "candy": "solid"}
PALETTES = [
    [(200, 30, 35), (250, 210, 40), (255, 255, 255)], [(20, 70, 160), (250, 250, 250), (230, 40, 40)],
    [(30, 130, 60), (245, 235, 200), (120, 70, 30)], [(250, 130, 20), (40, 40, 40), (255, 255, 255)],
    [(110, 40, 140), (250, 200, 60), (255, 255, 255)], [(240, 230, 210), (150, 30, 30), (40, 40, 40)],
    [(20, 20, 20), (230, 180, 60), (255, 255, 255)], [(0, 150, 170), (255, 255, 255), (250, 100, 60)],
    [(250, 200, 220), (180, 30, 90), (255, 255, 255)], [(90, 60, 30), (240, 210, 150), (250, 250, 240)],
    [(200, 230, 120), (40, 90, 30), (255, 255, 255)], [(255, 250, 240), (30, 90, 170), (220, 40, 40)],
    [(60, 60, 70), (240, 100, 40), (230, 230, 230)], [(170, 20, 20), (255, 255, 255), (20, 20, 20)],
]
# Each kind: the product face's width and height in meters (the label's proportions), the words, and the share of the
# face the label covers (cans' and jars' labels are a band: the rest of the face is the plain packaging).
KINDS = {
    "Cereal": (0.22, 0.28, "cereal"), "Can": (0.07, 0.104, "can"), "Jar": (0.094, 0.09, "jar"),
    "Pasta": (0.12, 0.21, "pasta"), "Jug": (0.12, 0.11, "jug"), "Pack": (0.17, 0.13, "pack"),
    "Spray": (0.08, 0.08, "spray"), "Soap": (0.075, 0.07, "soap"), "Drink": (0.1, 0.068, "drink"),
    "Carton": (0.09, 0.2, "carton"), "Milk": (0.068, 0.05, "milk"), "Yoghurt": (0.06, 0.075, "yoghurt"),
    "Pizza": (0.3, 0.3, "pizza"), "Tub": (0.14, 0.14, "tub"), "Candy": (0.1, 0.11, "candy"),
}


def font(name, size):
    try:
        return ImageFont.truetype(FONTS + name, size)
    except OSError:
        return ImageFont.truetype(FONTS + "arialbd.ttf", size)


def brand(rng):
    name = "".join(rng.choice(SYLLABLES) for _ in range(rng.choice([2, 2, 3]))).capitalize()
    return name + rng.choice(["", "", "", "'s", " & Co", " Farm", " Bros"])


def fit(draw, text, face, width, start):
    size = start
    while size > 8:
        f = font(face, size)
        if draw.textlength(text, font=f) <= width:
            return f
        size -= 2
    return font(face, 8)


def centered(draw, y, text, f, fill, width, stroke=None):
    w = draw.textlength(text, font=f)
    kwargs = {"stroke_width": max(1, f.size // 14), "stroke_fill": stroke} if stroke else {}
    draw.text(((width - w) / 2, y), text, font=f, fill=fill, **kwargs)


def illustration(draw, rng, box, colors):
    """A simple picture of the product: fruit, a bowl, waves or a sun."""
    x0, y0, x1, y1 = box
    cx, cy, r = (x0 + x1) / 2, (y0 + y1) / 2, min(x1 - x0, y1 - y0) / 2
    kind = rng.randrange(5)
    if kind == 0:  # fruit
        for _ in range(rng.randint(2, 4)):
            rr = r * rng.uniform(0.35, 0.55)
            px, py = cx + rng.uniform(-0.5, 0.5) * r, cy + rng.uniform(-0.4, 0.4) * r
            c = rng.choice([(220, 40, 30), (250, 160, 20), (240, 220, 40), (90, 170, 40), (140, 40, 120)])
            draw.ellipse([px - rr, py - rr, px + rr, py + rr], fill=c, outline=(40, 20, 10), width=3)
            draw.ellipse([px - rr * 0.4, py - rr * 0.7, px - rr * 0.05, py - rr * 0.35], fill=(255, 255, 255))
            draw.line([px, py - rr, px + rr * 0.2, py - rr * 1.3], fill=(70, 120, 30), width=5)
    elif kind == 1:  # bowl
        draw.pieslice([cx - r, cy - r * 0.9, cx + r, cy + r * 0.9], 0, 180, fill=colors[1], outline=(40, 40, 40), width=3)
        for _ in range(12):
            px, py = cx + rng.uniform(-0.8, 0.8) * r, cy - rng.uniform(0, 0.25) * r
            draw.ellipse([px - r * 0.12, py - r * 0.12, px + r * 0.12, py + r * 0.12], fill=(230, 180, 80), outline=(150, 90, 30))
    elif kind == 2:  # waves
        for k in range(4):
            pts = [(x0 + t * (x1 - x0) / 20, cy + k * r * 0.25 + math.sin(t / 2 + k) * r * 0.12) for t in range(21)]
            draw.line(pts, fill=colors[(k % 2) + 1], width=max(3, int(r * 0.1)))
    elif kind == 3:  # sun
        for a in range(0, 360, 20):
            ra = math.radians(a)
            draw.line([cx, cy, cx + math.cos(ra) * r, cy + math.sin(ra) * r], fill=colors[1], width=max(2, int(r * 0.08)))
        draw.ellipse([cx - r * 0.5, cy - r * 0.5, cx + r * 0.5, cy + r * 0.5], fill=colors[2], outline=colors[1], width=4)
    else:  # leaves
        for k in range(5):
            a = math.radians(-150 + k * 30)
            px, py = cx + math.cos(a) * r * 0.5, cy + math.sin(a) * r * 0.5
            draw.ellipse([px - r * 0.3, py - r * 0.15, px + r * 0.3, py + r * 0.15], fill=(60, 140, 50), outline=(20, 60, 20), width=2)


def barcode(draw, rng, x, y, w, h):
    draw.rectangle([x - 4, y - 4, x + w + 4, y + h + 14], fill=(255, 255, 255))
    px = x
    while px < x + w:
        bw = rng.choice([1, 2, 2, 3, 4])
        if rng.random() < 0.55:
            draw.rectangle([px, y, px + bw - 1, y + h], fill=(0, 0, 0))
        px += bw
    draw.text((x, y + h + 1), "".join(str(rng.randrange(10)) for _ in range(12)), font=font("arial.ttf", 11), fill=(0, 0, 0))


def label(rng, width_m, height_m, words):
    """One label, drawn at the face's proportions, its long side 512 pixels."""
    scale = CELL / max(width_m, height_m)
    w, h = max(64, int(width_m * scale)), max(64, int(height_m * scale))
    colors = list(rng.choice(PALETTES))
    if rng.random() < 0.3:
        colors[0], colors[1] = colors[1], colors[0]
    img = Image.new("RGB", (w, h), colors[0])
    d = ImageDraw.Draw(img)
    layout = rng.randrange(4)
    # Background: bands, a diagonal sash, a gradient or plain.
    if layout == 0:
        d.rectangle([0, int(h * 0.62), w, int(h * 0.8)], fill=colors[1])
        d.rectangle([0, int(h * 0.8), w, h], fill=colors[2])
    elif layout == 1:
        d.polygon([(0, h * 0.55), (w, h * 0.3), (w, h * 0.45), (0, h * 0.7)], fill=colors[1])
    elif layout == 2:
        for k in range(h):
            t = k / h
            c = tuple(int(colors[0][i] * (1 - t * 0.5) + colors[2][i] * t * 0.5) for i in range(3))
            d.line([0, k, w, k], fill=c)
    margin = w * 0.07
    face = rng.choice(DISPLAY)
    name = brand(rng)
    product = rng.choice(WORDS[words])
    # The brand, big, near the top; the product's name under it.
    f = fit(d, name, face, w - 2 * margin, int(h * 0.2))
    by = int(h * rng.uniform(0.05, 0.12))
    centered(d, by, name, f, colors[2] if layout != 0 else colors[1], w, stroke=(0, 0, 0) if rng.random() < 0.5 else None)
    pf = fit(d, product.upper(), rng.choice(DISPLAY), w - 2 * margin, int(h * 0.09))
    py = by + f.size + int(h * 0.02)
    centered(d, py, product.upper(), pf, (255, 255, 255) if sum(colors[0]) < 380 else (20, 20, 20), w)
    # A picture of it.
    top = py + pf.size + int(h * 0.03)
    illustration(d, rng, (margin, top, w - margin, top + (h - top) * 0.5), colors)
    # A tag: a starburst or a ribbon.
    if rng.random() < 0.55:
        tag = rng.choice(TAGS)
        r = w * 0.17
        cx, cy = w - r * 1.05, top + r * 1.1
        pts = [(cx + math.cos(math.radians(a)) * (r if i % 2 == 0 else r * 0.75), cy + math.sin(math.radians(a)) * (r if i % 2 == 0 else r * 0.75))
               for i, a in enumerate(range(0, 360, 15))]
        d.polygon(pts, fill=(250, 220, 30) if colors[0] != (250, 200, 40) else (230, 40, 40))
        tf = fit(d, tag, "impact.ttf", r * 1.4, int(r * 0.45))
        tw = d.textlength(tag, font=tf)
        d.text((cx - tw / 2, cy - tf.size * 0.6), tag, font=tf, fill=(200, 20, 20))
    # The weight, the fine print and, on most, a barcode.
    wf = font(rng.choice(DISPLAY), max(10, int(h * 0.055)))
    d.text((margin, h * 0.85), rng.choice(WEIGHTS[MEASURE[words]]), font=wf, fill=(255, 255, 255) if layout == 0 or sum(colors[0]) < 380 else (20, 20, 20))
    small = font(rng.choice(PLAIN), max(7, int(h * 0.018)))
    for k in range(3):
        d.text((margin, h * (0.92 + k * 0.022)), "Ingredients: " + " ".join(rng.choice(SYLLABLES) for _ in range(8)),
               font=small, fill=(30, 30, 30) if sum(colors[2]) > 380 else (230, 230, 230))
    if rng.random() < 0.6 and w > 120:
        barcode(d, rng, int(w * 0.62), int(h * 0.84), int(w * 0.3), int(h * 0.07))
    return img


def atlas(kind, width_m, height_m, words, seed):
    rng = random.Random(seed)
    out = Image.new("RGB", (CELL * GRID, CELL * GRID))
    for row in range(GRID):
        for col in range(GRID):
            img = label(rng, width_m, height_m, words).resize((CELL, CELL), Image.LANCZOS)
            out.paste(img, (col * CELL, row * CELL))
    path = os.path.join(OUT, f"Labels_{kind}.png")
    out.save(path)
    print("wrote", path)


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    for i, (kind, (wm, hm, words)) in enumerate(KINDS.items()):
        atlas(kind, wm, hm, words, 1000 + i)
