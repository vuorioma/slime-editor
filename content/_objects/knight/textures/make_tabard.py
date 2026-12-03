"""Paints the tabard's textures from Cloth_Albedo.jpg and the front reference image (knight/front.png):

TabardFront_Albedo.png  the chest: the cloth with two brass lines and the rampant lion, cut from the reference
TabardBack_Albedo.png   the back: the cloth with the two lines
TabardPanel_Albedo.png  a hanging panel, mapped once over it: the cloth with a brass border and a chevron

The cloth is tinted here as the Tabard cloth material tints it (kClothTint, in linear color), so the painted textures
use a white tint and meet the plain cloth without a seam. The chest and back cover 0.6 m, two repeats of the cloth's
0.3 m each way, in the shape's (x, y) with y up the rows (as the shader projects the plain cloth), so knight.slang
maps them with uv = (x, y) and the cloth lines up. Run with Python 3 and Pillow and numpy:

    python make_tabard.py
"""
from pathlib import Path

import numpy as np
from PIL import Image, ImageFilter

HERE = Path(__file__).parent
kClothTint = np.array([0.45, 0.5, 0.7])
kBrass = np.array([0.5, 0.31, 0.09])  # linear: gold thread, deeper than the brass plate, which is metallic
kClothRepeat = 0.3  # meters, as the Tabard cloth material
kSize = 2048
kSpan = 0.6  # meters the chest and back textures cover each way


def to_linear(c):
    return np.where(c <= 0.04045, c / 12.92, ((c + 0.055) / 1.055) ** 2.4)


def to_srgb(c):
    c = np.clip(c, 0, 1)
    return np.where(c <= 0.0031308, c * 12.92, 1.055 * c ** (1 / 2.4) - 0.055)


def save(linear, name):
    Image.fromarray((to_srgb(linear) * 255 + 0.5).astype(np.uint8)).save(HERE / name)


def cloth(width, height, meters_per_pixel):
    """The tinted cloth, linear, width x height pixels of meters_per_pixel each."""
    tile = Image.open(HERE / "Cloth_Albedo.jpg").convert("RGB")
    size = round(kClothRepeat / meters_per_pixel)
    tile = to_linear(np.asarray(tile.resize((size, size), Image.LANCZOS), dtype=np.float64) / 255) * kClothTint
    reps = (height // size + 1, width // size + 1, 1)
    return np.tile(tile, reps)[:height, :width]


def segment_distance(px, py, a, b):
    """Distance from each (px, py) to the segment a-b."""
    ab = np.subtract(b, a)
    t = np.clip(((px - a[0]) * ab[0] + (py - a[1]) * ab[1]) / np.dot(ab, ab), 0, 1)
    return np.hypot(px - a[0] - ab[0] * t, py - a[1] - ab[1] * t)


def stitched(base, mask, color, shade=None):
    """base with color laid over where mask (0..1) is, darkened at its edge like a stitched border."""
    edge = np.clip(1 - np.abs(mask - 0.5) * 2, 0, 1) ** 2
    paint = color * (1 if shade is None else shade[..., None]) * (1 - 0.45 * edge[..., None])
    return base * (1 - mask[..., None]) + paint * mask[..., None]


def lines_mask(x, y):
    """The two brass lines down the tabard, 1.4 cm wide at x = +-0.105 from y = 1.16 to 1.49, antialiased."""
    d = np.maximum(np.abs(np.abs(x) - 0.105) - 0.007, np.abs(y - 1.325) - 0.165)
    return np.clip(0.5 - d / (kSpan / kSize), 0, 1)


def lion(width_m, height_m, ppm):
    """The lion cut from the reference, its mask and its shade, at ppm pixels per meter, image rows down."""
    ref = Image.open(HERE.parent / "front.png").convert("RGB").crop((153, 223, 243, 337))
    w, h = round(width_m * ppm), round(height_m * ppm)
    big = np.asarray(ref.resize((w, h), Image.BICUBIC), dtype=np.float64) / 255
    gold = np.asarray(ref, dtype=np.float64) / 255
    gold = ((gold[..., 0] - gold[..., 2]) > 0.16).astype(np.float64)
    soft = Image.fromarray((gold * 255).astype(np.uint8)).resize((w, h), Image.BICUBIC).filter(ImageFilter.GaussianBlur(w / 400))
    mask = np.clip((np.asarray(soft, dtype=np.float64) / 255 - 0.5) * 6 + 0.5, 0, 1)
    shade = big.mean(axis=2)
    shade = np.clip(shade / np.percentile(shade[mask > 0.9], 80), 0.35, 1.15)
    return mask, shade


def chest(with_lion):
    """The chest or back: kSpan meters from (x, y) = (-0.3, 1.05), rows up y, rolled so a pixel lands on (x, y) mod kSpan."""
    mpp = kSpan / kSize
    img = cloth(kSize, kSize, mpp)
    cols, rows = np.meshgrid(np.arange(kSize), np.arange(kSize))
    x = -0.3 + (cols + 0.5) * mpp
    y = 1.05 + (rows + 0.5) * mpp
    img = stitched(img, lines_mask(x, y), kBrass)
    if with_lion:
        # 0.18 x 0.228 m with its middle at (0.011, 1.344), flipped so its head is up y.
        mask, shade = lion(0.18, 0.228, 1 / mpp)
        mask, shade = mask[::-1], shade[::-1]
        h, w = mask.shape
        c0 = round((0.011 - 0.09 + 0.3) / mpp)
        r0 = round((1.344 - 0.114 - 1.05) / mpp)
        region = img[r0:r0 + h, c0:c0 + w]
        img[r0:r0 + h, c0:c0 + w] = stitched(region, mask, kBrass * 1.1, shade)
    # The cloth repeats every kClothRepeat, so a shift of whole repeats would line up too; this shift puts x = 0 and
    # y = 0 at the texture's corner, as the shader's projection does.
    shift = (round((1.05 % kSpan) / mpp), round((-0.3 % kSpan) / mpp))
    return np.roll(img, shift, axis=(0, 1))


def panel():
    """A hanging panel, 0.23 x 0.67 m, rows down from its top edge: its outline (the point at the bottom), a brass
    border 1.2 cm wide just inside the edge and a chevron over the point."""
    width_m, height_m, sides = 0.23, 0.67, 0.85
    ppm = 2200
    w, h = round(width_m * ppm), round(height_m * ppm)
    img = cloth(w, h, 1 / ppm)
    cols, rows = np.meshgrid(np.arange(w), np.arange(h))
    x = (cols + 0.5) / ppm
    y = (rows + 0.5) / ppm
    hw = width_m / 2
    s = sides * height_m
    corners = [(0, 0), (width_m, 0), (width_m, s), (hw, height_m), (0, s)]
    edge = np.min([segment_distance(x, y, corners[i], corners[(i + 1) % 5]) for i in range(5)], axis=0)
    border = np.abs(edge - 0.014) - 0.006
    chevron = np.min([segment_distance(x, y, (hw, height_m - 0.07), (hw + sign * hw * 0.6, s - 0.05)) for sign in (-1, 1)], axis=0) - 0.004
    d = np.minimum(border, chevron)
    img = stitched(img, np.clip(0.5 - d * ppm, 0, 1), kBrass)
    save(img, "TabardPanel_Albedo.png")


save(chest(True), "TabardFront_Albedo.png")
save(chest(False), "TabardBack_Albedo.png")
panel()
