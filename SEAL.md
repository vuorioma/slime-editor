# SEAL: Slime Engine Authoring Language

SEAL describes shapes as signed distance fields, written as S-expressions: a tree of primitives, operations and
modifiers, each painted with a material.

```lisp
; mushroom.seal
(defshape mushroom []
  "A mushroom, 0.3 m tall, standing on the floor."
  (materialize "stem"
    (translate [0 0.1 0] (cylinder 0.03 0.2)))
  (materialize "cap"
    (subtract (translate [0 0.18 0] (sphere 0.12))
              (half-space [0 1 0] :offset 0.18))))
```

# Part 1: The language

## Syntax

A file is a list of S-expressions: forms that are both code and data.

- **Calls.** `(name args...)` calls a built-in or a `defshape`. Its arguments come in a fixed order: the required
  ones, by position; then the optional ones, by keyword; then the shapes the call works on:
  `(cylinder 0.1 0.5 :round 0.01)`, `(smooth-union 0.02 a b)`, `(rotate [0 1 0] 90 s)`.
- **Keywords only for what is optional.** A required argument is always written in its place, with no keyword. An
  optional one is written with its keyword, or left out to take its default.
- **Values.** `3` is an int, `0.5` a float, `[1 2 3]` a vector, `"steel"` a string, `true` a bool. `;` starts a
  comment.
- **Shapes add up.** Shapes listed one after another make one shape, their union: a `defshape`'s body, or any list of
  shapes, `((helm) (gorget) plate)`.

## Data types

| Type | Written | Holds |
|------|---------|-------|
| `int` | `3`, `-1` | a whole number: counts, `for` indices |
| `float` | `0.5`, `1.`, `1e3` | a number: sizes, positions, angles |
| `bool` | `true`, `false`, `(> a b)` | a condition, for `if` |
| `vec2`, `vec3`, `vec4` | `[1 2 3]`, `(vec3 1)` | 2 to 4 floats: points, sizes, directions |
| `string` | `"steel"` | a material name |
| `shape` | `(sphere 0.1)` | a 3D solid |
| `profile` | `(circle 0.1)` | a 2D outline, made 3D by `extrude` or `revolve` |
| `bone` | a parameter | a joint of the object's rig, given at run time |

Values convert as in GLSL: an int becomes a float where one is needed, math between a float and a vector applies to
every component, and nothing else converts on its own. `/` on two ints divides as ints. A direction (an axis to turn
about, a plane's normal) is a vector, normalized: `[0 1 0]` is up.

## Definitions

```lisp
(defshape name [params] "doc"? body+)   ; a shape; its body is the union of its forms
(defproxy name [params] body+)          ; a cheap stand-in for shape name, used for its shadows
(def name value)                        ; a named value or shape for the whole file
(let [a 1.0  b (* a 2)] body)           ; named values for body
(import "file")                         ; the definitions of another file
```

The file's **main shape** is the `defshape` named like the file: `crate.seal` defines `crate`. Every other `defshape`
is a helper. SEAL has no side effects: using a `def`, a `let` or a helper call twice is the same as writing its form
out twice.

A parameter is a name, or a name and its default in a list: `[center (radius 0.05)]`. Types are never declared: a
parameter's type comes from its default, or from how it is used (`s` is a shape if `onion` takes it).

A helper is called like a built-in: parameters without a default by position, those with one by keyword or left out:
`(fan [0 1 0])`, `(fan [0 1 0] :radius 0.08)`.

- **Main shape:** its parameters are set by each object at run time. Each needs a default, so the shape can be shown
  on its own, except a bone.
- **`defproxy`:** lists the same names as its `defshape`, in the same order, with no defaults.

## Run-time parameters

Each object that uses a shape gives the main shape's parameters their values, which can change while it runs: two
crates can have different sizes, and a crate can grow, without compiling the file again. The shape's bounds follow.

- **Run time is contagious.** A value computed from a run-time parameter is run time too: `(* 0.5 size)` changes
  when `size` does. It can go anywhere a number or vector goes.
- **What decides how many shapes there are must be constant:** `for` ranges, the corners of `polygon`, the counts of
  `repeat` and `repeat-polar`, and the `octaves` of `noise`.

## Repetition and conditions

```lisp
(for [i (range 3)] body)          ; one copy per i = 0, 1, 2: their union
(for [i (range 1 4)] body)        ; i = 1, 2, 3
(for [i (range -1 2 2)] body)     ; i = -1, 1: from, to (not included), step
(for [i [-1 1]] body)             ; each element of a constant vector
(if condition then else)          ; then or else, two values of one type
```

`if` picks a number, a vector, a shape or a profile, wherever one goes. On a run-time condition both branches are
kept, and the condition picks one as the object runs. Inside an operation, the copies of `for` become separate
arguments: `(smooth-union 0.01 (for [i (range 3)] ...))` blends the three copies.

## Math

Math works on numbers and vectors, per component, as in GLSL: `(* 0.5 size)`, `(- radius 0.003)`.

| Kind | Functions |
|------|-----------|
| Arithmetic | `+ - * /` (any number of arguments; `(- x)` negates), `mod` |
| Comparison | `< <= > >= = !=`, `and`, `or`, `not` |
| Basic | `abs`, `sign`, `min`, `max`, `clamp`, `saturate`, `floor`, `ceil`, `fract` |
| Powers | `sqrt`, `pow`, `exp`, `log` |
| Trigonometry | `sin`, `cos`, `tan`, `asin`, `acos`, `atan`, `atan2` (radians); `radians`, `degrees`; `pi` |
| Interpolation | `lerp`, `step`, `smoothstep` |
| Vectors | `(vec3 x y z)` (also `vec2`, `vec4`, from numbers or shorter vectors; `(vec3 a)` fills every component with `a`); `(x v)`, `(y v)`, `(z v)`, `(w v)`; `length`, `distance`, `dot`, `cross`, `normalize` |
| Bones | `(rest b)`: where bone `b`'s joint is at rest, a vec3 |

Every error is found when the file compiles, and names the file, the line, the `defshape` and the form.

# Part 2: Shapes

## Conventions

A shape is a tree. Its leaves are **primitives**: a sphere, a box, a cylinder. **Modifiers** move, turn, copy and
paint what is under them. **Operations** combine shapes: add them, cut one from another, blend them.

- **Meters, full sizes.** A `size`, `height`, `width`, `length`, `depth` or `thickness` is the whole extent, end to
  end: `(box [1 2 3])` is 1 m wide, 2 m tall and 3 m deep. Only `r`, `radius` and `radii` are radii.
- **Axes.** Right-handed, Y up. +X is the shape's left, +Y up, +Z forward, the way it faces. The floor is Y = 0.
- **A shape stands on the floor at its origin**, facing +Z.
- **Primitives are centered on the origin and stand upright**, along Y: a cylinder is a post, a torus lies flat like
  a ring on a table.
- **Profiles** are 2D, drawn in the XY plane as if on the shape's front.
- **Angles are degrees**, and turn by the right-hand rule: `(rotate [0 1 0] 90 ...)` turns +Z to +X. Only the math
  functions take radians.

## Primitives

Positional arguments follow one order: radii, then lengths, then angles. So `cone` and `round-cone` both take
`bottom top height`. Those marked *from/to* can instead be placed between two points with `:from` and `:to`, which
replace the height: `(capsule 0.05 :from a :to b)`.

**Limits.** Sizes are never negative, and greater than 0 unless the table says otherwise. A constant outside the
limits is an error; a run-time value is clamped.

**Rounding** (`:round`, default 0) rounds the edges with that radius, inside the size, at most half the smallest
size.

| Form | Shape |
|------|-------|
| `(sphere r)` | a ball of radius `r` |
| `(box size)` | a box `size` big (vec3: width, height, depth); `:round` |
| `(box-frame size thickness)` | the twelve edges of a box `size` big, as bars `thickness` thick, inside the box |
| `(ellipsoid radii)` | an ellipsoid with radius `x`, `y`, `z` of `radii` along each axis |
| `(capsule r height)` | a ball of radius `r` swept up and down, `height` tall caps included (at least `2 * r`). *from/to*: the caps' centers |
| `(cylinder r height)` | radius `r`, `height` tall; `:round` rounds its rims. *from/to* |
| `(cone bottom top height)` | radius `bottom` at the bottom and `top` at the top; one radius may be 0. *from/to* |
| `(round-cone bottom top height)` | a ball of radius `bottom` and one of radius `top`, their centers `height` apart, joined by a cone. *from/to*: the balls' centers |
| `(torus r thickness)` | a ring lying flat in XZ, `r` from the center to the middle of the tube, the tube `thickness` thick |
| `(hex-prism width height)` | a hexagonal prism, `width` across from side to side, corners on ±X |
| `(pyramid base height)` | a square base `base` wide, the apex `height` above it |
| `(half-space normal)` | everything on the side of a plane through the origin that `normal` points away from; `:offset` moves the plane along `normal`. Infinite: use it to cut or paint |

### Profiles

2D shapes in the XY plane, centered on the origin. Points and sizes are vec2.

| Form | Arguments |
|------|-----------|
| `(circle r)` | |
| `(rectangle size)` | `:round` |
| `(segment a b)` | a line from `a` to `b` |
| `(triangle a b c)` | corners |
| `(polygon corners...)` | corners, in order |
| `(trapezoid bottom top height)` | `bottom`, `top` widths |
| `(arc r thickness aperture)` | a stroke `thickness` thick, `aperture` degrees long, centered on +Y |

```lisp
(extrude depth profile)         ; pushed along Z, depth thick, centered on Z = 0
(revolve offset profile)        ; spun about Y
```

**Revolve** reads the profile at `(d - offset, y)` for a point `d` from the Y axis at height `y`. A solid (a column, a
vase): offset 0, the profile drawn on +X. A ring: a profile centered on X = 0, offset the ring's radius.

```lisp
(revolve 0 (trapezoid 0.14 0.08 0.34))      ; a solid column, 0.14 wide at the foot and 0.08 at the top
(revolve 0.3 (circle 0.02))                 ; a ring of radius 0.3, 0.04 thick
```

Operations, `round` and `onion` take profiles as well as shapes, but not both at once. `translate` (vec2),
`rotate` (degrees only, in the XY plane), `scale` and `mirror` (vec2 normals) move profiles. Other modifiers take shapes
only.

## Operations

The smooth ones take `k` first, the size of the blend.

| Form | Meaning |
|------|---------|
| `(a b ...)` or `(union a b ...)` | inside any |
| `(smooth-union k a b ...)` | union, the joints blended, and their materials with them |
| `(intersect a b ...)`, `(smooth-intersect k a b ...)` | inside all |
| `(subtract a b ...)`, `(smooth-subtract k a b ...)` | `a` without the rest; the cut keeps `a`'s material |
| `(paint material region shape)` | `shape`, its surface painted `material` inside `region` |
| `(split a b ...)` | a union, each argument a part of its own |

**Split** marks how a shape breaks into parts, which the engine culls one by one: a ray near the shape evaluates only
the parts it comes near. Nested splits make a hierarchy. Split where pieces meet with a plain union, into parts that
overlap little; anything that blends, cuts or paints across two pieces goes in one part. A `split` directly under a
modifier, a union or another `split` makes parts; anywhere else it is a plain union.

## Modifiers

Each takes one or more shapes after its arguments. Those that move space act about the origin.

| Form | Meaning |
|------|---------|
| `(materialize "steel" ...)` | painted with the material named `"steel"`. The innermost wins, and every shape in the main shape must be inside one |
| `(translate v ...)` | moved by `v` |
| `(rotate axis deg ...)` | turned by `deg` degrees about the direction `axis`. Nested ones apply innermost first |
| `(scale k ...)` | scaled by `k`, a float, or a vec3 to scale each axis on its own: `(scale [1 0.5 1] s)` squashes `s` to half its height. An uneven scale makes the march slower, the more the farther apart its factors |
| `(mirror normal... ...)` | the shapes and their mirror image across the plane through the origin facing each `normal`: `(mirror [1 0 0] [0 0 1] s)` makes four copies. Model them on the side the normals point to |
| `(repeat spacing counts ...)` | copies on a grid, `spacing` (vec3, meters) apart, `counts` (vec3 of whole numbers) copies along each axis, centered on the origin. A count of 1 is not repeated |
| `(repeat-polar count ...)` | `count` copies turned evenly about Y. **Model the first copy on +X** |
| `(elongate length ...)` | pulled apart by `length` (vec3) along each axis, the cross section at the origin filling the gap |
| `(twist deg-per-meter ...)`, `(bend deg-per-meter ...)` | twisted about Y, bent along X |
| `(round r ...)` | inflated by `r` |
| `(onion thickness ...)` | hollowed into a shell `thickness` thick, centered on the surface |
| `(displace amplitude frequency ...)`, `(noise amplitude frequency octaves ...)` | waves or fractal noise on the surface |
| `(on-bone b ...)` | follows bone `b`: see **Bones** |

`mirror`, `repeat` and `repeat-polar` cost the same as one copy, because they fold space: each point is moved into one
region of space and the shape is evaluated there. So **each copy must stay inside its own region of space**, or it is cut where it crosses
into the next. For copies that overlap, differ or blend, use `for`.

## Bones

A bone parameter is a joint of the object's rig. `(on-bone b s...)` makes its shapes follow that joint, rigidly.
Model them where they are in the rest pose, in the main shape's coordinates: `(rest b)` is where the joint is.

```lisp
(on-bone head (translate (+ (rest head) [0 0.1 0]) (sphere 0.12)))
```

Nothing that moves space goes around `on-bone`: not `translate`, `rotate`, `scale`, `mirror`, `repeat` or the other
modifiers, nor a helper called from inside one. Operations, `split` and `materialize` may enclose it; any modifier may
go inside it. A rigged shape is not scaled as a whole.

## Examples

### A crate

```lisp
; crate.seal
(defshape crate [(size [1 1 1])]
  "A wooden crate standing on the floor, with dark bands across its planks and iron at the edges."
  (translate (vec3 0 (* 0.5 (y size)) 0)
    (materialize "wood"
      (paint "dark-wood"
        (for [i (range -2 3)]
          (translate (vec3 0 (* 0.2 i (y size)) 0) (box (vec3 (+ (x size) 0.1) 0.006 (+ (z size) 0.1)))))
        (box size)))
    (materialize "iron"
      (box-frame (+ size 0.01) 0.04))))

(defproxy crate [size]
  (translate (vec3 0 (* 0.5 (y size)) 0) (box size)))
```

### A rigged desk lamp

Turned and extruded parts, a painted switch and band, smooth joints, and arms on the bones of a rig, split into
parts. The rig has three joints: `lower-arm` on top of the base, `upper-arm` at the elbow and `head` where the shade
hangs.

```lisp
; desk_lamp.seal

(defshape base []
  "A turned base, 0.32 m across and 0.05 m tall, standing on the floor."
  (materialize "cast-iron"
    (revolve 0 (polygon [0 0] [0.16 0] [0.16 0.015] [0.11 0.04] [0.03 0.05] [0 0.05]))))

(defshape switch []
  "A rocker switch facing +Z: a black plate with a red rocker on its face."
  (materialize "black-plastic"
    (paint "switch-red" (translate [0 0 0.006] (box [0.02 0.012 0.01]))
      (extrude 0.012 (rectangle [0.05 0.03] :round 0.006)))))

(defshape arm-bar [a b]
  "One arm from a to b, in the YZ plane: twin rods and a knuckle at each end."
  (materialize "aluminium"
    (smooth-union 0.01
      (mirror [1 0 0] (capsule 0.006 :from (+ a [0.018 0 0]) :to (+ b [0.018 0 0])))
      (translate a (sphere 0.02))
      (translate b (sphere 0.02)))))

(defshape shade []
  "A conical shade, its pivot at its middle, open at the bottom, with a cream band and a bulb inside."
  (materialize "green-enamel"
    (paint "cream" (translate [0 -0.03 0] (box [0.3 0.012 0.3]))
      (subtract (onion 0.004 (revolve 0 (trapezoid 0.24 0.08 0.16)))
                (half-space [0 1 0] :offset -0.075))))
  (materialize "bulb" (translate [0 -0.04 0] (sphere 0.035))))

(defshape desk-lamp [lower-arm upper-arm head]
  "A desk lamp, about 0.7 m tall at rest, its arms bending at the rig's joints."
  (split
    (base)
    (translate [0 0.03 0.13] (rotate [1 0 0] -60 (switch)))
    (smooth-union 0.015
      (on-bone lower-arm (arm-bar (rest lower-arm) (rest upper-arm)))
      (on-bone upper-arm (arm-bar (rest upper-arm) (rest head))))
    (on-bone head
      (translate (rest head) (rotate [1 0 0] 30 (shade))))))
```

The two arms blend, so they are one part; the base, the switch and the head are three more.
