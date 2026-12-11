"""A tileable scratch mask: white scratches on black, for a blend's (texture ...) field: textures/Scratches_Mask.png.

Strokes run mostly along a few directions, as handling scratches do, with a scatter of stray ones: long fine hairlines,
shorter deeper ones, and a few gouges. Each is a gently curving polyline drawn at its eight wrapped copies too, so the
image tiles. Drawn at twice the size and scaled down, for smooth edges.
"""
import math
import random
import sys

from PIL import Image, ImageDraw, ImageFilter

SIZE = 1024
SS = 2  # supersampling
W = SIZE * SS
rng = random.Random(7)

image = Image.new('L', (W, W), 0)
draw = ImageDraw.Draw(image)
directions = [rng.uniform(0, math.pi) for _ in range(3)]


def stroke(length, width, value):
    angle = rng.choice(directions) + rng.gauss(0, 0.12) if rng.random() < 0.8 else rng.uniform(0, math.pi)
    x, y = rng.uniform(0, W), rng.uniform(0, W)
    bend = rng.gauss(0, 0.00025)
    points = []
    steps = max(int(length / (8 * SS)), 2)
    for i in range(steps + 1):
        points.append((x, y))
        angle += bend * (length / steps)
        x += math.cos(angle) * length / steps
        y += math.sin(angle) * length / steps
    for dx in (-W, 0, W):
        for dy in (-W, 0, W):
            draw.line([(px + dx, py + dy) for px, py in points], fill=value, width=width, joint='curve')


for _ in range(140):  # fine hairlines
    stroke(rng.uniform(80, 360) * SS, 1 * SS, rng.randint(70, 150))
for _ in range(60):  # deeper scratches
    stroke(rng.uniform(40, 220) * SS, rng.choice([2, 2, 3]) * SS, rng.randint(170, 240))
for _ in range(8):  # gouges
    stroke(rng.uniform(30, 90) * SS, 5 * SS, 255)

image = image.filter(ImageFilter.GaussianBlur(0.6 * SS)).resize((SIZE, SIZE), Image.LANCZOS)
image.save(sys.argv[1] if len(sys.argv) > 1 else "textures/Scratches_Mask.png")
print("wrote", sys.argv[1] if len(sys.argv) > 1 else "textures/Scratches_Mask.png")
