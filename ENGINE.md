# Requirements

A real-time SDF renderer for Windows and NVIDIA RTX 4070 (Ada), built on D3D12. The scene is rendered by sphere tracing in compute shaders, shaded with PBR materials, and upscaled to the display.

## Decisions

| Area | Choice | Reason |
|---|---|---|
| Host language | C++20, MSVC, CMake | Native D3D12 headers, Slang C++ API, PIX/Nsight support |
| Graphics API | Direct3D 12, Shader Model 6.6+ | Bindless resources, native Windows tooling |
| Shading language | Slang | Generics and modules for materials and SDF nodes; compiles to DXIL |
| Primary visibility | Compute sphere tracing | Hardware RT does not accelerate SDF evaluation; decided against for v1 |
| Acceleration | Software BVH over Objects, per-tile Object lists and start depths | Culls SDF evaluation, which dominates frame cost |
| Upscaling | DLSS Super Resolution, FSR 2 fallback | Largest FPS gain on the target card; FSR runs on any GPU |
| Texturing | glTF-style metallic-roughness PBR, BC-compressed | Standard material model, good tooling, small memory footprint |

Out of scope for v1: Vulkan, macOS/Linux, hardware ray tracing, networking, a full editor UI.

## Glossary

- **Scene:** a collection of Objects arranged in a hierarchy.
- **Object:** a placed entity in the Scene.
- **SdfTree:** the shape of an Object. A tree of SdfNodes; its root node defines the final distance field.
- **SdfNode:** one node of an SdfTree. Exactly one of:
  - **Primitive:** sphere, box, rounded box, capsule, torus, cylinder, cone, ellipsoid, plane. Each carries a material slot.
  - **Modifier:** transforms its single child. Transform, repeat, polar repeat, mirror, twist, bend, displacement, round, onion.
  - **Operation:** combines its children. Union, smooth union, subtract, smooth subtract, intersect, smooth intersect.
- **Material slot:** a per-SdfTree material index. The Object using the tree maps each slot to a material ID, so one SdfTree serves Objects painted differently.
- **MaterialSet:** up to four `(materialId, weight)` pairs describing the material at a point. Weights sum to 1. Smooth operations blend their children's MaterialSets.

## Targets

- **Resolution:** 2560×1440 output. Internal render resolution 1707×960 with DLSS Quality (about 66% scale).
- **Frame rate:** 60 FPS minimum, uncapped as a stretch goal. Measured on the RTX 4070 with the reference scene.
- **Memory:** 2 GB VRAM budget for textures, the rest for render targets and buffers. Track with DXGI `QueryVideoMemoryInfo`.

## Scene hierarchy

- **Hierarchy:** Objects form a tree. Each Object has a local transform (translation, rotation as quaternion, uniform scale), an optional parent, and a list of components.
- **Storage:** a flat array of Objects with parent indices, not heap-allocated pointers. Cache-friendly traversal and easy serialization.
- **Components:**
  - `SdfTree`: a reference to the shape, and the material ID for each of its material slots
  - `Light`: directional or point
  - `Camera`: perspective camera

## SdfTree

An SdfTree is a DAG of SdfNodes. Every SdfNode is a Primitive, a Modifier, or an Operation.

### Node kinds

- **Primitive:** a leaf. Defines a distance function in its local space and a material slot. One SdfTree can carry many slots; a slot set on a subtree applies to every primitive below it that has no closer slot.
- **Modifier:** wraps one child and changes the input point or output distance.
  - Transform: moves, rotates or uniformly scales the child.
  - Repeat, polar repeat, mirror: domain repetition of the child.
  - Twist, bend: non-Euclidean deformations. The distance is scaled down by the deformation's largest stretch over the child's bounds, so it stays a bound.
  - Displacement: adds noise or a texture-driven offset to the child's distance.
  - Round, onion: offset the distance (inflate, hollow).
- **Operation:** combines two or more children.
  - Union, smooth union, subtract, intersect, smooth intersect.
  - Materials: hard union and intersect take the winning child's MaterialSet. Smooth operations blend the children's MaterialSets with the same weight `h` used for the distance. Subtract keeps the first child's MaterialSet.

### Evaluation strategy

Every node kind is a hand-written Slang struct implementing `ISdf` (`shaders/sdf/`): primitives are plain structs, modifiers and operations are generic over their children. An SdfTree becomes one nested type and a constant of that type holding its numbers, for example `Translate<Union<Box, Mirror<Translate<Cylinder>>>>`. The C++ side (`src/core/SdfCodegen.cpp`) only writes these types and initializers; the node math lives in Slang, which type-checks and specializes it.

Each node implements one method, `R eval<R : ISdfValue>(float3 p)`, for two value types:

- `float`: the distance alone.
- `SdfSample`: the distance and the MaterialSet.

The scene's trees form one generated module with two functions that switch on the tree index:

```slang
float mapDist(uint tree, float3 p);                         // march, normals, shadows
float mapMaterial(uint tree, float3 p, out MaterialSet m);  // once per hit; m holds material slots
```

`mapDist` carries no material bookkeeping, so the march loop stays cheap. `mapMaterial` runs once per pixel at the final hit point. Unions of many hard-edged parts nest into a bounding hierarchy (`CulledUnion`), which skips a group whose box is no nearer than the parts already evaluated.

The C++ SdfTree evaluates the same distance and MaterialSet on the CPU, for tests and tools.

##  Acceleration structure

Two levels, both built on the GPU with software traversal.

### Top level: Object BVH (TLAS)

- Leaves are Objects, each with a world-space AABB.
- Built with LBVH (Morton codes, bitonic sort, Karras hierarchy, atomic bottom-up refit) on the GPU. Full rebuild is fast for up to about 10k Objects. A radix sort can replace the bitonic sort if rebuild time matters at that scale.
- Static scenes build once. Dynamic scenes rebuild only when the dirty list is non-empty.

### Bottom level: the SdfTree itself

- Every SdfTree is evaluated directly (`mapDist`). Per-tree brick maps (baked sparse distance grids) were built and removed: in the Hall they were slower than evaluating the trees, whose `mapDist` is cheap and whose evaluations are mostly near a surface.

### Per-tile culling

- Screen is divided into 8×8 tiles.
- A compute pass tests each Object's AABB against each tile's frustum slice and writes a per-tile list.
- Marching only evaluates the Objects in the tile's list.
- Tile depth (`csTileDepth` in `march.slang`): one thread per tile sphere traces a cone around the tile's pixel rays (up to 16 steps) until the free space around its axis is no longer wide enough for the cone. The tile's pixel rays start at that depth, and listed Objects whose boxes lie wholly nearer are dropped from the list.
- Shadow and AO rays leave the tile's frustum. A shadow ray walks the Object BVH once against its segment, grown by its penumbra reach ((tEnd + tOffset) / k), and steps through that list of up to 16 Objects; with more it traverses the BVH per step. AO samples read the baked distance of the static Objects (below) and the movable Objects live.

### Marching

- One thread per pixel. The ray traverses the Object BVH through the tile list, then marches each candidate Object in its local space.
- Rays start at their tile's depth and step by the nearest listed Object's `mapDist`.
- Terminate on hit, on exceeding `maxDistance`, or after `maxSteps`. Output step count to the G-buffer for profiling.
- On hit, call `mapMaterial` once to get the MaterialSet, then write it to the G-buffer.

## Baking

### Environment and lighting

- Baked AO and shadows are optional (`--skip 32`, `--skip 128` trace them live). Ambient occlusion keeps its runtime SDF formula, but its three samples read the static Objects' distance from the sun visibility grid's second channel (R8, -2.5 cm to 20 cm, baked in the same pass) and only the movable Objects are evaluated live.
- Sun shadows are baked for static Objects: a dense world-space grid (5 cm, R8G8 with the AO distance) of sun visibility, each voxel the soft shadow of a ray from it through the static Objects (`core/SunVisibility.h`, `csBakeSunVisibility`). Shading traces the first 0.5 m of its shadow ray live through every Object, for contact shadows, then reads the grid where that ray ends; the bake measures penumbrae from that far back, so they match the live ray. Movable Objects (`Object::movable`) are left out of the bake and traced live. The bake is cached on disk, keyed on the static Objects, the sun direction and the voxel size.
- The sky is an equirectangular HDR image. At load its sun is cut out into a directional light (unless the scene has one) and the rest is projected to spherical harmonics for diffuse light; reflections sample its mips.

## Materials and PBR textures

### Material model

Metallic-roughness, following glTF 2.0:

| Parameter | Format | Notes |
|---|---|---|
| Base color | BC7 sRGB | RGB + alpha unused |
| Metallic / roughness / AO | BC7 linear | Packed ORM |
| Normal | BC5 | Two-channel, Z reconstructed in shader |
| Emissive | BC7 sRGB | Optional |

Materials are rows in a structured buffer indexed by material ID. Each row holds the texture indices, scalar factors, and flags.

**MaterialSet.** A point's material is up to four `(materialId, weight)` pairs with weights summing to 1. Material IDs are 8-bit, so a scene holds up to 256 materials. Rules:

- A hard surface has one pair with weight 1.
- Smooth operations combine child sets using the blend factor `h`. If more than four distinct materials meet at a point, drop the smallest weight and renormalize.
- Shading evaluates each material with weight above 1/256, then blends the sampled surface properties (base color, metallic, roughness, AO, emissive, and world-space normal) before one BRDF evaluation. Blending sampled values rather than material parameters means textured materials blend correctly.
- Pixels with a single material take the fast path and pay no blending cost.

## Upscaling


Implementations: `DlssUpscaler` (NGX, DLSS SDK) and `Fsr3Upscaler` (FSR 3.1, FidelityFX API). DLSS by default, falling back to FSR 3.1 and then to native rendering; switchable at run time. Render scales are the upscalers' presets, 100% to 33%.

###  Inputs

The upscaler needs color, depth, motion vectors, jitter offset, and exposure. Each comes from the renderer:

- **Depth:** the march writes hit distance along the view ray, converted to view-space depth.
- **Motion vectors:** for each hit, reproject the world position with the previous frame's view-projection matrix. Object motion and camera motion both contribute.
- **Jitter:** sub-pixel projection offset from a Halton(2,3) sequence, applied in the camera.

## Shader organization

Slang modules:

```
shaders/
  common/     math, random, sampling, packing
  sdf/        node primitives, modifiers, operations, generated map() (per SdfTree)
  march/      sphere tracing, tile depth, ray cones
  material/   triplanar, normal mapping, BRDF
  shade/      lighting, shadows, IBL
  post/       tonemapping, bloom
  upscale/    motion vector and reactive-mask generation
```

- Constants shared with C++ (struct layouts, flags) live in one header parsed by both sides, or are generated by a build step.

##  Debugging and profiling

- **GPU timers:** per-pass timestamps shown in an ImGui overlay.
- **Debug views:** step count heatmap, tile Object counts, normals, motion vectors, material IDs, ray cone footprint.
