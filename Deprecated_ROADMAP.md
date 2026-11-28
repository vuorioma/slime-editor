# Roadmap

Where the engine stands, what stands between it and shipping games or films, and the order to take that on.
Written 2026-11-28, after rigged objects landed. Numbers are from an RTX 4070 at 2560 x 1421 with DLSS
(1707 x 947 internal).

## Where it stands

About 10,000 lines of C++ and Slang, 108 tests. What works:

- **Shapes**: primitives, profiles, modifiers and smooth operations, built in C++ and compiled per scene into
  specialized Slang. Evaluated the same way on the CPU, with analytic gradients.
- **Rendering**: tiled sphere tracing over a GPU-built BVH, PBR materials, an HDR sky,
  sun and point lights with soft shadows, baked sun visibility and ambient occlusion, DLSS and FSR.
- **Characters**: a glTF skeleton and clips driving rigid SDF parts, with per-bone motion vectors.
- **Play**: static Jolt collision, a walking player with three camera modes, a per-frame update function.

| Scene | Objects / shapes | GPU frame | Cold shader compile |
|---|---|---|---|
| hall | 46 / 24 | 2.5 ms | not measured |
| courtyard | 51 / 26 | 6.1 ms | 23 s |
| city | 50 / 35 | not representative | 41 s |
| rig (two mannequins on a floor) | 4 / 3 | 4.5 ms | 5 s |

The compile is `csMain` of `march/march`; the other passes compile alongside it in parallel and finish first.
Measured against the commit before rigged objects, BoneTransform adds only 4 to 5% (see Phase 1, step 1).

It is a renderer with a demo harness around it. The renderer is in good shape. The parts a game or a film
needs on top of it are mostly not started.

## What the technique costs

These follow from the design, not from missing work. Each needs a decision.

1. **Every shape is shader code.** Changing one shape recompiles the march shader for the whole scene: 23 to
   41 s at 26 to 35 shapes, and it grows with the number of distinct shapes. Fast iteration is the reason to
   use SDFs, and this is the step that makes it slow. The same design fixes the shapes when the program
   starts, so nothing can be built, cut or spawned with a new shape at run time.
2. **Cost follows shape complexity under each pixel.** Two 22-part mannequins cost 3.1 ms of marching; the
   whole furnished hall costs 0.8 ms. A posed union gets no culling, so every step evaluates all 22 parts.
   A crowd of ten would not fit the frame budget today.
3. **Scenes are small.** The examples hold about 50 Objects. Tile lists, the shadow ray lists and the single
   switch over shapes are sized for that. Hundreds of distinct shapes or thousands of Objects need a different
   representation for the far and the static part of the world.
4. **Smooth unions do not know anatomy.** A hand near a hip blends into it. Rigid parts joined by a blend
   look right for mannequins, robots and toys; they will not pass for skin or cloth.
   NOTE: This may not look conventionally real but we are not aiming for realism here. A mix of unions and smooth unions should achieve the desired look.
5. **No triangles means no ecosystem.** No imported models, no standard character pipeline, no off-the-shelf
   art. Every asset is authored for this engine, and today that means in C++.
   NOTE: We are using LLMs to generate SDF's and at a later time implement a mesh to sdf converter.
6. **Lighting is direct light plus sky.** No bounce light, no reflections of the scene (only of the sky), no
   glass or water, no light from emissive surfaces. The sun is baked: it cannot move, and each scene's bake
   is a 450 MB file.
   NOTE: Correct, for performance reasons we should limit secondary rays.

## Phase 1: iteration speed

The engine's main promise, and its weakest point today. Nothing else is worth building before a shape edit
shows up in seconds. The steps are in order; step 4 depends on what step 3 achieves.

1. **Measure.** Done 2026-11-28. Set `ENGINE_SHADER_TIMING=1` to repeat it: compiles skip the cache, run
   one at a time and print each stage. Cold `csMain`, in seconds:

   | Scene | Shapes | Slang | DXC | Pipeline | Before rigged objects |
   |---|---|---|---|---|---|
   | hello | 6 | 0.10 | 0.79 | 0.02 | |
   | rig | 3 (one is 22 parts) | 0.11 | 4.78 | 0.02 | |
   | courtyard | 26 | 0.28 | 23.60 | 0.02 | 22.71 total |
   | city | 35 | 0.33 | 41.42 | 0.02 | 40.22 total |

   - **DXC is the whole cost**: 99% of it. Slang (loading, linking, specialization, HLSL) is under 0.4 s and
     the driver's pipeline creation is 0.02 s.
   - **There was no BoneTransform regression.** The commit before rigged objects compiles courtyard and city
     4 to 5% faster, no more. The rig scene is slow because its one shape is 22 parts, not because of a
     specialization blow-up.
   - **The cost is the scene code times its call sites.** A compute shader cannot call functions in DXIL, so
     DXC inlines the whole switch over shapes everywhere it is reached. With each scene function stubbed out
     of the courtyard's HLSL in turn, DXC saves 16 s without `mapDist` (reached from seven sites through
     `objectsDistance`), 7 s without `mapMaterial` and 5 s without `mapGradient`, out of 25.5 s. The three
     bodies are the same size.
   - **Unoptimized is slower, not faster**: DXC at `-O0` takes 130 s on the courtyard, five times as long.
   - What this means for step 3: compile time scales with call sites as much as with shapes. Reaching the
     scene from one site (or one per kind of evaluation) cuts it before any per-shape compile.
   - **Per-shape compile and link does not work with DXC.** The courtyard's three scene functions compiled
     alone as a `lib_6_6` library take 58 s, more than the whole `csMain`, because nothing specializes them
     for their call sites. Linking the library into `csMain` takes 0.24 s, but only with validation off: it
     leaves vector instructions DXIL does not allow, and the linker does not optimize across the call sites.
2. **Scenes as data, with live parameters.** A scene file that the running program watches and reloads, so
   an edit does not need a C++ build and a restart. Keep the C++ builders as one way to produce it.
   - Shapes are S-expressions over a fixed set of functions (primitives, modifiers, operations, material
     slot assignment), integers, floating point numbers and named parameters. No commas and no arrays;
     vectors are written as separate numbers:
     `(union (mat 0 (sphere $radius)) (translate 0 1 0 (mat 1 (sphere $radius))) (repeat 3 $time 0 0 (mat 2 (box 2 3 4))))`
   - A literal compiles to a constant. A `$name` is read from a buffer and bound on the CPU side, so tuning
     it needs no compile. Buffer reads cost performance (no constant folding), so the author chooses per
     value which ones are live.
   - Named definitions, so a shape is written once and reused.
   - Errors report line and column, and a failed reload keeps the last good scene. The files will often be
     written by an LLM.
   - An Object under edit is flagged dynamic, which already skips the AO and sun bake, so an edit never
     shows stale baked light.
   - A simple encoder and decoder in C++.
3. **Compile less.** Compile per shape and link, if Slang and DXIL allow it; otherwise split the scene module
   so one edit does not rebuild every shape for every call site. Guided by step 1.
4. **Dynamic shapes, only if step 3 falls short.** A node-buffer evaluator in the shader, slower than
   compiled code, used for a shape from the moment it changes until its compiled version is ready. It is a
   third evaluator to keep in agreement with the compiled and the CPU one, so it is not built if a
   per-shape compile gets under 2 s. It comes back when a game needs shapes created at run time.

Independent of the order: **a cache that stays small.** The cache directory is 4.8 GB after a few days, with
no eviction.

Done when, in a courtyard-sized scene: a parameter edit shows on the next frame, and a structural edit to
one shape shows in under 2 s.

## Phase 2: characters

- **Culling inside a rigged shape**: a bound per bone part, moved with the bone, so a step evaluates the few
  parts near it. This is the difference between two characters and twenty.
- **Animation**: blending between clips, looping and events, root motion, a small state machine, two-bone
  IK for feet and hands, look-at.

## Phase 3: light and image

The look is the reason to be here, and SDFs make these cheaper than they are with triangles.

- Traced reflections of the scene, at least for smooth surfaces.
- One bounce of diffuse light: cone-traced through a distance volume, or probes baked like the sun visibility.
- Light from emissive surfaces.
- Transparency and refraction: glass, water, and a volumetric pass for fog shafts and smoke.
- Subsurface approximation from the distance field (thickness is nearly free).
- Post: bloom, depth of field, motion blur, a proper tonemap and grade (the ACES fit is marked as a
  placeholder), auto exposure.
- Particles and decals, which have no obvious SDF form and need a design of their own.

## Phase 4: scale

Only if the games chosen need it.

- A baked distance representation (sparse bricks or clipmaps) for static and far geometry, marched at a
  cost that does not depend on how the shapes were built. Analytic shapes stay for near and moving things.
- Streaming of scene regions.
- Instancing with per-instance parameters.

## Phase 5: authoring

- An basic editor: place, transform and tune shapes with gizmos, on top of Phase 1's live reload.
- A shape library that grows: the `content/` folder is the seed.
- A way in for outside art: mesh to SDF conversion for props, however lossy.
- For film: a timeline for cameras, clips and parameters; an offline mode that renders each frame with more
  steps and samples; image sequence and video export (`--capture` is the start of it).

## Phase 6: the rest of a game

- Audio.
- Gamepad input and rebindable controls.
- In-game UI beyond Dear ImGui.
- Save and load.
- A gameplay layer: entities with behavior, or a scripting language.
- Packaging: precompiled shaders and bakes shipped with the game, so players never wait for a compile.
- A minimum spec. Everything is tuned on one RTX 4070 with DLSS; nothing is known about weaker or
  non-NVIDIA hardware. Vulkan or other platforms only when a game needs them.

## Engineering, alongside every phase

- Image regression tests: render fixed views and compare, since the tests cover the CPU and compilation but
  not what the picture looks like.
- A performance test per example with a budget, run on every change.
- A remote and CI. The repository has no remote and seven commits.
- Guard the Slang dependency: one nested type cost 8 GB until it was written through aliases. Keep a test
  that times module loading for a deep shape, and pin the Slang version.
- Clear out stray files (`Player.cs`, `rainforest.txt`, images in the root).

## Order

Phase 1 first, without exception. Then pick one small game or one short film and let it choose between
Phases 2 to 4; building all of them before having a project would be engine work for its own sake. Phase 5
waits until a project hits the limit. Phases 6 and 7 follow the project's needs.
