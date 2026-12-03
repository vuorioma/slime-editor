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
              (half-space :+y :offset 0.18))))
```

# Part 1: The language

This part explains how a SEAL file is written and evaluated.

## Syntax

A file is a list of S-expressions: forms that are both code and data.

- **Calls.** `(name args...)` calls a built-in or a `defshape`. Its arguments come in a fixed order: the required
  ones, by position; then the optional ones, by keyword; then the shapes the call works on:
  `(cylinder 0.1 0.5 :round 0.01)`, `(smooth-union 0.02 a b)`, `(rotate :y 90 s)`.
- **Keywords only for what is optional.** A required argument has no keyword: it is always written in its place. An
  optional one is written with its keyword, or left out to take its default. Each argument has one way to be written,
  and keywords are few.
- **Axes are values.** `:x`, `:y`, `:z` name an axis and `:+x` ... `:-z` a direction. They are positional values,
  not keywords: in `(rotate :y 90 s)`, `:y` is the axis and `90` the angle.
- **Values.** `3` is an int, `0.5` a float, `[1 2 3]` a vector, `"steel"` a string, `true` a bool. `;` starts a
  comment.
- **Shapes add up.** Shapes listed one after another make one shape, their union: a `defshape`'s body, or any list of
  shapes, `((helm) (gorget) plate)`.

## Data types

| Type | Written | Holds |
|------|---------|-------|
| `int` | `3`, `-1` | a whole number: counts, `sides`, `octaves`, `for` indices |
| `float` | `0.5`, `1.`, `1e3` | a number: sizes, positions, angles |
| `bool` | `true`, `false`, `(> a b)` | a condition, for `if` |
| `vec2`, `vec3`, `vec4` | `[1 2 3]`, `(vec3 1)` | 2 to 4 floats: points, sizes, directions |
| `string` | `"steel"` | a material name |
| `axis` | `:x`, `:y`, `:z`; `:+x` ... `:-z` | an axis, or a direction along one |
| `shape` | `(sphere 0.1)` | a 3D solid |
| `profile` | `(circle 0.1)` | a 2D outline, made 3D by `extrude` or `revolve` |
| `bone` | a parameter | a joint of the object's rig, given at run time |

Values convert as in GLSL: an int becomes a float where one is needed, never the reverse; math between a float and a
vector applies to every component; and nothing else converts on its own, so `(box 1)` is a `type` error, not a cube.
`/` on two ints divides as ints, so `(/ 1 2)` is 0 and `(/ 1.0 2)` is 0.5. `[1 2 3]` is always a vec3 of floats.

## Definitions

```lisp
(defshape name [params] "doc"? body+)   ; a shape; its body is the union of its forms
(defproxy name [params] body+)          ; a cheap stand-in for shape name, used for its shadows
(def name value)                        ; a named value or shape for the whole file
(let [a 1.0  b (* a 2)] body)           ; named values for body
(import "file")                         ; the definitions of another file
```

The file's **main shape** is the `defshape` named like the file: `crate.seal` defines `crate`. Every other `defshape`
is a helper, which becomes part of the shape wherever it is called.

**Bindings are names, not copies.** SEAL has no side effects and no randomness, so when or how often a binding is
evaluated cannot change the result: using a `def`, a `let` or a helper call twice is exactly the same as writing its
form out twice. A shape bound once and used in two places is two placements of one shape: each becomes its own part,
and changing the definition changes both.

A parameter is a name, or a name with a default:

```lisp
(defshape fan [center (radius :default 0.05)] ...)
(defshape hollow [s (wall :default 0.02)] (onion wall s))
```

Types are never declared. A parameter's type is inferred from how it is used: `s` is a shape because `onion` takes
one, `center` a vec3 because it is passed to `translate`. A default also gives the type: `0.05` is a float,
`[1 1 1]` a vec3, `false` a bool. A parameter whose type nothing settles is a `type` error.

A helper is called like a built-in: the parameters without a default by position, in order; those with a default by
keyword, or left out: `(fan [0 1 0])`, `(fan [0 1 0] :radius 0.08)`.

- **Main shape:** its parameters are set by each object at run time (see below). Each needs a default, so the shape
  can be shown on its own, except a bone, which is found by its use in `on-bone`. They are floats, vectors, bools
  and bones: `(lid-open :default 0)` is a float.
- **Helper:** its parameters are set by its callers, with constants or run-time values alike. A default makes the
  argument optional.
- **`defproxy`:** lists the same names as its `defshape`, in the same order, with no defaults: it takes them from the
  shape.

## Run-time parameters

The main shape's parameters are given a value by each object that uses the shape, and can change while it runs:
two crates can have different sizes, and a crate can grow, without the file being compiled again.

```lisp
(defshape crate [(size :default [1 1 1]) (lid-open :default 0.0) hinge]
  ...)
```

An object gives each parameter a value, or leaves it at its default. The shape's bounds follow the values the
object gives, as they change.

- **Run time is contagious.** A value computed from a run-time parameter is run time too: `(* 0.5 size)` changes
  when `size` does. Pass it anywhere a number or vector goes, to primitives, operations, modifiers and helpers.
- **Not all arguments can be changed at run-time**, because they decide how many shapes there are: `for` ranges, the corners of
  `polygon`, the `sides` of `regular-polygon`, the counts of `repeat` and `repeat-polar`, the axes of `mirror`, and
  the `octaves` of `noise`. Passing a run-time value there is an error.

## Repetition and conditions

```lisp
(for [i (range 3)] body)          ; one copy per i = 0, 1, 2: their union
(for [i (range 1 4)] body)        ; i = 1, 2, 3
(for [i (range -1 2 2)] body)     ; i = -1, 1: from, to (not included), step
(for [i [-1 1]] body)             ; each element of a constant vector
(if condition then else)          ; then or else, two values of one type
```

`if` is an expression: it picks a number, a vector, a shape or a profile, wherever one goes.
`(box [0.4 (if tall 1.2 0.6) 0.4])` picks a height; `(if open (lid-open) (lid-closed))` picks a shape. On a run-time
condition both branches are kept, and the condition picks one as the object runs.

Inside an operation, the copies of `for` become separate arguments:
`(smooth-union 0.01 (for [i (range 3)] (translate [(* 0.08 i) 0 0] (sphere 0.05))))` is
`(smooth-union 0.01 (translate [0 0 0] (sphere 0.05)) (translate [0.08 0 0] (sphere 0.05))
(translate [0.16 0 0] (sphere 0.05)))`. Its range must be constant.

## Math

Math works on numbers and vectors, per component, as in GLSL. It computes sizes and
positions, which can depend on parameters: `(* 0.5 size)`, `(- radius 0.003)`.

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

## Errors

Every error is found when the file compiles; nothing fails while it runs. An error names its kind, the file and line,
the `defshape` it is in, and the form:

```
crate.seal:12: argument error in crate, (cylinder 0.1 0.5 :round ...): :round given twice
```

| Kind | What is wrong | Example |
|------|---------------|---------|
| `syntax` | The text does not read as forms: an unclosed list or string, a stray `)`, a bad number | `(sphere 0.1` |
| `name` | A name is not defined, or defined twice; the file has no main shape | `(spere 0.1)`: unknown `spere`, did you mean `sphere`? |
| `argument` | A required argument missing, too many of them, an unknown or repeated keyword, a keyword before a required argument, arguments that exclude each other (`:from`/`:to` with `:axis` or a height), an `on-bone` inside a modifier | `(box)`: missing `size` |
| `type` | A value of the wrong type, or shapes and profiles mixed | `(sphere [1 2 3])`: `r` expects float, got vec3 |
| `limit` | A constant outside its limits, or a default outside them | `(cylinder -0.1 0.5)`: `r` must be > 0 |
| `constant` | A run-time value where a constant is required | `(for [i (range n)] ...)` with `n` a parameter |
| `definition` | A definition refers to itself, directly or through others; a `defproxy` without its `defshape`, or with other parameters | `(defshape a [] (a))` |
| `material` | Part of the main shape is inside no `materialize` | `(defshape crate [] (box [1 1 1]))` |

Out-of-range values at run time are not errors: they are clamped (see **Primitives** and **Run-time parameters**).

## Output

Evaluating a file gives its **output**: the main shape as a plain tree of built-in nodes. The engine reads only the
output, so any program can make shapes by writing it directly, with no SEAL source at all. It is still
S-expressions, in one canonical form:

- **One form per shape:** `(shape name (params ...) body (proxy body)?)`. `body` is a single node.
- **Only built-in nodes.** Every `def`, `let`, `for`, helper call and `import` is gone: names are replaced by their
  values, loops by their copies, calls by their bodies. A union is always written `(union ...)`, never as a bare
  list.
- **Every optional argument written out**, with its default where the source left it out. Required arguments stay
  positional; the shapes come last.
- **Constants are folded to numbers.** Only what depends on a run-time parameter stays an expression, naming the
  parameter: `(* 0.5 (y size))`. An `if` stays only if its condition is run time.
- **Helper calls leave a name:** `(part "knight/helm" s...)` marks where a helper's body was put. It is the union of
  its shapes and changes nothing about them; it names parts and keeps them addressable.

The crate of **Examples**, evaluated:

```lisp
(shape "crate"
  (params (size :default [1 1 1]))
  (translate (vec3 0 (* 0.5 (y size)) 0)
    (union
      (materialize "wood"
        (paint "dark-wood"
               (union (slab :y (* -0.4 (y size)) 0.006)
                      (slab :y (* -0.2 (y size)) 0.006)
                      (slab :y 0 0.006)
                      (slab :y (* 0.2 (y size)) 0.006)
                      (slab :y (* 0.4 (y size)) 0.006))
          (box size :round 0)))
      (materialize "iron"
        (box-frame (+ size 0.01) 0.04))))
  (proxy
    (translate (vec3 0 (* 0.5 (y size)) 0)
      (box size :round 0))))
```

The `for` became five slabs, `(* 0.2 i (y size))` was folded for each `i`, and the default `:round 0` was written
out. Output follows the same limits as source; a program that writes it directly gets the same errors when the
engine reads it.

# Part 2: Shapes

The built-in nodes: what they make, and how they are measured and placed.

## Conventions

A shape is a tree. Its leaves are **primitives**: a sphere, a box, a cylinder. **Modifiers** move, turn, stretch,
copy and paint what is under them. **Operations** combine shapes: add them, cut one from another, blend them. The
mushroom is two primitives, a cylinder and a sphere; the sphere is cut by a half-space, and the two are painted and
listed side by side.

- **Meters, full sizes.** A `size`, `height`, `width`, `length`, `depth` or `thickness` is the whole extent, end to
  end: `(box [1 2 3])` is 1 m wide, 2 m tall and 3 m deep. Only `r`, `radius` and `radii` are radii.
- **Axes.** Right-handed, Y up. +X is the shape's left, +Y up, +Z forward, the way it faces. The floor is Y = 0.
- **A shape stands on the floor at its origin**, facing +Z: the mushroom's stem starts at Y = 0.
- **Primitives are centered on the origin and stand upright**, along Y: a cylinder is a post, a torus lies flat like
  a ring on a table. `translate` moves one; `:axis` lays it along X or Z.
- **Profiles** are 2D, drawn in the XY plane as if on the shape's front. `extrude` pushes one along Z; `revolve` spins
  one about Y, like a pot on a wheel.
- **Angles are degrees**, and turn by the right-hand rule: counterclockwise, seen from the end of the axis looking
  back at the origin. `(rotate :y 90 ...)` turns +Z to +X. Only the math functions take radians.

## Primitives

Every primitive is centered on the origin: the middle of its box is at (0, 0, 0). The upright ones, along Y, take
`:axis` (`:x`, `:y` or `:z`), which turns their +Y end to the + end of that axis. Those marked *from/to* can instead
be placed between two points: `:from` takes the bottom end, `:to` the top end, and their distance is the height.

Positional arguments, here and for profiles, follow one order: an axis or position first, then radii, then lengths,
then angles and counts. So `cone` and `round-cone` both take `bottom top height`.

`:from` and `:to` go together and set the primitive's position, direction and height all at once, so they replace
`:axis` and the height, which is then left out: `(capsule 0.05 :from a :to b)`. Giving one without the other, or
either with `:axis` or a height, is an `argument` error: `(cylinder 0.1 2 :from a :to b)` has two heights, and nothing
says which one wins. The two points must differ (a `limit` error otherwise), except for `capsule` and `round-cone`,
where equal points give a ball.

**Limits.** Sizes are never negative. A size of 0 is allowed where the table says so, and gives the degenerate shape
it names; elsewhere a size must be greater than 0. A constant outside these limits is an error. A run-time value
outside them is clamped to the nearest one allowed.

**Rounding** (`:round`, default 0) rounds the edges with that radius, inside the size: a rounded box is as big as the
unrounded one. It is at most half the smallest size of the primitive.

| Form | Shape | Limits |
|------|-------|--------|
| `(sphere r)` | a ball of radius `r` | `r` > 0 |
| `(box size)` | a box `size` big (vec3: width, height, depth); `:round` | each > 0 |
| `(box-frame size thickness)` | the twelve edges of a box `size` big, as bars `thickness` thick, inside the box | `thickness` > 0, at most half the smallest size |
| `(ellipsoid radii)` | an ellipsoid with radius `x`, `y`, `z` of `radii` along each axis | each > 0 |
| `(capsule r height)` | upright; a ball of radius `r` swept up and down, `height` tall from end to end, caps included. *from/to*: the centers of the caps | `r` > 0; `height` ≥ `2 * r` (`2 * r`: a ball) |
| `(cylinder r height)` | upright; radius `r`, `height` tall; `:round` rounds its rims. *from/to* | each > 0 |
| `(cone bottom top height)` | upright; radius `bottom` at the bottom and `top` at the top, `height` tall. *from/to* | `height` > 0; radii ≥ 0, not both 0 (one 0: a point) |
| `(round-cone bottom top height)` | upright; a ball of radius `bottom` and one of radius `top`, their centers `height` apart, and the cone that joins them. *from/to*: the balls' centers | radii ≥ 0, not both 0; `height` ≥ 0 |
| `(torus r thickness)` | upright: a ring lying flat in XZ, `r` from the center to the middle of the tube, the tube `thickness` thick | `r` ≥ 0, `thickness` > 0 |
| `(capped-torus r thickness aperture)` | the torus's arc `aperture` degrees long, centered on +Z | `aperture` > 0, at most 360 (the whole ring) |
| `(hex-prism width height)` | upright; a hexagonal prism `height` tall, `width` across from side to side, corners on ±X | each > 0 |
| `(octahedron r)` | corners on the axes, `r` from the center | `r` > 0 |
| `(pyramid base height)` | upright; a square base `base` wide at the bottom, the apex `height` above it | each > 0 |
| `(half-space normal)` | everything on the side of a plane through the origin that `normal` points away from. `normal` is `:+x`, `:-x`, ... `:-z`, or a vec3 (normalized); `:offset` moves the plane `offset` along `normal` | `normal` not 0; `offset` any |
| `(slab axis at thickness)` | everything within `thickness / 2` of the plane across `axis` (`:x`, `:y`, `:z`) at coordinate `at` | `thickness` > 0; `at` any |

`half-space` and `slab` are infinite: use them to cut or paint other shapes, not as shapes of their own.

### Profiles

Profiles are 2D shapes in the XY plane, centered on the origin. Points and sizes are vec2.

| Form | Arguments |
|------|-----------|
| `(circle r)` | |
| `(ellipse radii)` | |
| `(rectangle size)` | `:round` |
| `(segment a b)` | a line from `a` to `b` |
| `(triangle a b c)` | corners |
| `(polygon corners...)` | corners, in order |
| `(regular-polygon r sides)` | `r` from the center to each corner |
| `(trapezoid bottom top height)` | `bottom`, `top` widths |
| `(uneven-capsule bottom top height)` | `bottom`, `top` radii, their centers `height` apart |
| `(arc r thickness aperture)` | a stroke `thickness` thick, `aperture` degrees long, centered on +Y |

Make them 3D:

```lisp
(extrude depth profile)         ; pushed along Z, depth thick, from -depth/2 to +depth/2: centered on Z = 0
(revolve offset profile)        ; spun about Y
```

**Revolve.** A point at distance `d` from the Y axis, at height `y`, is inside where the profile at
`(d - offset, y)` is inside. So the profile's X is the distance from the axis, less `offset`, and the profile left of
`X = -offset` is never used.

- **A solid**, like a column, a vase or a knob: offset 0, and the profile drawn from the axis out, on +X. A profile
  centered on X = 0 works too: only its +X half is used.
- **A ring or tube** around the axis: a profile centered on X = 0 and an offset of the ring's radius.

```lisp
(revolve 0 (trapezoid 0.14 0.08 0.34))      ; a solid column, 0.14 wide at the foot and 0.08 at the top
(revolve 0.3 (circle 0.02))                 ; a ring of radius 0.3, 0.04 thick: a torus
```

**Working on profiles.** Operations, `round` and `onion` take profiles as well as shapes, but not both at once. The
modifiers that move a profile stay in its plane:

| Form | Meaning |
|------|---------|
| `(translate v profile...)` | moved by vec2 `v` |
| `(rotate deg profile...)` | turned `deg` degrees counterclockwise in the XY plane, about the origin |
| `(scale k profile...)` | scaled by `k` about the origin |
| `(stretch v profile...)` | scaled by vec2 `v`, unevenly: `(stretch [2 1] (circle 0.1))` is an ellipse 0.4 wide and 0.2 tall |
| `(mirror :x profile...)`, `(mirror :y ...)` | and its mirror image across X = 0, or Y = 0 |

Other modifiers take shapes only.

## Operations

The smooth ones take `k` first, the size of the blend.

| Form | Meaning |
|------|---------|
| `(a b ...)` or `(union a b ...)` | inside any |
| `(smooth-union k a b ...)` | union, the joints blended |
| `(intersect a b ...)`, `(smooth-intersect k a b ...)` | inside all |
| `(subtract a b ...)`, `(smooth-subtract k a b ...)` | `a` without the rest; the cut keeps `a`'s material |
| `(carve a b ...)` | `a` without the rest; the cut takes their materials |
| `(xor a b)` | in one but not both |
| `(paint material region shape)` | `shape`, its surface painted `material` inside `region` |

## Modifiers

Each takes one or more shapes after its arguments. Those that move space act about the origin.

| Form | Meaning |
|------|---------|
| `(materialize "steel" ...)` | painted with the material named `"steel"`. The innermost `materialize` wins, and every shape in the main shape must be inside one. Where a smooth operation joins two materials, they blend |
| `(translate v ...)` | moved by `v` |
| `(rotate axis deg ...)` | turned by `deg` degrees about `axis`: `:x`, `:y`, `:z`, or a vec3 for any axis. One axis per `rotate`: nested ones apply innermost first, each about the fixed axes around it. `(rotate :y 90 (rotate :x 30 s))` tips `s` forward, then turns it to face +X |
| `(scale k ...)`, `(stretch v ...)` | scaled evenly, or per axis |
| `(mirror axis... ...)` | the shapes and their mirror image across the plane X = 0 for `:x`, and so on. Model them on the + side. One to three axes: `(mirror :x :z s)` makes four copies, one per quarter. A vec3 instead of axes mirrors across the plane facing it, through the origin or moved `:offset` along it: `(mirror [1 0 1] :offset 0.2 s)`; model on the side it points to |
| `(repeat spacing count ...)` | copies on a grid, `spacing` (vec3, meters) apart, `count` copies each way per axis, so `2 * count + 1` in a row. An axis with spacing 0 is not repeated |
| `(repeat spacing from to ...)` | the copies with index `from` to `to` per axis instead, copy 0 at the origin: `(repeat [0.5 0 0] [0 0 0] [9 0 0] (post))` is ten posts along +X. `count`, `from` and `to` count copies, not meters: vec3s of whole numbers, constant, like `[2 0 1]` |
| `(repeat-polar count ...)` | `count` copies turned evenly about Y. **Model the first copy on +X.** `:axis` (`:x`, `:y`, `:z` or a vec3) turns about another axis, where the first copy is where +X goes when +Y turns to the axis: +X for `:z`, -Y for `:x`. `:start deg` (default 0) turns the first copy; `:step deg` (default `(/ 360.0 count)`) sets the angle between copies, for part of a circle |
| `(elongate length ...)` | pulled apart by `length` (vec3) along each axis, the cross section at the origin filling the gap |
| `(twist deg-per-meter ...)`, `(bend deg-per-meter ...)` | twisted about Y, bent along X |
| `(round r ...)` | inflated by `r` |
| `(onion thickness ...)` | hollowed into a shell `thickness` thick, centered on the surface |
| `(displace amplitude frequency ...)`, `(noise amplitude frequency octaves ...)` | waves or fractal noise on the surface |
| `(on-bone b ...)` | follows bone `b`: see **Bones** |

`mirror`, `repeat` and `repeat-polar` cost the same as one copy, because they fold space: each point is moved into one
cell (a side of the mirror, a grid cell, a wedge of the circle) and the shape is evaluated there. So **each copy must
stay inside its own cell**, or it is cut where it crosses into the next. A shape modeled away from +X in
`repeat-polar` falls outside the first wedge and disappears. For copies that overlap, differ or blend, use `for`.

## Bones

A bone parameter is a joint of the object's rig. `(on-bone b s...)` makes its shapes follow that joint as the rig
moves.

**Model in the object's space, at rest.** The shapes under `on-bone` are written where they are when the rig is in its
rest pose, in the main shape's own coordinates: the same space as `(rest b)`, the joint's position at rest. As the
joint turns and moves, they turn and move with it, rigidly.

```lisp
(on-bone head (translate (+ (rest head) [0 0.1 0]) (sphere 0.12)))
```

**Nothing that moves space goes around it.** A bone's pose is given in the object's space, so `on-bone` must not be
inside `translate`, `rotate`, `scale`, `stretch`, `mirror`, `repeat`, `repeat-polar` or the other modifiers, nor in a
helper called from inside one. Operations and `materialize` may enclose it; any modifier may go inside it.

```lisp
(rotate :y 90 (on-bone head (helm)))        ; error: on-bone inside a modifier
(on-bone head (rotate :y 90 (helm)))        ; fine: the helm turned in object space, then following the head
```

A modifier inside `on-bone` still gives all its copies to that one bone: `(on-bone left-arm (mirror :x (arm)))` makes
both arms follow the left one. Put each side on its own bone, with its own `on-bone`. A rigged shape is not scaled as
a whole: give it its size in its own coordinates.

`(on-bone b :from u :to v :end c s...)`, with all three keywords or none, also turns and stretches the shapes so that
the segment from `u` to `v`, both in object space, lies along the bone's rest segment: from `(rest b)` to `(rest c)`,
the joint where the bone ends.

## Examples

### A crate

```lisp
; crate.seal
(defshape crate [(size :default [1 1 1])]
  "A wooden crate standing on the floor, banded with iron at the edges."
  (translate (vec3 0 (* 0.5 (y size)) 0)
    (materialize "wood"
      (paint "dark-wood"
        (for [i (range -2 3)] (slab :y (* 0.2 i (y size)) 0.006))
        (box size)))
    (materialize "iron"
      (box-frame (+ size 0.01) 0.04))))

(defproxy crate [size]
  (translate (vec3 0 (* 0.5 (y size)) 0) (box size)))
```

### A rigged desk lamp

Turned and extruded parts, a carved switch, a painted band, smooth joints, and arms laid on the bones of a rig. The
rig has three joints: `lower-arm` on top of the base, `upper-arm` at the elbow and `head` where the shade hangs.

```lisp
; desk_lamp.seal

(defshape base []
  "A turned base, 0.32 m across and 0.05 m tall, standing on the floor."
  (materialize "cast-iron"
    (revolve 0 (polygon [0 0] [0.16 0] [0.16 0.015] [0.11 0.04] [0.03 0.05] [0 0.05]))))

(defshape switch []
  "A rocker switch facing +Z: a black plate with a red rocker set into its face."
  (materialize "black-plastic"
    (carve (extrude 0.012 (rectangle [0.05 0.03] :round 0.006))
           (materialize "switch-red" (translate [0 0 0.006] (box [0.02 0.012 0.01]))))))

(defshape arm-bar []
  "One arm, modeled straight up from the origin to [0 0.3 0]: twin rods and a knuckle at each end."
  (materialize "aluminium"
    (smooth-union 0.01
      (mirror :x (translate [0.018 0.15 0] (capsule 0.006 0.3)))
      (sphere 0.02)
      (translate [0 0.3 0] (sphere 0.02)))))

(defshape shade []
  "A conical shade, its pivot at its middle, open at the bottom, with a cream band and a bulb inside."
  (materialize "green-enamel"
    (paint "cream" (slab :y -0.03 0.012)
      (subtract (onion 0.004 (revolve 0 (trapezoid 0.24 0.08 0.16)))
                (half-space :+y :offset -0.075))))
  (materialize "bulb" (translate [0 -0.04 0] (sphere 0.035))))

(defshape desk-lamp [lower-arm upper-arm head]
  "A desk lamp, about 0.7 m tall at rest, its arms bending at the rig's joints."
  (base)
  (translate [0 0.03 0.13] (rotate :x -60 (switch)))
  (smooth-union 0.015
    (on-bone lower-arm :from [0 0 0] :to [0 0.3 0] :end upper-arm (arm-bar))
    (on-bone upper-arm :from [0 0 0] :to [0 0.3 0] :end head (arm-bar)))
  (on-bone head
    (translate (rest head) (rotate :x 30 (shade)))))
```
