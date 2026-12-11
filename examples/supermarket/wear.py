"""Gives the supermarket's shapes their wear: dust, grime, scuffs, chips, rust and smudges on every fixture, cart, case
and wall, from functions of the surface (cavity, edge, normal, noise) added to each shape file and wrapped round its
materials by name.

    python examples/supermarket/wear.py

Edits examples/supermarket/shapes/*.slime in place, once: a file that has the kit already is left alone. Product
colours, glass and lights are not touched; the floor and walls have their own (shell.slime, walls.slime).
"""

import os
import re

SHAPES = os.path.join(os.path.dirname(os.path.abspath(__file__)), "shapes")
MARK = "; --- wear (../wear.py)"

KIT = MARK + '''
(defn dust-on [m (amount 0.7) (seed 0)]
  "m with dust settled on what faces up, in drifts."
  (mix m :factor (* amount (remap (y (normal)) 0.5 0.95) (remap (noise :scale 0.25 :octaves 4 :seed seed) 0.25 0.75))
       {:color [0.5 0.48 0.44] :roughness 1}))

(defn grimy [m (amount 0.85) (seed 0)]
  "m with grime gathered in its corners and crevices, in patches."
  (mix m :factor (* amount (remap (cavity :radius 0.05) 0.1 0.7) (remap (noise :scale 0.06 :octaves 4 :seed (+ seed 1)) 0.3 0.7))
       {:color [0.09 0.075 0.06] :roughness 0.85}))

(defn wear-paint [m (bare [0.45 0.45 0.47]) (seed 0)]
  "Painted or powder-coated metal, handled for years: chipped to bare metal at the edges, rust in the deepest chips,
   smudged where hands go, grimy in its corners, dusty on top."
  (let [chips (* (remap (edge :radius 0.008) 0.25 0.7) (remap (noise :scale 0.008 :octaves 5 :seed (+ seed 2)) 0.45 0.6))
        rust (* chips (remap (noise :scale 0.02 :octaves 3 :seed (+ seed 3)) 0.6 0.75))
        smudge (remap (noise :scale 0.15 :octaves 4 :seed (+ seed 4)) 0.4 0.8)]
    (-> (merge m {:roughness (+ 0.42 (* 0.12 smudge))})
        (mix :factor chips {:color bare :roughness 0.35 :metallic 1})
        (mix :factor rust {:color [0.2 0.08 0.03] :roughness 0.9})
        (grimy :amount 0.5 :seed seed)
        (dust-on :seed seed))))

(defn wear-chrome [m (seed 0)]
  "Chrome: fingerprints and smears in its gloss, grime and pitting rust in its crevices."
  (let [prints (remap (noise :scale 0.02 :octaves 4 :seed (+ seed 5)) 0.45 0.75)
        pits (* (remap (cavity :radius 0.05) 0.2 0.8) (remap (noise :scale 0.004 :octaves 3 :seed (+ seed 6)) 0.6 0.7))]
    (-> (merge m {:roughness (+ 0.15 (* 0.35 prints))})
        (mix :factor pits {:color [0.22 0.09 0.03] :roughness 0.9})
        (grimy :amount 0.6 :seed seed)
        (dust-on :amount 0.5 :seed seed))))

(defn wear-plastic [m (seed 0)]
  "Plastic or rubber: scuffed pale at its edges and bumps, grimy, dusty."
  (let [scuffs (* (remap (edge :radius 0.01) 0.2 0.7) (remap (noise :scale 0.01 :octaves 4 :seed (+ seed 7)) 0.4 0.65))]
    (-> m
        (mix :factor (* 0.6 scuffs) {:color [0.6 0.6 0.58] :roughness 0.9})
        (grimy :seed seed)
        (dust-on :seed seed))))

(defn wear-wood [m (seed 0)]
  "Wood: worn pale at its edges, dark with grime in its joints, dusty."
  (-> m
      (mix :factor (* 0.6 (remap (edge :radius 0.01) 0.2 0.8)) {:color [0.62 0.5 0.36] :roughness 0.9})
      (grimy :seed seed)
      (dust-on :seed seed)))

(defn wear-card [m (seed 0)]
  "Cardboard or paper: water stains, crushed pale corners, dust."
  (let [stains (remap (noise :scale 0.08 :octaves 5 :seed (+ seed 8)) 0.62 0.68)]
    (-> m
        (mix :factor (* 0.35 stains) {:color [0.3 0.22 0.12] :roughness 0.95})
        (mix :factor (* 0.5 (remap (edge :radius 0.01) 0.3 0.9)) {:color [0.75 0.68 0.55] :roughness 1})
        (dust-on :seed seed))))

'''

PAINT = {"trim", "store-green", "fixture", "powder", "body-white", "metal", "cap", "frame-grey", "dark-trim", "skirting",
         "inner-white", "base-grey", "cart-grey", "zinc", "zinc-dark", "steel", "grid", "slot-red", "promo-red",
         "border-green", "sign-yellow", "sign-white", "dark", "black", "white", "red"}
CHROME = {"chrome", "silver", "shelf-wire"}
PLASTIC = {"green-plastic", "flap-plastic", "red-plastic", "rubber", "tyre", "handle-blue", "handle-black", "basket",
           "dustpan-red", "mat-black", "top-mat", "screen-mat", "crate-mat", "cap-mat", "bottle-plastic"}
WOOD = {"wood", "wood-light", "wood-dark", "wood-end", "crate-wood", "wicker", "wicker-dark"}
CARD = {"cardboard", "kraft", "paper", "card-white", "tape", "paper-white"}
# Files whose white, red, black and dark are fixtures, not products.
FIXTURE_COLOURS = {"fittings.slime", "checkout.slime", "service-desk.slime", "entry-gate.slime", "wet-floor-sign.slime",
                   "aisle-sign.slime", "railing.slime", "pallet-jack.slime", "bottle-return.slime", "shopping-cart.slime"}
SKIP = {"shell.slime", "walls.slime", "ceiling.slime"}


def wrap(text, name):
    if name in CHROME:
        return "wear-chrome"
    if name in PLASTIC:
        return "wear-plastic"
    if name in WOOD:
        return "wear-wood"
    if name in CARD:
        return "wear-card"
    if name in PAINT:
        return "wear-paint"
    return None


def process(path):
    name = os.path.basename(path)
    if name in SKIP:
        return
    s = open(path, encoding="utf-8").read()
    if MARK in s:
        return
    s = re.sub(r"\(def cavity ", "(def hollow ", s)
    s = re.sub(r"(?<=[\s(])cavity(?=[\s)])", "hollow", s) if "(def hollow " in s else s
    seed = [0]

    def replace(m):
        mat, body = m.group(1), m.group(2)
        kind = wrap(body, mat)
        if kind is None or ":emission" in body or ":alpha" in body:
            return m.group(0)
        if mat in {"white", "red", "black", "dark"} and name not in FIXTURE_COLOURS:
            return m.group(0)
        seed[0] += 1
        return f"(def {mat} ({kind} {body} :seed {seed[0]}))"

    s, n = re.subn(r"^\(def ([a-z0-9-]+) (\{[^{}\n]*\})\)", replace, s, flags=re.M)
    # The kit goes before the first definition.
    first = re.search(r"^\(def", s, flags=re.M)
    s = s[:first.start()] + KIT + s[first.start():]
    open(path, "w", encoding="utf-8").write(s)
    print(f"{name}: {seed[0]} materials worn")


if __name__ == "__main__":
    for f in sorted(os.listdir(SHAPES)):
        if f.endswith(".slime"):
            process(os.path.join(SHAPES, f))
