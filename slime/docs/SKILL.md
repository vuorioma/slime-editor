---
name: slime
description: The Slime language reference (shapes, operations and materials in .slime files) and how to build a
  scene live in the Slime editor. Use when writing, editing or debugging a .slime file, or building a scene.
---

# Slime Engine Authoring Language (.slime)

Slime describes 3D objects as signed distance fields: for any point in space, a shape tells how far that point is from its surface. There are no triangles to model. Start from built-in shapes, combine them with operations, and paint them with materials.

Version 12. It goes up by one whenever the language changes.

```
; mushroom.slime
(defn mushroom []
  "A mushroom, 0.3 m tall, standing on the floor."
  (paint @cream
    (cylinder :r 0.03 :height 0.2 :align [0 -1 0]))
  (paint @red
    (subtract (translate :offset [0 0.18 0] (sphere :r 0.12))
              (half-space :normal [0 1 0] :offset 0.18))))
```

# Part 1: The language

Slime is written in S-expressions, like Lisp: a call is a list in parentheses, the function first. `(+ 1 2)` is 3, and `(sphere :r 0.5)` is a ball 0.5 m in radius. There are no commas, and `;` starts a comment.

## Data types

Type | Written | Holds
`int` | `3`, `-1` | a whole number: counts, `for` indices
`float` | `0.5`, `1.`, `1e3` | a number: sizes, positions, angles
`bool` | `true`, `false`, `(> a b)` | a condition, for `if`
`vec2`, `vec3`, `vec4` | `[1 2 3]`, `(vec3 1)` | 2 to 4 floats: points, sizes, directions
`string` | `"../textures/Rock_Albedo.jpg"` | a texture's path, relative to the file
`dictionary` | `{:color [1 0 0] :roughness 0.4}` | keywords and their values: a material, in a material file
`slot` | `@wood`, `@rusty-iron/lid` | the name of a material slot, which `paint` paints with
`function` | `(fn [s] (scale :factor 2 s))` | a helper, or a curve of `t`

Values convert as in GLSL: an int becomes a float where one is needed, and math between a number and a vector applies to each component. `/` on two ints divides as ints, so write `(/ 1.0 3)` for a third. Directions are normalized for you: `[0 1 0]` is up.

## Shapes, profiles and curves

A shape is a solid in 3D. A profile is a flat shape in the XY plane. A curve is a line with no inside, from `t` = 0 to `t` = 1. The built-ins of Parts 2 and 3 make all three, and they are values like any other: name them with `def` and `let`, and pass them to functions.

Kind | What it is | Made by
shape | a solid in 3D | `(sphere :r 0.1)`
profile | a flat shape in the XY plane | `(circle :r 0.1)`
curve | a line from t = 0 to t = 1 | `(arc-curve :r 0.1)`, `(fn [t] [t (* t t) 0])`

Note: Shapes and profiles are always made of built-ins: there are no hand-written distances. Only a curve can be written by hand, as a function of `t` (Part 2).

A built-in curve called at a constant `t` gives its point: `((arc-curve :r 1) 0.5)` is `[0 1 0]`.

## Definitions

```
(def name value)                       ; binds a name, for the whole file, to any value
(fn [params] body+)                    ; a function
(defn name [params] "doc"? body+)      ; a named function, with its doc
(let [a 1.0  b (* a 2)] body)          ; named values for body
```

The main shape is the function named like the file: `desk_lamp.slime` defines `desk-lamp`. Every other function is a helper, called like a built-in.

- Bodies. A body of one form is that form's value. A body of several is their union, all shapes or all profiles.
- One file, one object. There are no imports: copy in the helpers you need.
- No side effects. Using a `def`, a `let` or a call twice is the same as writing it out twice.
- Functions are values. Pass them as arguments: `(defn ring [(part (fn [] (sphere)))] ...)` calls `(part)`. A `fn` sees the names around where it is made. A function never calls itself.
- Main shape parameters each need a default. Objects override them as they run (Part 4).

### Arguments

Optional arguments have a keyword and a default. Required arguments have neither, and go in order. Keywords may go anywhere: `(rotate :axis [0 1 0] :deg 90 s)` is `(rotate s :axis [0 1 0] :deg 90)`. An operation's shapes are required, and so is `paint`'s slot; everything else a built-in takes is optional. Math and the forms `let`, `for`, `if`, `pick`, `get`, `->` and `->>` take their arguments in order.

- Defaults. A left-out argument takes its default: `(sphere)` is a ball of radius 0.5.
- Points. One point, or a list of them: `:normal [1 0 0]` or `:normal [[1 0 0] [0 0 1]]`.
- Parameters. `(radius 0.05)` is optional, with its default; a bare name is required. `(defn rock [shape (wet 0.0)] ...)` is called `(rock s)` or `(rock :wet 0.5 s)`. Types are never declared.

## Repetition and conditions

```
(for [i (range 3)] body)          ; one copy per i = 0, 1, 2: their union
(for [i (range 1 4)] body)        ; i = 1, 2, 3
(for [i (range -1 2 2)] body)     ; i = -1, 1: from, to (not included), step
(for [i [-1 1]] body)             ; each element of a constant vector
(for [p [[0 1 0] [2 1 0]]] body)  ; or of a list of points: p is a vec3
(if condition then else)          ; then or else, two values of one type
(pick i a b c)                    ; the item at a constant index, from 0
```

Inside an operation, a `for`'s copies are separate arguments: `(smooth-union :k 0.01 (for ...))` blends them. An `if` on a parameter keeps both branches and picks one as the object runs. `pick` takes any value, slots too: `(paint (pick i @red @green @blue) ...)`.

## Threading

```
(-> (box :size [1 0.2 1])
    (translate :offset [0 0.1 0])
    (rotate :axis [0 1 0] :deg 30)
    (paint @wood))
; is
(paint (rotate (translate (box :size [1 0.2 1]) :offset [0 0.1 0]) :axis [0 1 0] :deg 30) @wood)

(->> 2 (* size) (- 1))           ; (- 1 (* size 2))
```

`->` writes nesting as steps, top to bottom: each result becomes the next call's first argument. `->>` makes it the last. A bare name is called with the value: `(-> s lift)` is `(lift s)`.

## Dictionaries

```
{:color [0.8 0.2 0.1] :roughness 0.4}  ; keywords and their values, in pairs
(get d :color)                         ; a key's value: an error when d has none
(get d :color [1 1 1])                 ; or the default given
(merge a b)                            ; every key of both, b's value where both have it
```

In a material file, a dictionary is the material: `(merge (oak-planks) {:color [0.3 0.2 0.1]})` is oak, darker (Part 5).

## Math

Math works per component, as in GLSL: `(* 0.5 size)`, `(- radius 0.003)`.

Group | Functions | Notes
Arithmetic | `+` `-` `*` `/` `mod` | `+ - * /` take any number of arguments, left to right; `(- x)` negates
Comparison | `<` `<=` `>` `>=` `=` `!=` | two numbers, to a bool
Logic | `and` `or` `not` | bools
Basic | `abs` `sign` `min` `max` `clamp` `saturate` `floor` `ceil` `fract` | `min` and `max` take two or more
Powers | `sqrt` `pow` `exp` `log` | 
Trigonometry | `sin` `cos` `tan` `asin` `acos` `atan` `atan2` `radians` `degrees` | in radians, except `radians` takes degrees; `pi` is a constant
Interpolation | `lerp` `step` `smoothstep` | 
Vectors | `vec2` `vec3` `vec4` `x` `y` `z` `w` `length` `distance` `dot` `cross` `normalize` | `(vec3 x y z)` from numbers or shorter vectors, `(vec3 a)` fills every component; `(y v)` reads a component

Every error names the file, the line, the function and the form.

# Part 2: Shapes

## Conventions

Every built-in follows these rules.

- Meters, full sizes. `size`, `height`, `width`, `length`, `depth` and `thickness` measure end to end: `(box :size [1 2 3])` is 1 m wide, 2 m tall and 3 m deep. Only `r`, `radius` and `radii` are radii.
- Y is up. Right-handed: +X is the shape's left, +Z its front. A finished shape stands on Y = 0, facing +Z.
- Built-ins are centered on the origin, upright along Y: a cylinder is a post, a torus lies flat. Stand one on the floor with `:align [0 -1 0]`.
- 2D lies in the XY plane. Profiles, 2D curves, and a vec2 where a 3D point goes, which is `[x y 0]`.
- Degrees, by the right-hand rule: `(rotate :axis [0 1 0] :deg 90 ...)` turns +Z to +X. Only the math functions take radians.
- Limits. Sizes are greater than 0 unless a table says otherwise. A constant out of limits is an error; a value from a parameter is not checked.

## Shared arguments

These mean the same on every built-in that takes them. Each entry below lists the ones it takes under also.

Argument | Type | Meaning
`:axis` | vec3 direction, constant; vec2 on a profile | Turns the node's own axis, its default, onto this direction by the shortest turn: `(cylinder :axis [1 0 0])` lies along X, `(lens :axis [1 0])` points along X. An operation works about it instead: `(repeat-polar :axis [0 0 1] ...)` copies about Z. Not with `:from` and `:to`.
`:align` | vec3, -1 to 1 on each axis; vec2 on a profile; default [0 0 0] | Places the node by a point of its box instead of its middle, from the box's low side (-1) to its high side (1): `(box :size [1 2 1] :align [0 -1 0])` stands on the floor, `(rectangle :size [2 1] :align [-1 -1])` has its lower left corner at the origin. The box is the node's exact extent but for `pie`, `star`, `regular-polygon`, `capped-torus`, `bowl` and a `fill` or `stroke` of a curved outline, whose boxes may be larger. Not with `:from` and `:to`.
`:round` | float, >= 0, default 0 | Rounds the edges with that radius, inside the size, at most half the smallest size.
`:chamfer` | float, >= 0, default 0 | Bevels the edges flat at 45 degrees instead, cutting that far into each face, within the same limit: a crate, an armour plate, a pillar's base. An edge takes `:round` or `:chamfer`, not both.
`:from`, `:to` | vec3 | The two ends, in place of the height: `(capsule :r 0.05 :from a :to b)`. Not with `:axis` or `:align`.

`:align` uses the finished node's box: `(revolve :offset 0.3 :align [0 -1 0] (circle :r 0.02))` is a ring lying on the floor.

## Solids

3D shapes, centered on the origin.

Built-ins are listed as `(name :key default ... then)`: each keyword with its default if it has one, then what it takes with no keyword, required. `also` names the shared arguments it takes. Indented lines add what the default does not show: a type other than float, vec2, vec3 or bool; `constant`; a limit other than > 0 (`>= 0`, or `any sign`); and the meaning, told once for an argument many built-ins share.

(sphere :r 0.5) also :align
A ball of radius `r`.

(box :size [1 1 1]) also :round :chamfer :align
A box `size` big.
  :size: width, height and depth

(ellipsoid :radii [0.5 0.5 0.5]) also :align
An ellipsoid with radius `x`, `y`, `z` of `radii` along each axis.
  :radii: the radius along X, Y and Z

(capsule :r 0.25 :height 1) also :axis [0 1 0] :align :from :to
A ball of radius `r` swept up and down, `height` tall caps included. from/to: the caps' centers.
  :height: end to end, caps included: at least 2 * r

(cylinder :r 0.5 :height 1) also :axis [0 1 0] :round :chamfer :align :from :to
Radius `r`, `height` tall; `:round` rounds its rims, `:chamfer` bevels them. from/to.

(cone :bottom 0.5 :top 0 :height 1) also :axis [0 1 0] :align :from :to
Radius `bottom` at the bottom and `top` at the top; one radius may be 0. from/to.
  :bottom >= 0: the radius at the bottom
  :top >= 0: the radius at the top

(round-cone :bottom 0.3 :top 0.1 :height 0.6) also :axis [0 1 0] :align :from :to
A ball of radius `bottom` and one of radius `top`, their centers `height` apart, joined by a cone. from/to: the balls' centers.
  :bottom >= 0: the bottom ball's radius
  :top >= 0: the top ball's radius
  :height >= 0: between the balls' centers

(torus :r 0.5 :thickness 0.1) also :axis [0 1 0] :align
A ring lying flat in XZ.
  :r >= 0: from the center to the middle of the tube

(hex-prism :width 1 :height 0.5) also :axis [0 1 0] :align
A hexagonal prism, corners on ±X.
  :width: across, from side to side

(pyramid :base 1 :height 1) also :axis [0 1 0] :align
A square base `base` wide, the apex `height` above it.
  :base: the square base's width
  :height: from the base to the apex

(octahedron :r 0.5) also :align
Eight triangles, a corner on each axis: a cut gem, two pyramids base to base.
  :r: from the center to each corner

(capped-torus :r 0.5 :thickness 0.1 :aperture 180) also :axis [0 1 0] :align
Part of a ring lying flat in XZ, centered on +Z, its ends round: a handle, a hook, a horseshoe.
  :r: from the center to the middle of the tube
  :aperture: how much of the ring is there, in degrees, at most 360

(tube :r 0.5 :thickness 0.05 :height 1) also :axis [0 1 0] :align
A pipe along Y, open at both ends: a ring, a sleeve, a can without its lids.
  :r: from the axis to the middle of the wall

(bowl :r 0.5 :cut 0 :thickness 0.04) also :axis [0 1 0] :align
A hollow sphere cut level at `cut`, the part below kept: a bowl, a cup, a dome upside down. Its origin is the sphere's center, its bottom at -`r`.
  :r: the sphere's radius, to the middle of the wall
  :cut any sign: the rim's height above the sphere's center, from -r to r

(helix :r 0.3 :pitch 0.1 :height 1 :thickness 0.03) also :axis [0 1 0] :align
A coil spring along Y. Close to exact while `pitch` is small next to `r`.
  :r: from the axis to the middle of the bar
  :pitch: how far it rises per turn
  :height: bottom to top, the ends cut flat
  :thickness: the bar's thickness, less than the pitch

(beam :from [0 0 0] :to [0 1 0] :section [0.1 0.1]) also :round :chamfer
A box from `from` to `to`, `section` its cross section: a leg, a rafter, a brace, a plank at an angle; `:round` rounds its edges, `:chamfer` bevels them. Upright, `section` is along X and Z.
  :from any sign: one end's middle
  :to any sign: the other end's middle
  :section: across, level, and the other way, in the plane of the beam and the vertical

(half-space :normal [0 1 0] :offset 0)
Everything on the side of a plane through the origin that `normal` points away from; `:offset` moves the plane along `normal`. Infinite: use it to cut or paint.
  :normal vec3 direction
  :offset any sign: moves the plane this far along the normal

## Profiles

Flat shapes in the XY plane, centered on the origin; their points and sizes are vec2. `extrude`, `revolve`, `loft` and `sweep` make them 3D.

(circle :r 0.5) also :align
A circle.

(rectangle :size [1 1]) also :round :chamfer :align
A rectangle; `:round` rounds its corners, `:chamfer` bevels them.
  :size: width and height

(triangle :a [-0.5 0] :b [0.5 0] :c [0 1]) also :align
A triangle through three corners.
  :a any sign
  :b any sign
  :c any sign

(polygon :corners [[-0.5 0] [0.5 0] [0 1]]) also :align
A closed polygon through its corners, in order; it may be concave.
  :corners vec2 or a list of them, any sign, constant: the corners, in order

(trapezoid :bottom 1 :top 0.5 :height 1) also :axis [0 1] :align
A trapezoid symmetric about Y.
  :bottom >= 0: the width at the bottom
  :top >= 0: the width at the top

(regular-polygon :r 0.5 :sides 6) also :align
A regular polygon, a corner on +Y: 5 a pentagon, 6 a hexagon, 8 an octagon.
  :sides int, constant: how many sides, at least 3

(ellipse :radii [0.5 0.3]) also :align
An ellipse.
  :radii: the radius along X and along Y

(star :r 0.5 :inner 0.2 :points 5) also :axis [0 1] :align
A star, a tip on +Y.
  :r: from the center to each tip
  :inner: from the center to each corner between two tips
  :points int, constant: how many tips, at least 2

(stairs :step [0.25 0.2] :count 4) also :axis [1 0] :align
A flight of steps rising toward +X from the origin, solid underneath down to y = 0 and back to its top step. Extrude it for a staircase.
  :step: each step's depth along X and height
  :count int: how many steps

(squircle :size [1 1] :n 4) also :align
A rectangle with soft, continuously curving sides: a cushion, a tile, a screen.
  :size: its width and height
  :n: how square: 2 is an ellipse, 4 a squircle, higher squarer

(lens :width 0.4 :height 1) also :axis [0 1] :align
Pointed at both ends, where two circles meet: a leaf, a seed, an eye.
  :width: across, along X
  :height: tip to tip, along Y

(egg :r 0.5 :top 0.25) also :axis [0 1] :align
An egg standing up: a circle of radius `r` at the origin, narrowing to a round top `top` in radius, 1.73 (`r` - `top`) + `top` above the origin. Revolve it for an egg, a pear, a gourd.
  :r: the round bottom's radius
  :top: the top's radius, less than r

(pie :r 0.5 :aperture 90) also :axis [0 1] :align
A slice of a circle, centered on +Y, its point at the origin.
  :aperture: the slice's angle, in degrees, at most 360

## Curves

Lines with no inside, for `wire`, `fill`, `stroke`, `sweep` and the like. Their points are vec2, a 2D curve, or vec3, a 3D curve, never mixed. `:closed true` joins the ends. Every sample visits every segment, so keep a curve to a few dozen.

(polyline :closed false :round 0 :points [[0 0] [1 0]])
Straight segments through the points, in order.
  :closed: whether the last point joins back to the first
  :round float or a list of them, >= 0: rounds every corner: cuts it back this far along both segments and bends round by way of the corner, a quadratic curve tangent to both. A list gives each point's corner its own, one per point, the ends' unused on an open polyline; 0 keeps a corner sharp
  :points vec2 or vec3 or a list of them, any sign: the points it runs through, in order

(spline :closed false :points [[0 0] [0.5 0.5] [1 0]])
A smooth curve guided by its points: a hose, a tail, the outline of a leaf. It runs through the midpoint between each two points, bending toward each point between (a quadratic B-spline), and starts and ends on the first and last points. It passes near the points, not through them; `bezier` gives exact control.
  :points vec2 or vec3 or a list of them, any sign: the points that guide it, in order

(bezier :closed false :points [[0 0] [0.5 0.5] [1 0]])
Quadratic Bezier segments, each from an anchor to the next, bending toward the control point between.
  :points vec2 or vec3 or a list of them, any sign: anchor, control, anchor, control, anchor...: an odd number, or an even one closed

(arc-curve :r 0.5 :from-deg 0 :to-deg 180)
Part of a circle about the origin, in the XY plane: a 2D curve.
  :from-deg any sign: where it starts, in degrees from +X
  :to-deg any sign: where it ends: counterclockwise when greater

## Custom shapes

A shape of your own is a helper: a function that returns built-ins, with parameters to adjust it. Most files are a main shape that calls a few helpers.

```
; lantern.slime
(defn cage [(height 0.2) (r 0.06) (bars 6)]
  "Bars round a circle, r in radius, height tall, standing on the floor."
  (for [i (range bars)]
    (rotate :axis [0 1 0] :deg (* i (/ 360.0 bars))
      (cylinder :r 0.004 :from [r 0 0] :to [r height 0]))))

(defn lantern [(height 0.3)]
  "A brass lantern height tall, a glass pane inside a cage of bars, with a ring on top to hang it by."
  (let [body (- height 0.06)]
    (paint @brass
      (cylinder :r 0.075 :height 0.02 :align [0 -1 0])
      (translate :offset [0 (- body 0.02) 0] (cone :bottom 0.08 :top 0.01 :height 0.05 :align [0 -1 0]))
      (translate :offset [0 0.02 0] (cage :height (- body 0.04) :r 0.065))
      (translate :offset [0 (+ body 0.04) 0]
        (rotate :axis [1 0 0] :deg 90 (torus :r 0.02 :thickness 0.006))))
    (paint @glass
      (translate :offset [0 0.02 0] (cylinder :r 0.055 :height (- body 0.04) :align [0 -1 0])))))
```

Note: Because shapes are only made of built-ins, every shape has an exact distance, a tight box and its parts' texture coordinates. For surface detail, use `displace` (by a volume), `ripple`, `displace-noise`, `twist`, `bend` or `taper`.

### Hand-written curves

Curves are the exception: a function of `t`, from 0 to 1, that gives a point.

```
; coil.slime
(defn coil [(turns 3)]
  "A wire coiled turns times round Y, 0.2 m tall, on a disc."
  (paint @steel
    (wire :r 0.008 :segments 96
      :curve (fn [t] (let [a (* 2 pi turns t)]
                       [(* 0.06 (cos a)) (* 0.2 t) (* 0.06 (sin a))])))
    (cylinder :r 0.075 :height 0.01 :align [0 -1 0])))
```

It is sampled at `:segments` + 1 points, 64 by default, joined by straight lines. With every z at 0 it is a 2D curve; ending where it starts, it is closed.

# Part 3: Operations

Operations make one shape from others. Each combines shapes, moves space (moves, turns, copies or bends, about the origin), changes the surface, or paints (Part 5). Given several shapes where it takes one, an operation takes their union: `(translate :offset v a b)` moves both.

## General

For shapes, profiles and curves alike; a profile or 2D curve moves in its plane.

(translate :offset [0 0 0] shapes...)
(translate :offset [0 0] profile...)
Moves space. Moved by `offset`. On a profile: a profile moved by `offset`.
  :offset any sign

(rotate :axis [0 1 0] :deg 0 shapes...)
(rotate :deg 0 profile...)
Moves space. Turned by `deg` degrees about `axis`. Nested ones apply innermost first. On a profile: a profile turned in the XY plane.
  :axis vec3 direction: the direction to turn about
  :deg any sign: the angle, by the right-hand rule
  on a profile, :deg any sign

(scale :factor 1 shapes...)
(scale :factor 1 profile...)
Moves space. Scaled by `factor`, a float, or a vec3 to scale each axis on its own. An uneven scale makes the march slower, the more the farther apart its factors. On a profile: a profile scaled.
  :factor float or vec3: the factor, or one per axis
  on a profile, :factor float or vec2: the factor, or one per axis

## Profiles and shapes

Shapes or profiles, not mixed. The smooth ones take `:k`, the size of the blend.

(union a b ...)
Combines. Inside any. A plain list of shapes is a union too.

(smooth-union :k 0.05 :paint 1 a b ...)
Combines. A union, the joints blended, and their materials with them; `:paint` narrows where the materials blend, so a smooth joint can keep a sharp line between two paints.
  :k: the size of the blend, in meters
  :paint >= 0: how much of the blend the materials blend over, 0 to 1: 0 a sharp seam in its middle

(intersect a b ...)
Combines. Inside all.

(smooth-intersect :k 0.05 :paint 1 a b ...)
Combines. Inside all, the edges blended, and their materials with them; `:paint` narrows where the materials blend.
  :paint >= 0

(subtract a b ...)
Combines. `a` without the rest; the cut keeps `a`'s material.

(smooth-subtract :k 0.05 a b ...)
Combines. A subtract, the cut's edges blended.

(chamfer-union :size 0.05 a b ...)
Combines. A union, its joints filled with a flat at 45 degrees: a weld, a fillet in wood.
  :size: how wide the flat is, in meters

(chamfer-intersect :size 0.05 a b ...)
Combines. Inside all, the edges cut flat at 45 degrees: a bevelled block.

(chamfer-subtract :size 0.05 a b ...)
Combines. A subtract, the cut's edges bevelled flat at 45 degrees: a countersunk hole.

(xor a b ...)
Combines. Inside one but not both: where two overlap is empty.

(morph :t 0.5 a b)
Combines. Partway from one shape to another, painted as `a` until halfway and as `b` after.
  :t any sign: how far from a to b, 0 to 1

(mirror :normal [1 0 0] shapes...)
(mirror :normal [1 0] profile...)
Moves space. The shapes and their mirror image across the plane through the origin facing each normal. Model them on the side the normals point to. On a profile: a profile and its mirror images.
  :normal vec3 direction or a list of them: a mirror plane's normal
  on a profile, :normal vec2 direction or a list of them: a mirror line's normal

(inflate :d 0 ...)
Changes surface. Grown by `d` all round, its outside edges and corners rounded with that radius: a box 1 m across becomes 1 + 2 `d` across, its edges round.
  :d >= 0: how far

(shrink :d 0 ...)
Changes surface. Made smaller by `d` all round, its inside corners rounded with that radius; parts thinner than 2 `d` vanish: an inset, a lip within a plate. Exact where the distance is: primitives, `fill`, `extrude`.
  :d >= 0

(skin :thickness 0.05 :side -1 ...)
Changes surface. Hollowed into a shell `thickness` thick: inside the surface, so the size stays, unless `:side` says otherwise. A solid's shell is closed: cut it open to see in. A profile's is its outline, a frame.
  :side int, any sign, constant: -1 inside the surface, 0 centered on it, 1 outside it

## Shapes only

(repeat :spacing [1 1 1] :counts [1 1 1] shapes...)
Moves space. Copies on a grid, centered on the origin. A count of 1 is not repeated. Each copy must stay inside its own cell.
  :spacing >= 0: the distance between copies along each axis
  :counts vec3 of whole numbers, constant: how many copies along each axis

(scatter :spacing [1 1 1] :counts [1 1 1] :jitter [0 0 0] :turn 0 :seed 0 shapes...)
Moves space. Copies on a grid like `repeat`'s, each moved and turned a little, differently, by a hash of its place: a field of cabbages, cobblestones, a shelf of uneven books. Each copy, moved and turned, must stay inside its own cell; `:seed` picks another arrangement.
  :spacing >= 0: the distance between cells along each axis
  :counts vec3 of whole numbers, constant
  :jitter >= 0: how far each copy may move along each axis
  :turn >= 0: how far each copy may turn about Y, in degrees
  :seed int, >= 0: another seed, another arrangement

(repeat-polar :count 6 :mirror false shapes...) also :axis [0 1 0]
Moves space. Copies turned evenly about Y. Model the first copy on +X. With `:mirror true` each copy is the mirror image of itself across its middle: model the half toward +Z, within half a copy's turn of +X: a rosette, a wheel's spokes, a turret's crenellations.
  :count int, constant: how many copies
  :mirror constant: whether each copy is mirrored across its middle

(repeat-along :curve (polyline :points [[0 0 -0.5] [0 0 0.5]]) :count 8 :up [0 1 0] :segments 64 shapes...)
Moves space. Copies spaced evenly along a curve by its length, each turned to it, from end to end of an open curve and all round a closed one: fence posts, rivets, teeth, balusters, beads on a string. Model one copy at the origin, facing +Z, its Y up. Costs one copy, like `repeat`, so each copy must stay within its own stretch of curve. Along a quadratic segment, the copies are spaced by its own parameter, close to evenly while its control point sits near the middle.
  :curve curve: the curve the copies are spaced along; a 2D one lies in the XY plane
  :count int, constant
  :up vec3 direction, constant: the direction each copy's Y keeps as near as it can
  :segments int, constant: how many straight segments a curve that is a function is made of, sampled evenly in t

(elongate :length [0 0 0] shapes...)
Moves space. Pulled apart along each axis, the cross section at the origin filling the gap.
  :length >= 0: how far along each axis

(taper :bottom 1 :top 1 :height 1 shapes...) also :axis [0 1 0]
Moves space. Scaled across X and Z by `bottom` at the bottom and `top` at the top, linearly in between, and beyond each end as at that end: a box tapers to a plinth, a cylinder to a cone, a vase narrows to its neck.
  :bottom: the scale across X and Z at the bottom
  :top: the scale across at the top
  :height: from the bottom, y = -height / 2, to the top, +height / 2

(shear :slope [0 0] shapes...)
Moves space. Slanted: each point moved along X and Z by `slope` times its height, the bottom staying put at y = 0: a leaning tower, a parallelogram, italic letters.
  :slope any sign: how far it slants along X and along Z per meter up

(twist :deg-per-meter 0 shapes...) also :axis [0 1 0]
Moves space. Twisted about Y.
  :deg-per-meter any sign: the turn per meter along Y

(bend :deg-per-meter 0 :up [0 1 0] shapes...) also :axis [1 0 0]
Moves space. Bent along its axis, X unless given, curling toward `:up`, Y unless given: an arch, a horn, a cape. Turn per meter `deg-per-meter`, about the origin.
  :deg-per-meter any sign: the turn per meter along its axis
  :up vec3 direction, constant: the direction it curls toward, Y unless given: across the axis

(displace :volume "" :amplitude 0.001 :coverage 0.5 :softness 0.1 :scale 0.25 :seed 0 shapes...)
Changes surface. The surface moved along its normal by a volume, a tileable 3D field: by `amplitude` where the mask is whole, the mask the field thresholded so that `coverage` of the surface is in it. Rust eating into metal, dents, pits, worn stone. The material at a hit reads how much it moved there, `(displacement)`, so the paint follows the relief. It reads the point as it stands: put it inside what moves, a `rotate`, `bend` or `twist`, and the relief sticks to the part. Nested ones add.
  :volume string, constant: the volume's name: a file in a volumes/ folder
  :amplitude any sign: how far, in meters, where the mask is whole: out above 0, carved in below
  :coverage any sign: how much of the surface the mask covers, 0 to 1
  :softness: how gradually the mask rises at its edges, as a share of the field's values: 0.02 sharp, 0.3 soft
  :scale: meters per repeat of the volume
  :seed any sign: another seed turns and moves the pattern

(ripple :amplitude 0.01 :frequency 10 shapes...)
Changes surface. Sine waves on the surface.
  :amplitude any sign: how far in and out
  :frequency: waves per meter

(displace-noise :amplitude 0.01 :frequency 10 :octaves 2 shapes...)
Changes surface. Fractal noise on the surface.
  :amplitude any sign
  :frequency: noise cells per meter
  :octaves int, constant: how many layers, each twice as fine

## Curves only

(join :segments 64 a b ...)
Combines. The curves one after another. A gap between one's end and the next's start is bridged by a straight segment.
  :segments int, constant

(reverse :segments 64 curve)
The same curve, run from its end to its start.
  :segments int, constant

`join` chains lines and arcs into one outline: an arch, a bracket, a slot. A gap between pieces is bridged by a straight segment.

```
; arch.slime
(defn arch []
  "An arch 0.6 m wide and 0.7 m tall, 0.2 m deep: two sides and a round top."
  (extrude :depth 0.2
    (fill (join (polyline :points [[0.3 0] [0.3 0.4]])
                (translate :offset [0 0.4] (arc-curve :r 0.3 :from-deg 0 :to-deg 180))
                (polyline :points [[-0.3 0.4] [-0.3 0]])))))
```

## Conversions

Curves into profiles, and profiles into shapes.

(fill :segments 64 curves...)
The inside of one or more 2D curves. An open curve is closed by a straight line from its end back to its start, so a lathe outline can be drawn from the axis, around, and back to it. With several, a point is inside when an odd number of them surround it: a curve inside another cuts a hole, as in the letter O. Exact.
  :segments int, constant

(stroke :thickness 0.02 :taper 1 :segments 64 curve)
A band along a 2D curve, its ends round: a line drawn with a pen, open or closed. Exact for an even thickness, close while it tapers gently.
  :thickness: the band's thickness at the curve's start
  :taper >= 0: its thickness at the end, as a fraction of the start's, changing evenly along it
  :segments int, constant

(wire :r 0.02 :taper 1 :curve (polyline :points [[0 -0.5 0] [0 0.5 0]]) :segments 64)
A round tube along a curve, its ends round: a cable, a hose, a bent pipe, a handle, a stem, a tail. Its joints are round where a polyline bends. Exact for an even radius, close while it tapers gently.
  :r >= 0: the radius at the curve's start
  :taper >= 0: the radius at the end, as a fraction of the start's, changing evenly along it
  :curve curve: the curve it runs along; a 2D one lies in the XY plane
  :segments int, constant

(extrude :depth 1 profile) also :axis [0 0 1] :round :chamfer :align
A profile pushed along Z, `depth` thick, centered on Z = 0; `:round` rounds the edges where its sides meet its faces, `:chamfer` bevels them.
  :depth: the thickness along Z

(revolve :offset 0 profile) also :axis [0 1 0] :align
A profile spun about Y: a point `d` from the axis at height `y` reads the profile at `(d - offset, y)`.
  :offset any sign: subtracted from the distance to the axis

(loft :length 1 :at [] profiles...) also :axis [0 0 1] :align
Profiles placed along Z and blended from one to the next, its ends flat: a bottle's neck from square to round, a blade from its tang to its point, a column's swelling shaft. Close while neighbouring profiles differ gently over their distance apart; every sample evaluates every profile.
  :length: along Z, centered on Z = 0, like extrude's depth
  :at float or a list of them, >= 0: where each profile sits, as a fraction of the length from its start, 0 to 1 and rising; left out, evenly spaced from end to end

(sweep :curve (polyline :points [[0 0 -0.5] [0 0 0.5]]) :up [0 1 0] :twist 0 :scale [1 1] :at [] :segments 64 profiles...)
A profile moved along a curve: a moulding, a handrail, a gutter, a blade's edge, a tendril. The profile's X runs to the curve's side and its Y as near `:up` as the curve allows; an open curve's ends are flat. Several profiles blend from one to the next, as in `loft`. Exact for one profile while the curve bends more gently than the profile is wide; keep the curve from running along `:up`.
  :curve curve
  :up vec3 direction, constant: the direction the profile's Y keeps as near as it can
  :twist any sign: how far the profile turns about the curve from its start to its end, in degrees
  :scale: the profile's scale at the curve's start and at its end
  :at float or a list of them, >= 0: with several profiles, where each sits along the curve, as a fraction of its length, 0 to 1 and rising; left out, evenly spaced from end to end
  :segments int, constant

`revolve` spins a profile round Y. For a solid, such as a column or a vase, draw the profile on +X. For a ring, center it on X = 0 and set `:offset` to the ring's radius.

```
(revolve (trapezoid :bottom 0.14 :top 0.08 :height 0.34))  ; a solid column, 0.14 wide at the foot, 0.08 at the top
(revolve :offset 0.3 (circle :r 0.02))                     ; a ring of radius 0.3, 0.04 thick
```

## Folded copies

`mirror`, `repeat`, `repeat-polar` and `repeat-along` cost one copy however many they make: they fold space, so every point is evaluated in a single cell, wedge or side.

Note: Each copy must stay inside its cell. What reaches past it is cut off. For copies that overlap, differ or blend, use `for`. A warning is given when a constant copy reaches out.

## Example: a crate

```
; crate.slime
(defn crate [(size [1 1 1])]
  "A wooden crate standing on the floor, with dark bands across its planks and iron at its edges."
  (let [lift (* size [0 0.5 0])                    ; from the crate's middle up onto the floor
        band (+ (* size [1 0 1]) [0.1 0.006 0.1])  ; a dark band 6 mm thick, 5 cm proud of each side
        rim (+ size 0.01)                          ; the iron edges sit just outside the wood
        gap (- rim 0.08)]                          ; and are 4 cm wide
    (translate :offset lift
      (paint @oak
        (paint :region (for [i (range -2 3)] (translate :offset (* size [0 0.2 0] i) (box :size band)))
          @dark-wood
          (box :size size)))
      (paint @iron
        (subtract (box :size rim)
                  (box :size (+ (* gap [1 1 0]) (* rim [0 0 2])))
                  (box :size (+ (* gap [1 0 1]) (* rim [0 2 0])))
                  (box :size (+ (* gap [0 1 1]) (* rim [2 0 0]))))))))
```

## Custom operations

An operation of your own is a helper that takes a shape, as a required parameter, and puts it through built-in operations.

```
(defn around [part (count 3) (radius 0.15)]
  "count copies of part, each moved radius out along X, turned evenly round Y."
  (for [i (range count)]
    (rotate :axis [0 1 0] :deg (* i (/ 360.0 count))
      (translate :offset [radius 0 0] part))))
```

`(around :count 4 leg)` is four legs, and it threads like a built-in: `(-> leg (around :count 4) (translate :offset [0 0.1 0]))`. To make each copy differently, take a function and call it:

```
(defn six-faces [part]
  "part, made on the +X face, on all six faces of a cube centered on the origin."
  (mirror :normal [[1 0 0] [0 1 0] [0 0 1]]
    (part)
    (rotate :axis [0 0 1] :deg 90 (part))
    (rotate :axis [0 1 0] :deg -90 (part))))
```

### Example: a stool

```
; stool.slime
(defn around [part (count 3) (radius 0.15)]
  "count copies of part, each moved radius out along X, turned evenly round Y."
  (for [i (range count)]
    (rotate :axis [0 1 0] :deg (* i (/ 360.0 count))
      (translate :offset [radius 0 0] part))))

(defn stool [(height 0.45)]
  "A three-legged oak stool height tall, standing on the floor, its legs turned in waves."
  (paint @oak
    (translate :offset [0 (- height 0.02) 0] (cylinder :r 0.17 :height 0.04 :round 0.01))
    (around :count 3 :radius 0.12
      (ripple :amplitude 0.003 :frequency 25
        (cylinder :r 0.018 :height (- height 0.04) :align [0 -1 0])))))
```

# Part 4: Parameters and animation

The main shape's parameters are what changes per object and over time: a crate's size, an optional arch, a fan's spinning blades.

## Parameters

Each parameter has a default, `(defn crate [(size [1 1 1])] ...)`, which is what the shape shows on its own. Objects give their own values, and may change them as they run. The type comes from the default: a float, an int, a vec2 to vec4, or a bool.

- Parameters spread. Anything computed from one changes with it: `(* 0.5 size)`. It goes anywhere a number goes; and a material's Param of the same name takes its value (Part 5), so `wear` wears the shape's materials too.
- Counts stay constant. `for` ranges, `polygon` corners, `repeat` and `repeat-polar` counts, `displace-noise` octaves and a curve's `:segments` cannot come from a parameter.
- Choices can. `(if arched (arch) (square))` on a bool parameter keeps both, and picks one as it runs.

## Animation

Slime has no clock of its own. By convention a `time` parameter, in seconds, drives the motion, and the rest is math on it. The editor runs a float `time` from its clock, which plays, pauses and scrubs in place of the parameter's control; every object follows the same clock. A fan whose blades spin while its head swings:

```
; fan.slime
(defn fan [(time 0.0) (speed 2.0) (swing 30.0)]
  "A desk fan 0.35 m tall on a round foot, its blades turning speed times a second, its head swinging swing degrees
   each way every 8 seconds."
  (paint @steel
    (cylinder :r 0.08 :height 0.02 :align [0 -1 0])
    (cylinder :r 0.012 :height 0.27 :align [0 -1 0]))
  (translate :offset [0 0.3 0]
    (rotate :axis [0 1 0] :deg (* swing (sin (* 2 pi (/ time 8))))
      (paint @steel
        (rotate :axis [1 0 0] :deg 90 (cylinder :r 0.03 :height 0.08 :round 0.01)))
      (paint @blue-plastic
        (translate :offset [0 0 0.05]
          (rotate :axis [0 0 1] :deg (* 360 speed time)
            (for [i (range 3)]
              (rotate :axis [0 0 1] :deg (* 120 i)
                (translate :offset [0.06 0 0] (ellipsoid :radii [0.05 0.02 0.004]))))))))))
```

### Patterns of motion

Motion | Written, with t for time | For
Turning | `(* 360 speed t)`, as `:deg` | wheels, fans, clock hands
Swinging | `(* amount (sin (* 2 pi (/ t period))))` | pendulums, a head looking about, a bobbing float
A loop from 0 to 1 | `(fract (/ t period))` | anything that repeats: a piston's stroke, a drip falling
Back and forth, 0 to 1 | `(abs (- (* 2 (fract (/ t period))) 1))` | a door opening and closing again
Eased | `(smoothstep 0 1 x)`, on a 0 to 1 `x` | starting and stopping gently instead of at full speed
Out of step | `(sin (+ (* 2 pi t) i))`, in a `for` over `i` | copies that move one after another: waves, legs

For motion decided from outside, such as a door or a lid, use a 0 to 1 parameter instead: `(rotate :axis [0 1 0] :deg (* -90 open) door)`.

### Rules for moving shapes

- Move, don't create. Counts are fixed: reveal a part by moving it out, growing it, or switching it with `if`.
- Materials follow the parameters. A material's color, roughness, metal and emission may be math on its Params, `{:emission (* glow [1 0.8 0.5])}`, and a shape's parameter of the same name sets a Param.
- Keep sizes valid. Values from parameters are not checked: keep a size above 0 with `max`.

# Part 5: Materials

A shape says where its surface is painted; a material says what it is. A shape paints named slots, `(paint @wood ...)`; a material is a file of its own, in a `materials/` folder; and the scene binds each slot to a material, by default the one named like the slot. So a shape previews in color with no setup, any shape can be placed with any materials, and a material is written once for every shape that uses it.

## Slots

(paint :region slot @slot ...)
Paints. The shapes, painted with the material slot `@slot`, which the scene binds to a material: by default the material file named like the slot, without its variant. Without `:region`, all of them, but what a paint inside paints already: the innermost wins. With it, their surface inside the region, over whatever paints it there already.
  slot: the material slot: @wood, @iron/hoops
  :region shape: where it paints; it adds nothing to the shape

- A slot is `@` and its name: `@wood`, `@dark-green`. It is a value like any other: a helper may take one, `(defn leg [m] (paint m ...))`, and `(pick i @red @green @blue)` picks one.
- Variants: `@rusty-iron/hoops` and `@rusty-iron/lid` both find `rusty_iron.slime`, but the scene can bind each to its own material, or give each its own values. The part after the slash only tells them apart.
- The fallback: what is inside no `paint` is painted with the slot `default`, which finds `default.slime`, a neutral grey, unless its object binds it. A shape that can be any material, a shader ball or a plinth, paints nothing, and each object binds `default`: `"materials": {"default": {"material": "rusty-metal"}}`.
- A shape holds no material. A dictionary in `paint` is an error that says to put it in a material file.

## Material files

A material file is one material, a `.slime` file in a `materials/` folder: its main function, named like the file (`rusty_iron.slime` defines `rusty-iron`), gives a dictionary, and its parameters are the material's Params, each with a default. Other `def`s and `defn`s in it are helpers. Textures are relative to the file. A material whose values are all constant is data; one whose values change over the surface or with a Param is code of its own, which compiles once however many shapes use it, and apart from them: a shape's edit never compiles a material, nor a material's a shape.

```
; materials/rusty_iron.slime
(def iron {:color [0.25 0.24 0.23] :roughness 0.5 :metallic 1})
(def rust {:color [0.35 0.15 0.06] :roughness 0.9})

(defn rusty-iron [(rust-amount 0.2) (seed 0)]
  "Iron with rust in its crevices and in patches, more of it as rust-amount grows."
  (mix :factor (* rust-amount (max (cavity :radius 0.02) (remap (noise :scale 0.1 :seed seed) 0.6 0.8))) iron rust))
```

`slime.exe materials/rusty_iron.slime --slang` checks a material file without the GPU, as it does a shape's.

## Finding a material by name

A slot finds the material file named like it, without its variant (`-` and `_` alike), looking in order in:

- the shape's folder's `materials/`: its own materials,
- the scene's folder's `materials/`: the scene's,
- the library, `content/materials/`, and the folders in it.

A slot whose name finds no file gets a constant color guessed from its name: a color word in it (`@red-paint`, `@dark-green`, `@pale-blue`) gives that color, a metal's word (`@gold`, `@brass`) that metal, and any other name a muted color of its own. The editor's Object window, `--info` and `--preview` say which slots are guessed: write their material files, or bind them to others. The library's materials:

Slot | Material
`@brass` | Polished yellow brass: handles, trims, instruments.
`@brick` | Red brick laid in mortar, 1.4 m a repeat: walls.
`@bulb` | A glowing bulb: black, giving off glow, a warm white unless a slot sets it. A light Object lights the scene.
`@clay` | Unglazed terracotta, a warm orange brown.
`@concrete` | Cast concrete, grey and rough: columns, walls, floors.
`@dark-metal` | Black, lightly glossy metal: lamp posts, lamp fittings, railings.
`@dark-wood` | Dark varnished hardwood: furniture, shelves, chairs.
`@default` | A neutral mid-grey, lightly rough: what a shape's unpainted parts are, unless its object binds the slot default.
`@fabric` | Woven cloth of color, dark red unless a slot sets it: upholstery, curtains, bags.
`@glass` | Clear glass, faintly green: windows, bottles. Seen through one layer deep.
`@iron` | Bare dark iron: hoops, bands, hinges, tools.
`@oak` | Oak planks, mid brown, a plank every 0.2 m or so: crates, barrels, floors.
`@pine` | Coated pine, pale and smooth: tabletops, shelves.
`@plastic` | Glossy plastic of color, red unless a slot sets it: toys, crates, handles.
`@rubber` | Black matte rubber: cords, tyres, seals.
`@rusty-metal` | Steel rusting: rust, orange-brown and granular, where the shape's displace raises a crust (the shader ball's rust), in creases and in specks; pale steel tarnished bluish-dark between.
`@steel` | Bright, lightly brushed steel: fittings, cutlery, machines.

## Values per slot

A material's Params take their values, for each slot of each object, from the first that has one: the slot's own value in the scene file; the object's value of the shape's parameter of the same name; the material file's default. So a crate whose shape has a `wear` parameter wears its wood and its paint alike, its materials each reading `wear`. In the scene file, an object's `materials` binds a slot to another material and gives it values:

```
{"name": "barrel", "file": "shapes/barrel.slime", "params": {"rust-amount": 0.4},
 "materials": {"rusty-iron/hoops": {"params": {"rust-amount": 0.8}},
               "rusty-iron/lid": {"material": "brass"}}}
```

## The dictionary

Key | Type | Default | Meaning
`:color` | vec3, or a texture | `[1 1 1]` | the base color, linear RGB
`:roughness` | float, 0 to 1 | `0.6` | 0 a mirror, 1 fully rough
`:metallic` | float, 0 to 1 | `0` | 0 a dielectric, 1 a metal
`:height` | float, meters | none | how far the surface stands out, in meters, as the light sees it: it bends the shading normal (bump mapping), and moves nothing; none: flat
`:emission` | vec3, or a texture | `[0 0 0]` | light it gives off, linear RGB
`:alpha` | float, 0 to 1 | `1` | how opaque: 1 opaque, 0 clear, the light it lets through tinted by its color
`:scale` | float, > 0 | `1` | the meters one repeat of its textures given by path covers

Every key is optional: `{}` is plain white. Colors are linear RGB from 0 to 1. The surface's normal and its occlusion are the shape's own, not the material's. `:color` and `:emission` also take a texture, the image's path relative to the file, in a `textures/` folder. A texture repeats every `:scale` meters. It follows a built-in's own texture coordinates where it has them, and elsewhere is projected along each axis, with no seams. A number can come from a texture's channel: `:roughness (y (texture "../textures/Rock_ORM.png"))`; name such data textures `..._ORM`, which keeps them linear. `:alpha` below 1 lets light through, tinted by the color, and exports as the base color's alpha. `:alpha` and `:scale` are constant; every other value may change over the surface (below) or with a Param.

## Values that change over the surface

A material's value may be a function of the point being painted, not only a constant: grime in the corners, paint worn off the edges, moss on the top, rust in patches. These built-ins give such values, numbers from 0 to 1 or colors, and math, `mix` and `remap` combine them like any number. They go only into a material: a shape's size cannot depend on the surface.

Built-in | Gives
`(texture path :scale 1 :at (position))` | A color from an image, its path relative to the file, repeating every `scale` meters: on a built-in's own texture coordinates where it has them, elsewhere projected along each axis of the shape's space. `:at` reads it at another point, always projected: `(warp :amount 0.003 (position))` distorts it.
`(noise :scale 1 :octaves 3 :gain 0.5 :seed 0 :at (position))` | Fractal gradient noise from 0 to 1, its blobs about `scale` meters across, in the shape's space. `:octaves`, a constant int from 1 to 8, adds finer layers, each twice as fine and `gain` times as strong as the one before: 0.5 soft clouds, 0.7 to 0.9 grainy breakup whose fine layers stay strong: rust, grime, stone. `:seed`, which may be a parameter, another pattern. `:at` is the point it is read at: `(* (position) [1 0.1 1])` stretches it into vertical streaks, a `(warp)` tears it.
`(ridges :scale 1 :octaves 3 :seed 0 :at (position))` | Ridged noise from 0 to 1: 1 along thin, branching lines about `scale` meters apart, falling away between them: cracks, veins, scratches. Its arguments are noise's, but for `:gain`.
`(cells :scale 1 :jitter 1 :seed 0 :at (position))` | Cellular noise: a random point in each cell of a grid `scale` meters across, moved from the cell's middle by up to `jitter` of a cell (0 a regular grid). A vec3: x the distance to the nearest point and y to the second nearest, in cells, and z the nearest point's cell's own value from 0 to 1. `(- (y c) (x c))` is 0 on the border between two cells: flakes, cracks, cobbles; z colors each cell its own.
`(warp :amount 0.01 :scale 0.1 :octaves 3 :seed 0 point)` | `point`, a vec3, moved by up to `amount` meters along each axis by smooth noise `scale` meters across: points near each other move alike. Give it to a pattern's `:at` to tear its shapes: `(noise :at (warp :amount 0.004 (position)))`. Warps nest.
`(blur :radius 0.002 :samples 12 value)` | `value`, any number or color of the surface, averaged over a disc `radius` meters across around the point, on the surface: a mask's edges softened, a halo round it. It reads `value` again at `samples` points (a constant, 1 to 64), turned differently each pixel and frame, which the view settles; each costs as much as `value` itself. The `(cavity)` and `(edge)` in it stay the point's own.
`(grow :radius 0.002 :samples 12 value)` | `value` at its greatest over the same disc: a mask grown by `radius` all round. `(- (grow m) m)` is a band `radius` wide just outside `m`: rust round a chip, a paint edge's lip. Read as blur reads it.
`(volume name :coverage 0.5 :softness 0.1 :scale 0.25 :seed 0 :at (position))` | A volume, a tileable 3D field named `name` (a file in a volumes/ folder), as a mask from 0 to 1: the field thresholded so that `coverage` of the surface is in it, rising over `softness` at its edges, repeating every `scale` meters; `:seed` turns and moves it. `coverage` and `softness` may depend on the surface: `:coverage (* 0.8 (cavity))` gathers it in corners. The volumes `displace` reads, read where nothing is displaced. It reads at `(position)`, so on a moving part it swims, as `noise` does.
`(displacement)` | How much of its amplitude the shape's `displace` moved the surface at this point, 0 to 1: 0 where nothing is displaced. The paint follows the relief, on moving parts too: `(mix :factor (displacement) steel rust)`. With nested displaces, the innermost one's.
`(random :seed 0 point)` | A value from 0 to 1 for the unit cell `point` is in, the same all over it and unrelated to its neighbours': `(random (floor (/ (position) 0.2)))` is one value per 20 cm block.
`(cavity :radius 0.1)` | 0 on open faces, toward 1 in corners, crevices and under overhangs, within `radius` meters: where dirt collects. Read from every object near, so a wall's foot is a cavity where it meets the floor.
`(edge :radius 0.02)` | 0 on flat faces, toward 1 on convex edges, within `radius` meters: where paint wears.
`(height)` | The point's height above the floor, Y = 0 of the world, in meters.
`(position)` | The point, a vec3 in the shape's space: for masks of your own.
`(normal)` | The surface's normal, a vec3 in the shape's space, before any `:height` bends it.
`(mix :factor 0.5 a b)` | `a` at 0, `b` at 1, `factor` clamped to 0 to 1 and blending in between: numbers, colors, or whole materials, key by key, a key one leaves out at its default.
`(remap x lo hi)` | 0 where `x` is below `lo`, 1 above `hi`, smooth between: noise into patches with edges you choose.

`:height` gives a surface relief the light sees without moving it: paint 0.4 mm proud of the metal under it, `{:height 0.0004}`, mixed with bare metal by a chip mask, catches the light along every chip's edge; `(* 0.0002 (noise :scale 0.01))` roughens. It is read across a pixel, so relief finer than a pixel fades out. The `(cavity)` and `(edge)` in a height stay the point's own, so their slopes do not show.

`mix` blends whole materials key by key, so one mask can lay a whole second material over the first. Textures and `noise` are in the shape's own space, so a pattern moves with its object. An old crate's planks, dirt in their corners:

```
; materials/grimy_planks.slime
(def planks {:color "../textures/CrateWood_Albedo.jpg" :roughness 0.7 :scale 0.5})
(def dirt {:color [0.1 0.08 0.06] :roughness 0.95})

(defn grimy-planks [(seed 0)]
  "Wooden planks, dirt gathered in their corners and at their foot, in patches."
  (let [grime (* (cavity :radius 0.15) (remap (noise :scale 0.1 :seed seed) 0.3 0.7))]
    (mix :factor grime planks dirt)))
```

```
; crate_old.slime
(defn crate-old [(size 0.8) (seed 0)]
  "An old crate standing on the floor, its planks dirty, bound by two steel bands."
  (translate :offset [0 (* 0.5 size) 0]
    (paint @grimy-planks
      (box :size (vec3 size) :round 0.01))
    (paint @steel
      (for [y [-0.3 0.3]]
        (translate :offset [0 (* y size) 0] (box :size (* size [1.02 0.08 1.02]) :round 0.004))))))
```

The crate's `seed` reaches its planks by name. `@steel` finds the library's.

Note: `(cavity)` reads every object near the point, a few distances each, and `(edge)` the object's own: a material that reads neither costs no more than a constant one.

## Volumes: relief the paint follows

A volume is a tileable 3D field from 0 to 1, a file in a `volumes/` folder. A shape moves its surface by one with `displace`, and the material at a hit reads how much it moved there with `(displacement)`: rust eats into the metal exactly where it is colored, with no texture coordinates and no seams. The mask is the field thresholded so that `:coverage` of the surface is in it, rising over `:softness` at its edges; `:amplitude` is how far it moves the surface where the mask is whole, out above 0 and carved in below; `:scale` is meters per repeat; `:seed` turns and moves the pattern, so objects of one shape differ. All but the name may be parameters.

```
; shapes/rusted_ball.slime
(defn rusted-ball [(rust 0.4) (seed 0)]
  "A ball 0.6 m across on the floor, eaten 0.8 mm deep where the rust is, rust of it as rust says."
  (paint @rusty-steel
    (translate :offset [0 0.3 0]
      (displace :volume "rust_spread" :amplitude -0.0008 :coverage rust :scale 0.2 :seed seed
        (sphere :r 0.3)))))
```

```
; materials/rusty_steel.slime
(defn rusty-steel []
  "Steel, rust where the shape is eaten."
  (mix :factor (displacement) {:color [0.6 0.6 0.58] :metallic 1 :roughness 0.4}
                              {:color [0.3 0.1 0.035] :roughness 0.9}))
```

- Put `displace` inside what moves. It reads the point as it stands: inside a `rotate`, `bend`, `twist` or `translate` the relief sticks to the part as the part moves; outside them, the part moves through a still pattern.
- `(displacement)` is the shape's own: how much of its amplitude the shape's `displace` moved the surface at this point, 0 to 1, whatever its Params are called; 0 where nothing is displaced. With nested displaces, whose reliefs add, it is the innermost one's.
- `(volume name ...)` paints by a volume in a material, where nothing is displaced. It reads at `(position)`, so on a moving part it swims, as `noise` does.
- Keep it small. A volume's relief is for millimeters: pits, rust, dents. The steeper the relief (a large amplitude, a small scale or softness), the more slowly the shape draws.
- Finding a volume: the shape's folder's `volumes/`, the scene's, then the library's, `content/volumes/`; a material's beside its `materials/` folder, then the library's. A `.dds` file of one 16-bit channel, 256 or 128 texels a side, tiling on every side: what `grunge ... --3d --tileable` writes.

Volume | What it is
`rust_spread` | domain-warped fractal noise: rust's spreading, ragged patches; also wear and stains
`dents` | soft fractal clouds: dents, hammered metal, uneven plaster

## Example: a boulder

```
; boulder.slime
(defn boulder [(size 1.0)]
  "A granite boulder standing on the floor, moss on its top."
  (paint :region (translate :offset (* size [0 0.95 0]) (box :size [2 0.4 2])) @moss
    (paint @granite
      (translate :offset (* size [0 0.5 0]) (displace-noise :amplitude 0.02 (sphere :r (* size 0.5)))))))
```

Until `materials/granite.slime` and `materials/moss.slime` exist, both are guessed, each a muted color of its own. Write them, `(defn moss [] {:color [0.2 0.45 0.15] :roughness 0.9})`, and the boulder takes them.

# Part 6: Building a scene

The user keeps the Slime editor open on a scene and watches it as you build it. You build by writing files: the editor reads the scene file, or any `.slime` file in it, again within a quarter of a second of it changing on disk, and draws what changed.

## The steps

A scene is built in four steps, from the user's description of it.

- 1. Greybox. Block the scene out (Greybox first, below): every kind of object a grey box its planned size, placed in the scene file, and previewed from the camera and from above. Done when every object the user described stands in the scene as a box, nothing overlaps, and the camera frames it.
- 2. Ask. Show the user the greybox: each part file with its size and place, and the previews. Ask in one message whether the layout is right, and whether they want agents to model the main pieces, one agent per part file (Several agents at once, below), or you to model them yourself. Wait for the answer; move the boxes as it says and ask again, until the user confirms the layout.
- 3. Build. Replace every box with its model, as the user chose: by agents, or one by one yourself. Done when no grey box is left in the scene.
- 4. Finish. Light the scene, set its camera, fix where parts meet, and preview the whole with the default settings for the final look.

## Getting started

- The program. `editor.exe` is the Slime editor the user runs. Ask for its path once, if you do not know it.
- Find the scene with `editor.exe --info`. It prints a table for each running editor: its process id, its scene's file, whether the scene is temporary, the `shapes/` folder for its parts, how many objects, shapes, lights and shape files it has, each file's errors (with the line) and warnings, each object's slots and the material file each finds (or that it is guessed), and the `.slime` files no object uses yet. The objects themselves are in the scene file. Run it before you start, and again whenever you want to see where the scene stands. `--info scene.json` tells the same of a scene file. With no editor running, ask the user to open it; with two, ask which scene is theirs.
- The scene file. Every scene has one, from the moment the editor opens it. A new scene is temporary, in a folder of its own: when the user saves it, the folder moves where they choose, and the old paths stop working. A path that is gone means just that: run `--info` again for the new one.
- The parts. One `.slime` file per kind of object, in `shapes/` beside the scene file; the scene's own materials in `materials/` beside it, one file each.
- A reference image, when the user gives one: note its camera (height, direction, lens) and its light, and check your previews against it from the same side.

## The scene file

```
{
  "version": 2,
  "camera": {"target": [0, 1, 0], "distance": 12, "yaw": 30, "pitch": 15, "fov": 50},
  "objects": [
    {"name": "ground", "file": "shapes/ground.slime", "position": [0, 0, 0]},
    {"name": "tree 1", "file": "shapes/tree.slime", "position": [-3, 0, 1.5], "rotation": [0, 40, 0],
     "params": {"height": 4.5, "seed": 1}},
    {"name": "tree 2", "file": "shapes/tree.slime", "position": [2.5, 0, -2], "scale": 0.8, "params": {"seed": 2},
     "materials": {"leaves": {"material": "autumn_leaves"}}},
    {"type": "light", "name": "sun", "rotation": [50, 30, 0],
     "params": {"kind": "directional", "color": [1, 0.85, 0.65], "intensity": 4}},
    {"type": "light", "name": "lamp", "position": [1, 2.2, 0],
     "params": {"kind": "point", "color": [1, 0.7, 0.4], "intensity": 6, "range": 8}}
  ]
}
```

Meters, Y up. An object is a shape, a `file` relative to the scene file, or a `"light"`; each has a `name`, a `position`, a `rotation` in degrees about X, then Y, then Z, and a uniform `scale`, all optional. A shape's `params` are its main shape's parameters, by name; one left out takes its default. Its `materials` bind slots to other materials and give them values (Part 5). A light is `"point"` (with a `range` it fades out at, and a bulb `radius`) or `"directional"`, shining along its +Z (a rotation about X above 0 tilts it down); both take `color`, `intensity` and `shadows`. The `camera` orbits `target`: `distance` from it, turned `yaw` degrees about Y and `pitch` above the ground, with a vertical `fov`. Left out, the editor frames the scene.

- Read it before you write it. The editor writes the user's own changes to the file a second after they make them: start from the file as it is, and write it whole, as valid JSON, at once.
- A write wins. When the file changes on disk just as the user changes the scene, the editor takes the file, and the user's change comes back with Undo. Read, change and write in one go, never from a copy read long before.
- Part first, then its object. Write a part's file and check it before adding objects that use it.
- Materials by name. Paint with slot names the library has (Part 5), or write the scene's materials in `materials/`; `--info` and `--preview` list the slots still guessed.

## Checking your work

Look at what you made. `--preview tower.png` draws a shape file or a scene with no window, framed whole, and writes `tower.png`. `--yaw` turns the camera about Y, 0 from the front (+Z) and 90 from the left (+X); `--pitch` raises it, 0 level and 90 from above. Each takes a list, for several sides in one run, written one image each with the side in the name: `tower_90_25.png` is yaw 90, pitch 25.

```
editor.exe work/tower.slime --preview previews/tower.png --yaw 0,90,180,270 --pitch 25 --upscaler off --frames 3
editor.exe scene.json --preview previews/scene.png --yaw 30 --pitch 15 --size 1600x900
```

- A part alone fails with its error, and the line, when it does not compile. `--upscaler off --frames 3` is quick, but its shadows and occlusion stay speckled: that is noise, not a material.
- The whole scene prints the errors of its parts and draws without the ones that fail. Keep the defaults for the final look. For a close-up, `--target x,y,z` is the point looked at and `--extent meters` the height the view covers there.
- Sides by name. `--from front,back,left,right,top,bottom` in place of `--yaw` and `--pitch`, each written with its name (`tower_front.png`); left is the shape's own, +X. `--projection orthographic` draws them without perspective, every side at one scale, for proportions and where parts meet.
- What to draw. `--mode` takes the editor's view menu, in lower case: `rendered` by default, `normals` for bumps and seams, `material-ids` for which paint covers what, `cavity` and `edge` for dirt and wear masks; a wrong name lists them all.
- Never break a file the user is watching. Draft a part in `work/` under its final name, preview it there, then copy it into `shapes/`. A file that does not compile keeps its last shape in the editor, its errors marked, until it does.

## Greybox first

Before modelling anything, block the scene out. Make one part file per kind of object, its main shape a grey box its planned size, standing on the floor about its own origin, and place the objects that use it in the scene file. Preview it from the camera and from above (`--from top --projection orthographic`): the layout, the scale and the gaps show before any detail is made, and the user sees the scene take shape at once.

```
; teapot.slime, a greybox
(defn teapot []
  "A teapot 0.3 m wide with its spout and handle and 0.17 m tall, standing on the floor, its spout on +X."
  (paint @grey (box :size [0.3 0.17 0.17] :align [0 -1 0])))
```

- The box is the brief. Its size, its origin, its facing and its doc string are what the part must fill. Whoever models it replaces the box and keeps the file name, the function name and the parameters the scene uses.
- Fix the layout on the boxes. Move them until nothing overlaps and the camera frames the scene: a box moves for free, while moving a finished part means reworking the parts around it.
- Then ask, then model. With the layout fixed, ask the user (step 2) before modelling. The boxes are replaced one by one, by you or by agents, and the scene stays whole throughout. A greybox is new and only a box, so it goes straight into `shapes/`; its model is drafted in `work/` like any part.

## Several agents at once

When the user chooses agents (step 2), split the main pieces among them, one agent per part file. You are the lead: you write the brief and the scene file; each agent writes only its part.

- A brief from the greybox. With the layout confirmed, write a brief in a file beside the scene that every agent reads: the look, the layout in meters (Y up, the ground at y 0, where the camera stands), each part's file, size and place, and the materials: the library's and the scene's `materials/`, which every agent's slots find by name.
- Where parts are modelled. An object that is one thing, a tree, a crate, a lamp post, stands on the floor about its own origin, and the scene places it: one file, many objects, varied by their params. A structure that must fit the layout, terrain or a wall around a town, is modelled where it goes and placed at [0 0 0].
- Previews take turns. Each needs gigabytes of memory and the GPU the user's editor runs on, so one waits for another to finish, saying so: run them with a generous timeout. Six to eight agents is plenty.
- The lead checks the whole. As parts land, preview the scene, fix where parts meet, and add the lights and camera.

## Handing over

The user moves and tunes objects in the editor and edits files in its text editor, and may ask you for more: read the files again first. The Export button writes a `.glb`, as does `editor.exe scene.json --export scene.glb`.
