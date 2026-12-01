# Creating objects

An object is a shape (Slang) plus its materials (C++). Each lives in its own folder, `content/objects/<name>/`. See
`barrel/` for a small, complete example.

# Technical

Read these first:
- The SDF API in `/engine/slang/sdf/`: `core.slang` (`IShape`, `ISdfValue`, frames), `primitives.slang` (the
  primitives, each a shape of its own and a leaf to build with), `profiles.slang` and `modifiers.slang`.
- The Slang documentation in `/ext/slang-master/docs`, when the language itself is unclear.
- The existing objects in `content/objects/`, for idiom and for parts you can reuse. A shape file can import another
  object's shape by name (`import fluted_column;`).

An object's files:
- `shapes/<name>.slang`: one struct implementing `IShape`, with `Params` (what C++ can vary), `bounds` (a box that holds the
  shape tightly) and a `[Differentiable]` `eval` (or `IShapeParts` for a shape in parts), and optionally
  `IShadowShape` as well (see below). Start the file with a one-line comment: its size, where its origin is, and what
  each material slot is for.
- `<name>.cpp`: a builder in `namespace Objects` that adds the materials to the scene and returns
  `Object("<Name>", LoadShape("<name>"), {slot0, slot1, ...})`.
- `Objects.h`: declare the builder, with a comment giving the object's size and where its origin is.
- `Objects.cpp`: add the object's entry to `Library()`, named after its folder, with how the viewer frames it. Preview
  it with `build\release\bin\viewer.exe <name>`, which compiles only that object; saved changes to its `.slang`
  file show while it runs.
- `textures/` (optional): `.jpg` or `.png` images. The build
  copies and compresses them on its own.

 Use real-world units (meters) and Y up. Position the object resting at X=0, Z=0, on the Y=0 plane.

# Shapes
- Combine geometric primitives, modifiers and operations to create your shape.
- Avoid creating sparse shapes. This helps the engine render at a sufficient speed. Keep `bounds` tight around the
  shape: empty space in the box costs time.
- Use mirroring and repetition for locally repeated parts. 
- Keep the distance field correct: an operation that makes the distance wrong (such as a large non-uniform scale)
  makes the march slower or wrong.

## Parts (optional)

A large shape with several separate pieces can implement `IShapeParts` instead of `IShape`, so the renderer culls each
part by its own box and a hit evaluates only the part it hit. See `knight/shapes/knight.slang`.
- `static const uint kParts`: how many parts.
- `partBounds(part, prm)`: a tight box around that part's surface.
- `[Differentiable] evalPart<R>(part, p, prm)`: that part's value, as `eval`'s.

The shape is the union of its parts: anything that blends, carves or paints across two pieces must go in one part.
Every part paints with the shape's material slots. Split where pieces meet with a plain union, into parts whose boxes
overlap little.

## Shadow shape (optional)

A shape may also implement `IShadowShape`, so a dynamic Object of it casts its sun and point light shadows and ambient
occlusion with something cheaper than itself, usually a few capsules or boxes. See
`walking_knight/shapes/walking_knight.slang`.
- `shadowBounds(prm)`: a box around the shadow shape.
- `shadow(p, prm)`: its distance, a plain `float` (exact or an underestimate).

An Object does not shadow itself with it. Static Objects bake their shadows from their own shape, so it only matters
for dynamic ones; leave it out otherwise.

## The SDF API

`R` is the value type (`float` or `SdfSample`). Sizes in function forms are half sizes, angles in degrees, and the
last argument is the material slot. Read the comment above each function in its file for the details.

### Primitives (`primitives.slang`)

Each is centered on its origin, along Y where it has an axis. All but `sdfPlane` are also a shape of their own
(`Box`, `Sphere`, …), placed from C++ with `Primitives::` (`src/core/Primitives.h`).

| Function | Shape |
|---|---|
| `sdfSphere(p, radius, slot)` | Sphere |
| `sdfBox(p, halfSize, rounding, slot)` | Box, edges rounded inside the size |
| `sdfBoxFrame(p, halfSize, edge, slot)` | The edges of a box, bars `2 * edge` thick |
| `sdfCapsule(p, radius, halfLength, slot)` | Capsule along Y |
| `sdfCapsule(p, a, b, radius, slot)` | Capsule from `a` to `b` |
| `sdfCylinder(p, radius, halfHeight, rounding, slot)` | Cylinder along Y, rims rounded |
| `sdfCylinder(p, a, b, radius, rounding, slot)` | Cylinder from `a` to `b` |
| `sdfCone(p, halfHeight, bottomRadius, topRadius, slot)` | Capped cone along Y |
| `sdfCone(p, a, b, bottomRadius, topRadius, slot)` | Capped cone from `a` to `b` |
| `sdfRoundCone(p, bottomRadius, topRadius, halfHeight, slot)` | Two spheres joined by a cone, along Y |
| `sdfRoundCone(p, a, b, bottomRadius, topRadius, slot)` | Round cone from `a` to `b` |
| `sdfTorus(p, majorRadius, minorRadius, slot)` | Ring in the XZ plane |
| `sdfCappedTorus(p, majorRadius, minorRadius, halfAperture, slot)` | Part of a ring, open around +Z |
| `sdfEllipsoid(p, radii, slot)` | Ellipsoid (a bound, not exact) |
| `sdfHexPrism(p, radius, halfHeight, slot)` | Hexagonal prism along Y, radius to a side's middle |
| `sdfOctahedron(p, radius, slot)` | Octahedron, corners on the axes |
| `sdfPyramid(p, halfBase, halfHeight, slot)` | Square pyramid along Y |
| `sdfPlane(p, normal, height, slot)` | Infinite half-space; intersect it with something bounded |

### Profiles (`profiles.slang`)

2D, in the XY plane. Turn them into solids with `extruded` or `revolved`.

| Function | Shape |
|---|---|
| `sdfCircle(p, radius, slot)` | Circle |
| `sdfRectangle(p, halfSize, rounding, slot)` | Rectangle, corners rounded |
| `sdfSegment(p, a, b, slot)` | Line segment (round it for a thickness) |
| `sdfTriangle(p, a, b, c, slot)` | Triangle |
| `sdfArc(p, radius, apertureDegrees, halfWidth, slot)` | Stroke along part of a circle, open around +Y |
| `sdfRegularPolygon(p, radius, sides, slot)` | Regular polygon, radius to a corner |
| `sdfIsoscelesTrapezoid(p, bottomHalfWidth, topHalfWidth, halfHeight, slot)` | Trapezoid symmetric about Y |
| `sdfUnevenCapsule(p, bottomRadius, topRadius, halfHeight, slot)` | Two circles joined by tangents |
| `sdfEllipse(p, radii, slot)` | Ellipse (a bound, not exact) |
| `sdfPolygon<R, N>(p, corners, slot)` | Closed polygon through `N` corners, may be concave |

### Operations (`core.slang`, `modifiers.slang`)

| Function | Result |
|---|---|
| `R.opUnion(a, b)` / `R.opSmoothUnion(a, b, k)` | Both parts; smooth blends them over `k` |
| `R.opIntersect(a, b)` / `R.opSmoothIntersect(a, b, k)` | Where they overlap |
| `R.opSubtract(a, b)` / `R.opSmoothSubtract(a, b, k)` | `a` with `b` carved out |
| `opXor(a, b)` | In one part but not both |
| `sdfNone<R>()` | No surface: what a union of parts starts from |

### Modifiers (`modifiers.slang`)

A modifier that returns a `Frame` moves the point: evaluate the part at `f.p`, then `f.apply(...)` the result. One
that returns a `float3` gives the point to evaluate at. One that takes `R` changes a part's value.

| Function | Gives | Effect |
|---|---|---|
| `rotated(p, rotation)`, `rotated(p, axis, degrees)`, `rotatedX/Y/Z(p, degrees)` | `Frame` | Turns a part |
| `scaled(p, k)` | `Frame` | Uniform scale |
| `placed(p, position, rotation, k)` | `Frame` | Scale, turn, then move |
| `mirrored(p, x, y, z)` | `Frame` | Mirror images across the chosen planes |
| `repeatedPolar(p, count)` | `Frame` | `count` copies around Y |
| `twisted(p, degreesPerMeter, factor)` | `Frame` | Twist about Y (`twistFactor`) |
| `bent(p, degreesPerMeter, factor)` | `Frame` | Bend in the XY plane (`bendFactor`) |
| `revolved(p, offset)` | `Frame` | A profile turned about Y |
| `extruded(p, halfHeight)` | `Extrusion` | A profile spread along Z |
| `repeated(p, spacing, count)` | `float3` | Copies on a grid |
| `elongated(p, halfLength)` | `float3` | Stretches a part, filling the gap with its middle |
| `rounded(r, radius)` | `R` | Inflates a part |
| `onion(r, thickness)` | `R` | Hollow shell |
| `displaced(r, p, amplitude, frequency)` | `R` | Sine ripples on the surface (`displaceFactor`) |
| `withNoise(r, p, amplitude, frequency, octaves, factor)` | `R` | Fractal terrain noise of X and Z on the surface (`noiseFactor`) |
| `withNoise3(r, p, amplitude, frequency, octaves, factor)` | `R` | Fractal solid noise on every side (`noise3Factor`) |
| `bonePoint(bone, p)` | `BonePoint` | A part that follows a bone of the Object's rig |

# Materials
- The engine currently supports base color, plus optional ORM and normal maps. More complex materials will be
  added later.
- Find suitable textures using the omni-slurp tool at /tools/omni-slurp.
- Use the builders in `src/core/MaterialBuilders.h`: `Plain` (a flat color), `Textured` / `Tinted` (a base color
  texture), `Pbr` (`<stem>_Albedo`, `<stem>_ORM` and `<stem>_Normal`) and `Glowing` (emissive only).
- A material slot index in `eval` picks one of the materials in the list the builder passes to `Object`.

# Contributing
- You are welcome to implement new modifiers, primitives or profiles to the API.

# Workflow
- Ask follow-up questions until you have a clear idea of what to create. This includes the overall shape, parts, detailing, materials, image textures, and animation.
- You are allowed to request for reference data: for example images, ortographic top-side-front-back views or 3d models.
- Use textures for fine detail: this includes color patterns, paintings, text, edge wear.  
- Work in quick sessions: spend at most a few minutes on each iteration. Do not test the scene yourself unless the
  user asks you to.
- Ask for feedback after each iteration. Keep going until the user says it is complete.
