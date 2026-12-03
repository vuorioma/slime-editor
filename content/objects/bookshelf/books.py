"""books.py seed...: shapes/bookshelf.seal, the bookshelf with the books of each seed, picked by its defconst seed.

The bookshelf's books were drawn from a hash of a seed, which SEAL cannot compute: this computes them once, the way
the Slang shape did (32-bit unsigned arithmetic, float32 sizes), and writes them out as SEAL. Write the file with
    python books.py 1 2 3 8 > shapes/bookshelf.seal
The first seed is seed's default, and the one a seed not listed gets.
"""

import struct
import sys

COVERS = ["red", "blue", "green", "tan", "purple", "white"]
SHELF_TOPS = [0.04, 0.53, 1.02, 1.51]
M = 0xFFFFFFFF


def f32(x):
    return struct.unpack("f", struct.pack("f", x))[0]


def draw(seed, shelf, n):
    """A number in 0..1 for the nth draw of a shelf."""
    h = (seed * 747796405 + shelf * 2891336453 + n * 1181783497 + 12345) & M
    h = ((h ^ (h >> 16)) * 2246822519) & M
    h = ((h ^ (h >> 13)) * 3266489917) & M
    h ^= h >> 16
    return f32((h & 16777215) / 16777216.0)


def books(seed):
    """The helper with a seed's books: each shelf's row, up to six of random widths and heights, a gap after the third."""
    rows = []
    for shelf, top in enumerate(SHELF_TOPS):
        z = f32(-0.74 + draw(seed, shelf, 0) * 0.2)
        row = []
        for i in range(6):
            width = f32(0.04 + draw(seed, shelf, 3 * i + 1) * 0.04)
            height = f32(0.24 + draw(seed, shelf, 3 * i + 2) * 0.14)
            if z + width > 0.74:
                break
            cover = 1 + min(int(draw(seed, shelf, 3 * i + 3) * 6), 5)
            row.append(f'(materialize "book-{COVERS[cover - 1]}" (book {top} {z:.9g} {width:.9g} {height:.9g}))')
            z = f32(z + width + 0.005 + (0.3 if i == 2 else 0.0))
        rows.append(f"    ; shelf {shelf}\n    (" + "\n     ".join(row) + ")")
    return f'(defshape books-{seed} []\n  "The books of seed {seed}, each shelf\'s row a part of its own."\n  (split\n' + "\n".join(rows) + "))"


def main():
    seeds = [int(s) for s in sys.argv[1:]]
    # seed is a defconst, so the ifs fold to one helper, whose split's rows are parts of the bookshelf's split.
    pick = f"(books-{seeds[0]})"
    for seed in reversed(seeds[1:]):
        pick = f"(if (= seed {seed}) (books-{seed}) {pick})"
    print(f"""; bookshelf.seal: a bookshelf filled with books, written by ../books.py for the seeds {", ".join(map(str, seeds))}.
; The books were drawn from a hash of a seed, which SEAL cannot compute: books.py computes them once. The frame and
; each shelf's row of books are parts of their own, so a ray near one row evaluates only that row.

(defconst seed {seeds[0]})  ; which books: {", ".join(map(str, seeds))}; any other is {seeds[0]}

(defshape shelf-frame []
  "The back panel, the sides and five shelves, 0.49 m apart, from 0.02 to 1.98 m."
  (materialize "wood"
    (translate [-0.15 1 0] (box [0.05 2 1.6]))
    (mirror [0 0 1] (translate [0 1 0.78] (box [0.35 2 0.04] :round 0.005)))
    (translate [0 1 0] (repeat [0 0.49 0] [1 5 1] (box [0.35 0.04 1.52] :round 0.005)))))

(defshape book [shelf-top z width height]
  "A book standing on the shelf whose top is at shelf-top, its spine from z to z + width along the shelf."
  (translate (vec3 0.02 (+ shelf-top (* 0.5 height)) (+ z (* 0.5 width)))
    (box (vec3 0.22 height width) :round 0.004)))
""")
    for seed in seeds:
        print(books(seed))
        print()
    print(f"""(defshape bookshelf []
  "A bookshelf 2 m tall, 1.6 m wide (along Z) and 0.35 m deep, filled with the books of seed. Origin on the floor at
   the center of its footprint; the back panel is on -X, so it stands against a wall facing +X."
  (split
    (shelf-frame)
    {pick}))""")


if __name__ == "__main__":
    main()
