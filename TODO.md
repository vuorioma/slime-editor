# TODO

Work plan for the renderer described in `ENGINE.md`. Phases are ordered so each one ends with something visible on screen or a passing test. Each item says what "done" means.

Decisions on top of `ENGINE.md`:

- **Authoring:** a C++ builder API first (like the demo's `Sdf.*` C# builders); scene files come last.
- **Reference scene:** the Hall map ported from `sdf-demo/scenes/maps/HallMap.cs`. The 60 FPS target is measured there.
- **Interaction:** free-fly camera only. No player, physics or collision.
- **Tests:** CPU unit tests only. GPU output is checked by eye, debug views and PIX.
- **Upscaling:** FSR first, DLSS second, both behind one `Upscaler` interface.
- **Textures:** the demo's albedo JPGs, BC-compressed offline. Without ORM and normal maps, materials use their scalar factors until real sets are added.
- **Codegen:** SdfTree Slang modules are generated and compiled at load time. No hot reload.

Starting point: a window, a D3D12 device with the Agility SDK, a swap chain, Slang-to-DXIL compilation, and one quad PSO with one frame in flight.

---

## Phase 0: Foundation

- [x] **Frames in flight.** Per-frame command allocators and fence values (2–3 frames) instead of `WaitForGpu` every frame. Done when the frame loop no longer stalls on the GPU and resize still works.
- [x] **Bindless descriptors.** One shader-visible CBV/SRV/UAV heap and one sampler heap, accessed in shaders with SM 6.6 `ResourceDescriptorHeap[]`. A simple allocator hands out persistent indices. One root signature for all passes (root constants + heap-indexed resources).
- [x] **Resource helpers.** Buffer and texture creation, upload ring for per-frame constants, a staging path for static data, and a barrier helper (or enhanced barriers if the Agility SDK version allows).
- [x] **Compute pipelines.** `ShaderCompiler` produces compute entry points; a small pipeline cache keyed by module + entry point.
- [x] **Shared constants.** One header included by C++ and Slang for struct layouts and flags (`shaders/common/shared.h` or similar). Done when a struct used on both sides has a `static_assert` on size.
- [x] **ImGui.** Dear ImGui (Win32 + DX12 backends) via FetchContent, drawn after the scene.
- [x] **GPU timers.** Timestamp queries per pass, resolved and averaged, shown in an ImGui overlay along with CPU frame time.
- [x] **Input and free-fly camera.** Raw mouse input, WASD + QE, speed modifier, right-click or toggle to capture the mouse. Perspective `Camera` with view/projection matrices.
- [x] **CPU test project.** A `sdf_engine_tests` executable with doctest (or Catch2) via FetchContent, registered with CTest. Engine code that has no D3D12 dependency goes in a static library both targets link.

## Phase 1: First sphere trace

- [x] **HDR render target.** An `R16G16B16A16_FLOAT` UAV texture at internal resolution (equal to output resolution until Phase 7).
- [x] **March pass.** A compute shader, one thread per pixel, sphere-traces a hard-coded SDF (sphere + plane) with `maxSteps`, `maxDistance` and a hit epsilon. Writes color, hit distance and step count.
- [x] **Present pass.** Tonemap (simple ACES or Reinhard for now) the HDR target into the back buffer. Switch the back buffer to an sRGB view or apply the sRGB curve in the shader.
- [x] **Normals and basic lighting.** Central-difference or tetrahedral normals, one directional light, Lambert. Done when the sphere is lit and moving the camera works.
- [x] **Step-count debug view.** Heatmap of steps per pixel, toggled in ImGui. Further debug views are added as their data exists.

## Phase 2: SdfTree and Scene (C++)

- [x] **SdfNode types.** Primitives (sphere, box with rounding, capsule, torus, cylinder, cone, ellipsoid, plane), Modifiers (transform, repeat, polar repeat, mirror, twist, bend, displacement, round, onion, slot) and Operations (union, subtract, intersect, each hard or smooth). Built as an immutable graph of shared nodes, flattened into a DAG in a node array, children first (`src/core/Sdf.h`).
- [x] **Builder API.** `Sdf::Box(...).Move(...).RotateY(...)`, `a.SmoothUnion(b, k)`; consecutive transforms merge into one node. The shape library is plain functions (`Shapes::Chair()`, `src/content/Shapes.h`).
- [x] **CPU evaluation.** `Distance(p)` and `Sample(p)` (distance and MaterialSet) for every node kind, written once over both value types like the Slang nodes.
- [x] **MaterialSet.** Up to four `(id, weight)` pairs; smooth operations blend with the smooth-min weight; past four, the smallest weight is dropped and the rest renormalized. Hard union and intersect take the winner, subtract keeps the first child. Primitives carry material *slots*; Objects map slots to material IDs (ENGINE.md updated).
- [x] **Bounds.** Conservative local-space AABB per node.
- [x] **Scene.** Flat array of Objects with parent index, local transform, and components (shape with a material per slot, light, camera). World transforms in one pass; `Validate()` checks parents, trees and slot coverage.
- [x] **Tests.** Primitive and modifier distances; Lipschitz and "never overestimates" checks over every node kind and the shape library; MaterialSet blending, truncation, renormalization and remapping; bounds contain sampled inside points; world transforms; the Hall builds and validates. The Lipschitz check found sdf-demo's bend factor slightly too generous; it now uses 1 / (1 + rate * r).

## Phase 3: Slang codegen

- [x] **Generator.** Node kinds are generic Slang structs implementing `ISdf` (`shaders/sdf/`), each with one `eval<R>` for both `float` and `SdfSample`. The generator (`src/core/SdfCodegen.cpp`) writes only a type (`Translate<Union<Box, Mirror<...>>>`) and a constant initializer per tree. Many-part unions become a bounding hierarchy (`CulledUnion`).
- [x] **Scene module.** One generated `scene` module with `mapDist(tree, p)` and `mapMaterial(tree, p, m)` switching on the tree index, loaded from source through the Slang API at scene load.
- [x] **Object data.** Structured buffer of Objects (position, rotation, scale, world bounds, tree, offset into a slot-to-material table).
- [x] **March Objects.** Each ray step takes the nearest Object, skipping Objects whose bounds are no nearer than the best so far (brute force over all Objects; Phase 6 replaces it with per-tile lists and per-Object marching). Normals come from the hit Object's own field; `mapMaterial` runs once at the hit.
- [x] **Material-ID and normal debug views.** `--view 3` / `--view 4` or the View combo.
- [x] **Tests.** Golden tests for small trees; every node kind and the whole Hall module compile through Slang to DXIL in the test run.

## Phase 4: Materials and shading

- [x] **Texture pipeline.** The build downloads `texconv` and compresses `assets/textures/*.jpg` to BC7 sRGB DDS with mips in `build/<preset>/assets/textures/` (a CMake target, not a script). No default ORM or normal textures: without a texture, a material uses its scalar factors, as in glTF.
- [x] **DDS loader.** DX10-header DDS, BC1–BC7 and 32-bit formats, all mips; `Uploader::UploadTexture` copies through `GetCopyableFootprints`.
- [x] **Material buffer.** Base color, base color texture, emissive, metallic, roughness, texture scale.
- [x] **Triplanar mapping.** Base color, in Object local space, mip level from the pixel's footprint on the surface.
- [x] **MaterialSet shading.** Each material with weight above 1/256 is sampled and the sampled properties blended before one BRDF evaluation; one material takes a fast path.
- [x] **BRDF.** GGX with height-correlated Smith visibility, Lambert diffuse, metallic-roughness. Lights keep sdf-demo's convention (no 1/pi).
- [x] **Lights.** One directional sun and point lights with sdf-demo's range falloff, from the Scene's light components.
- [x] **Soft shadows.** Ported from sdf-demo: improved penumbra estimate, per-pixel jitter, point lights skip shadows where too faint.
- [x] **Ambient occlusion.** Ported from sdf-demo.
- [x] **Sky and IBL.** An equirectangular HDR sky (`assets/textures/sky.hdr`, `core/SkyMap`) with fog towards it. Texels above a threshold become the sun's directional light; diffuse sky light is band-2 spherical harmonics; specular samples the sky's box-filtered mips by roughness with an analytic environment BRDF.

## Phase 5: Hall reference scene

- [x] **Shape library.** WallWithDoorway, FlutedColumn, Table, Chair, Bookshelf, Crate, Barrel, HangingLamp, LampPost, WallLight. Bookshelf layouts differ from the demo's (C++ random numbers, same seeds).
- [x] **Materials.** The demo's Hall materials; metallic and roughness picked by eye, bulbs emissive at 4x their color.
- [x] **Hall map.** `src/content/Hall.cpp`. Placement is the Object transform, so the 45 shapes share 23 trees (eight chairs, one tree). The engine starts at the demo's spawn point.
- [ ] **Visual parity.** Side-by-side screenshots against the Godot demo from the same camera positions. Not done yet: needs the Godot demo running next to the engine. Mirrors/reflections from the demo are not in `ENGINE.md` and are skipped.
- [x] **Baseline numbers.** In `PERF.md`.

## Phase 6: Acceleration

- [x] **TLAS (LBVH on GPU).** Morton codes from Object AABB centers, GPU bitonic sort (not radix: simpler, and fine up to ~10k Objects), Karras-style hierarchy build, bottom-up AABB refit with atomics (`shaders/accel/bvh.slang`). Rebuilds while a dirty flag is set (once, for now: Objects are static). CPU reference build and validator in `src/core/Bvh.cpp`, tested; `--debug` reads the GPU tree back and validates it.
- [x] **Per-tile culling.** 8×8 tiles; a compute pass walks the TLAS against each tile's frustum (four side planes and a far plane) and writes per-tile Object lists, nearest first, up to 63 (`shaders/accel/tiles.slang`). The march's thread group is the tile: it loads the list into group shared memory and its primary rays use only that list; an overflowing tile falls back to the BVH. AO reads the bake (static) and the movable list; shadow rays gather their own list from it once (`RayList`), `--skip 64` turns that off. Debug view: tile Object counts (`--view 5`); `--skip 8` turns tile lists off.
- [x] **Brick baking.** `shaders/bake/bricks.slang`: one pass classifies every brick by `mapDist` at its center (Lipschitz bound over the brick), a second samples the bricks that may come within 4 voxels of the surface (8³ voxels plus a 1-voxel border, 10³ half floats). The CPU finishes the map from the readback (`BuildBrickMap` in `src/core/BrickMap.cpp`): bounds tightened from the samples, bricks shown empty or interior drop their samples, `minDist`/`maxDist` per brick. Per-SdfTree voxel size (`SdfTree::voxelSize`, 4 cm by default). Every GPU bake is checked against `SdfTree::Distance` on the CPU at 4000 random points. Tested: CPU bakes of every node kind never overestimate `Distance`.
- [x] **Brick storage.** Two-level index: a page table over pages of 4³ bricks (empty pages hold only a distance bound), then 64 brick entries per non-empty page (atlas slot, half-float min/max). Samples in one `R16_FLOAT` 3D atlas. VRAM accounted against the 2 GB budget in the log and the Stats window. Hall: 11 of 23 trees, 2250 bricks, 7.5 MB. Debug view: the stored bricks as lit boxes (`--view 6`).
- [x] **Brick file cache.** `build/<preset>/cache/bricks/<key>.bricks`: header (magic, version, key, tree bounds, voxel size, grid, counts), page table, brick entries, FP16 samples. The key hashes the tree's generated Slang, its voxel size and the format version. A bake is written and read back before upload, so the first run goes through the load path too.
- [x] **Brick marching.** `treeDistance` in `march.slang`: the baked bound (trilinear atlas sample minus a 0.9-voxel margin, or the brick or page bound, or the distance to the grid outside it) while it is at least 2 voxels; `mapDist` below that, so hits, normals and materials are exact. AO always uses `mapDist`; soft shadows use the baked bound only where it cannot darken the penumbra (`h >= t / k`), since bounds well short of the distance (empty pages, outside a tree's bounds) otherwise cast extra shadows. `--skip 16` evaluates every tree directly. Not faster in the Hall: west hall march 14.4 ms with brick maps, 12.7 ms without (`--skip 16,0,17,1` in one run): +1.25 ms outside the sun shadow, +0.4 ms in it. The baked trees are furniture whose `mapDist` is already cheap, most evaluations are near a surface (lookup and `mapDist` both), and baked bounds step shorter. Images with and without brick maps match (0.04% of pixels differ by more than 32/255). With brick maps off, 12.7 ms is also above the 11.3 ms measured before they existed: not yet explained (shader size, or run-to-run variance).
- [x] **Baked sun visibility.** Hybrid sun shadow: live for the first 0.5 m, then a baked 986×172×986 R8 grid over the Hall (185 MB, 1.6 s bake, cached). West hall march 13.3 ms live, 8.6 ms baked; images match except slightly lighter beam penumbrae and a faint leak where the beams meet the wall top. `--skip 32` traces the sun shadow live. Movable Objects are traced live; the BVH does not rebuild for them yet.
- [x] **Direct-eval threshold.** Trees with at most 4 nodes, or infinite bounds, evaluate `mapDist` directly (the Hall's floor, walls and beams).

## Phase 7: Upscaling

- [x] **Internal resolution.** The march, tile lists and upscaler inputs at render size; the upscaled image, present and UI at display size. Debug views show the render-resolution images scaled up.
- [x] **Jitter.** Halton(2,3) sub-pixel offsets applied in the camera projection (`JitterOffset`, `JitterProjection` in `core/Camera`), 8 phases until an upscaler sets the ratio. Off by default; GUI checkbox and `--jitter`.
- [x] **Depth.** The march writes device depth (reversed Z, infinite far, 0 on a miss) to an `R32_FLOAT` target. Debug view `--view 6`.
- [ ] **Motion vectors.** Done: `R16G16_FLOAT`, previous minus current pixel position, unjittered; the hit's local point is placed with the previous frame's Object transforms (`previousObjectsIndex`, the current buffer while nothing moves); the sky moves with the camera's rotation. Debug view `--view 8`; tests of the math in `CameraTests`. Left: an animated Object (spin/bob) to test Object motion, which needs per-frame Object uploads and BVH rebuilds.
- [x] **Exposure.** The fixed exposure setting, in `UpscalerInputs`.
- [x] **`Upscaler` interface.** `src/Upscaler.h`. Chosen in the Stats window or with `--upscaler dlss|fsr|off` (a list for scripted runs) and `--quality 0-4`: Native AA (100%), Quality (67%), Balanced (59%), Performance (50%), Ultra Performance (33%). DLSS falls back to FSR 3.1, then to no upscaler. Jitter is always on with an upscaler, over 8 × ratio² phases. Sharpness slider for FSR (DLSS has dropped sharpening).
- [x] **`Fsr3Upscaler`.** FSR 3.1 through the FidelityFX API: SDK 1.1.4's headers and AMD's signed `amd_fidelityfx_dx12.dll`, fetched by CMake and loaded at run time, so a missing DLL only disables it.
- [x] **`DlssUpscaler`.** DLSS Super Resolution through NGX (DLSS SDK v310.9.16, fetched by CMake; `nvngx_dlss.dll` next to the executable). Initialized with a project ID (`NVSDK_NGX_D3D12_Init_with_ProjectID`): NGX rejects application ID 0. Auto exposure, reactive mask as the bias mask.
- [x] **Reactive mask.** Written by the march (not `shaders/upscale/`): the emissive share of each pixel's color, `R8_UNORM`. Debug view `--view 8`. All inputs, with the history reset flag (first frame, resize, cuts, jitter toggled), near plane, field of view and frame time, are gathered in `UpscalerInputs` (`Renderer::LastUpscalerInputs`).
- [x] **Measure.** West hall, 2560×1421 output: native 8.8 ms; DLSS Quality 5.3 ms (march 4.0, upscale 1.2); FSR 3.1 Quality 5.0 ms (march 4.0, upscale 0.9). Far past 60 FPS. Images match native closely with a still camera; moving content is not checked yet.

## Phase 8: Post

- [ ] **Tonemapping.** Replace the Phase 1 placeholder with a chosen operator (ACES fit, AgX or similar), after upscaling.
- [ ] **Bloom.** Downsample/upsample chain, after upscaling.

## Phase 9: Debugging and profiling

- [ ] **Debug view menu.** Step count, tile Object counts, normals, motion vectors, material IDs and ray cone footprint in one ImGui menu.
- [ ] **Ray cones.** Track ray cone width in the march (for texture LOD and the footprint view).
- [ ] **VRAM tracking.** DXGI `QueryVideoMemoryInfo` in the overlay, plus engine-side totals for textures, the sun visibility grid and render targets against their budgets.
- [ ] **PIX markers.** Named events per pass (WinPixEventRuntime).
- [ ] **Benchmark mode.** Command-line flag that flies fixed camera paths through Hall and prints per-pass GPU times.

## Phase 10: Scene files

- [ ] **Serialization.** Save and load the flat Object array, SdfTrees (node arrays), materials and lights. Format to be decided (JSON for readability, binary later if needed).
- [ ] **Hall as a file.** The ported Hall saved and loaded back identically (test: round-trip equality on the CPU side).

## Later (not v1)

- [x] **Brick maps removed.** Baking, storage, the file cache, brick marching and the Bricks view are gone (the entries above are history): slower than evaluating the trees in the Hall. Without them, `exactBelow` went from every distance query, and the march shader shrank: west-hall march 0.78 to 0.54 ms at 1280x720 together with the 5 cm grid below. `--view` numbers after 5 moved down by one; `--skip 16` is unused.
- [x] **Sun visibility grid at 5 cm.** 494x87x494 R8G8, 46 MB (was 2.5 cm, 358 MB), 1.9 s bake.
- [x] **Tile depth.** `csTileDepth` cone-marches each tile (one thread per tile, up to 16 steps) between the tile and march passes; the tile's rays start at that depth and Objects wholly nearer are dropped from its list (list header: count, start depth, `kTileListHeader`). `--skip 256` turns it off. Hall, 1280x720 no upscaler: 0.031 ms for the pass, march 0.58 to 0.50 ms, frame 0.64 to 0.59 ms; with DLSS (853x480) frame 0.79 to 0.78 ms. Images match except thin silhouette edges (0.28% of pixels by more than 8/255), where grazing rays stop at slightly different points. A march/shade split (march writes the hit Object, a second pass shades) was tried and measured no faster, so the march still shades.
- [x] **Baked AO.** The sun visibility grid became R8G8 (358 MB): its second channel is the static Objects' distance, -2.5 cm to 20 cm, baked by `csBakeSunVisibility` (2.6 s with the sun). `ambientOcclusion` samples it at its three points and adds the movable Objects live; the bricks view and `--skip 128` measure every Object live. Hall, 1280x720, no upscaler: march 0.78 ms baked, 1.32 ms live, 0.75 ms without AO; baked and live images differ by at most 28/255, 0.01% of pixels by more than 8.
- [ ] Baked material-ID atlas, if `mapMaterial` shows up in profiles.
- [ ] Real ORM and normal texture sets, with ORM, normal (triplanar, whiteout blend) and emissive texture sampling. The material buffer has base color textures only.
- [ ] Stress scene with ~10k Objects (TLAS rebuild timing, tile culling scale).
- [ ] Uncapped frame rate as a stretch target.
