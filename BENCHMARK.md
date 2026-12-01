# Benchmark: lookdev

Measured 2026-11-30 on the `lookdev` example (`examples/lookdev`), release build.

- Machine: AMD Ryzen 5 5600X (6 cores, 12 threads), 48 GB RAM, NVIDIA GeForce RTX 4070.
- Scene: 638 Objects in 721 entries, 32 shapes, 194 materials, 52 textures, 13 point lights, 62 moving Objects
  (16 orbiting balls, 4 mirror panels, lift, doors, turntable and car, cradle, 24 floating primitives) and 4 rigged
  knights.
- Frames: 2560 x 1421 window, DLSS Performance (rendering 1280 x 711), no vsync, no frame cap, 300 frames per
  setting, smoothed GPU timings from the engine's profiler (`--frames`).

## 1. Compilation time

### Cold start

The same `--precompile --size 640x480` run that the build's `lookdev_precompile` target does, with lookdev's cached
shaders and bake moved aside first:

| Step | Time |
|---|---|
| Whole run, start to exit | **246.6 s** |
| `march/march:csMain` | 157.8 s |
| `march/march:csTransmit` | 144.2 s |
| `march/march:csReflect` | 73.8 s |
| `march/march:csBakeSunVisibility` | 21.1 s |
| `march/march:csTileDepth` | 4.8 s |
| `accel/*`, `post/*` (8 kernels) | < 0.6 s each |
| Sun and point light visibility bake (1439 x 127 x 1439 voxels) | 13.1 s |

The kernels compile on parallel threads, so `csMain` sets the critical path. The other ~75 s of the run were not
broken down; they include scene setup and writing the 1.78 GB bake to the cache.

A warm start (everything cached) takes **6.0 s** to the second frame, against 2.4 s for `hello`.

### Where the time goes

A second cold compile with `ENGINE_SHADER_TIMING=1` compiles one kernel after another and splits each one's time:

| Kernel | Slang | DXC | HLSL size | Lines after inlining¹ |
|---|---|---|---|---|
| csMain | 1.56 s | **94.37 s** | 1.02 MB | 1,023,493 |
| csTransmit | 1.61 s | **82.16 s** | 1.02 MB | 1,023,285 |
| csReflect | 1.82 s | **50.70 s** | 1.01 MB | 631,546 |
| csBakeSunVisibility | 0.62 s | 11.05 s | 0.26 MB | 203,987 |
| csTileDepth | 0.78 s | 1.92 s | 0.22 MB | 49,807 |

¹ Counted from the emitted HLSL by expanding every call into its callee's body, which is what DXC does, since
HLSL has no real calls.

- **DXC takes 97–98% of the time.** Slang's own part (load, link, HLSL emission) is under 2 s per kernel. Shape
  modules load in 0.01–0.5 s, and creating pipeline state objects takes ≤ 0.1 s. Neither is worth optimizing.
- **DXC's time scales with the inlined size**, at about 90 s per million lines: csMain 96 s for 1.02 M, csReflect
  52 s for 0.63 M, the bake kernel 11.7 s for 0.20 M.
- **What csMain inlines:** `mapDist` 7 times (49k lines each), `mapGradient` 2 times (292k lines each) and
  `mapMaterial` once (83k lines). The two `mapGradient` copies, the forward-differentiated copy of every shape, are
  57% of the kernel. The 7 `mapDist` copies are 34%.
- **By shape**, the largest are the walking knight, the sports car, the knight and the gallery's stations. Small
  library props each add under 1%.
- Running the kernels in parallel slows each down: csMain took 158 s next to the others and 96 s alone.

### Recommendation

The cost comes from how many times the scene's switch is pasted into each kernel, not from Slang or from the shapes
as such. In order of payoff:

1. **One `mapGradient` call site per kernel.** `previousShapePoint` (`slang/march/march.slang`, Params motion
   estimate) is the second copy. Feeding its gradient through the same call site as `objectNormal`, or using the
   tetrahedral `mapDist` taps there, removes ~292k lines (~29%) from csMain and csTransmit.
2. **Pick the normal mode at compile time**, not per pass. Both the differentiated gradient and the tetrahedral taps
   are compiled into every kernel today. Compiling only tetrahedral would remove `mapGradient` entirely (~57%);
   compiling only analytic removes the extra `mapDist` taps. This changes the picture, so it's a design decision.
3. **Fewer `mapDist` call sites**: 7 in csMain, 4 in the bake kernel. They come through `objectDistance`, the
   tetrahedral taps and `previousShapePoint`'s two calls (two poses, which could be one loop).

Estimate, assuming the measured ~90 s per million lines holds: 1 + 3 would bring csMain from ~1.0 M lines to about
0.3–0.4 M (~30 s), and 1 + 2 + 3 to about 0.15–0.2 M (~15–20 s). The cold start would then be set by the
remaining ~75 s that this run didn't break down. That part should be measured next, starting with the 1.78 GB bake
write (see 2).

### After the changes

All three were done the same day:

- The normal mode is picked at compile time (`NORMALS_TETRAHEDRAL`). A dev run (from the build folder, including
  `lookdev_precompile`) compiles tetrahedral normals; a release run (a package, or `--release`) compiles analytic ones.
  `--normals` overrides either. The generated `mapGradient` stays in the scene module in both, so Slang still reports a
  shape that is not `[Differentiable]` when it loads the module, in a dev run too.
- A hit's normal and its motion estimate take both frames' gradients from one call in a loop (`objectNormal`);
  `mapGradient` returns the distance as well, so the estimate needs no `mapDist` of its own.
- The sun's and the point lights' live shadows go through one `softShadow` call, in one loop. In the bake kernel, the
  distance at the voxel, the normal's taps and the steps out of the surface share one `objectsDistance` call.

That leaves csMain with 4 copies of the scene's distance code in a dev run (march, shadows, AO, normal), and 3 plus
`mapGradient` in a release run, against 7 plus 2 before. The bake kernel has 2, against 4.

Cold compile of `lookdev`, kernels in parallel as `lookdev_precompile` runs them, with the bake read from the cache
(so the whole run leaves out the 13.1 s bake and the 1.78 GB write that the 246.6 s above includes):

| Kernel | Before | Dev (tetrahedral) | Release (analytic) |
|---|---|---|---|
| csMain | 157.8 s | **30.9 s** | 64.3 s |
| csTransmit | 144.2 s | 31.2 s | 61.8 s |
| csReflect | 73.8 s | 30.5 s | 62.3 s |
| csBakeSunVisibility | 21.1 s | 8.6 s | 10.3 s |
| csTileDepth | 4.8 s | 4.4 s | 5.5 s |
| Whole run | 246.6 s | ~40 s | ~73 s |

One kernel after another (`ENGINE_SHADER_TIMING=1`), DXC takes 22.2 s for csMain in a dev run and 43.5 s in a release
run, against 94.4 s before. The release run's HLSL is still 1.02 MB: Slang emits each function once, so the size
follows the shapes' code (mostly the differentiated copy), not the call sites, which is what DXC's time follows.

Creating the march kernels' pipeline states took 11–19 s each in these runs, against ≤ 0.1 s before. That is probably
the driver compiling DXIL it has not seen, which its own cache hid in the first measurement; not looked into.

Frame times in GPU ms, as in section 2 (everything on):

| View | Before | Release (analytic) | Dev (tetrahedral) |
|---|---|---|---|
| 1 Overview: frame / reflections | 7.17 / 3.92 | 7.31 / 4.02 | 7.44 / 4.13 |
| 6 Pool: frame / reflections | 27.28 / 22.90 | **20.49 / 16.65** | 22.91 / 18.89 |
| `hello`: frame / march | 2.70 / 0.60 | 2.54 / 0.60 | 2.52 / 0.60 |

View 6 got 6.8 ms faster in a release run, most of it in csReflect, likely from the one shadow call (shorter code
for the reflected hits' shading); not profiled. Tetrahedral normals cost up to 2.4 ms more where the mirrors take
a normal per reflected hit. The captures look the same in both modes.

## 2. Scene performance

Seven views, the ones the example's keys 1–7 jump to, each with everything on, mirror reflections off
(`--skip 2048`) and transparency drawn opaque (`--skip 1024`). GPU milliseconds:

| View | Frame | March | of which Reflections | of which Transparency | Frame, no reflections | Frame, no transparency |
|---|---|---|---|---|---|---|
| 1 Overview | 7.17 | 5.04 | 3.92 | 0.15 | 3.29 | 6.45 |
| 2 Material chart | 7.94 | 5.82 | 5.01 | 0.05 | 3.00 | 5.59 |
| 3 Glass gallery | 4.55 | 2.45 | 1.35 | 0.42 | 3.30 | 3.97 |
| 4 Mirror hall | **18.39** | 16.28 | **14.30** | 0.13 | 5.64 | 17.83 |
| 5 Textures and props | 5.12 | 3.00 | 1.16 | 0.21 | 4.21 | 4.86 |
| 6 Centerpiece over the pool | **27.28** | 24.93 | **22.90** | 0.14 | 4.17 | 17.71 |
| 7 Primitive ring² | 5.52 | 3.39 | 2.86 | 0.07 | 2.72 | — |
| `hello`, for reference | 2.70 | 0.60 | 0.23 | 0.04 | — | — |

² Re-measured after fixing the view's camera, which looked away from the rings (`examples/lookdev/main.cpp`).

- **Mirror reflections are most of the cost wherever mirrors fill the screen.** They take 14.3 ms of the mirror
  hall's 18.4 ms and 22.9 ms of the pool view's 27.3 ms. With them off, no view goes over 5.7 ms.
- Transparency is cheap: at most 0.42 ms (the glass gallery).
- Reflections cost less with transparency off: 22.9 → 13.9 ms in view 6, 5.0 → 2.7 ms in view 2. So the reflected
  rays do extra work when what they hit or pass is transparent. This wasn't investigated further.
- DLSS takes a steady 1.6–1.9 ms, 60% of a frame without mirrors.
- The scene's size doesn't show: bounds, dynamic BVH, tiles and tile depth add up to 0.25–0.45 ms with 62 moving
  Objects.
- The sun and point light bake is **1.78 GB** on disk and in VRAM (1439 x 127 x 1439 voxels, 7 bytes each). The
  512 MB budget in `SunVisibilityGridWithin` covers only the 2-byte sun channel. The point-light channel (1 byte)
  and tint channel (4 bytes) come on top of it uncounted.

### Recommendation

1. **Profile inside `csReflect` before changing it**: traversal (one bounce through the BVH, `kSourceAll`) against
   shading of the reflected hit (shadows, AO, lights). The 14–23 ms in views 4 and 6 is worth a dedicated pass of
   work. Likely levers, once that's known:
   - shade reflected hits cheaply: baked sun, AO and lights only, no live soft shadows;
   - trace reflections at half resolution and upsample;
   - give reflection rays the same cone/tile acceleration that primary rays get.
2. **Find out why transparency makes reflections dearer** (point 3 above). It looks like reflected rays enter
   transparent Objects and do the transmit work as well.
3. **Count the point-light and tint channels in the bake budget**, or cap the total. As it stands, a scene with glass
   and point lights takes 3.5× the intended memory, and a larger scene could run out of VRAM.

### After the changes

- **Tried and dropped: shading reflected hits from the bakes alone**, with no shadow ray and no distance taken for
  the sun, the point lights or the ambient occlusion. It saved too little for what it cost (below): moving Objects
  lost their shadows and occlusion in what a mirror shows, and mirrors are used sparingly. Not profiled first.
- **Done: the bake budget counts every channel** (`SunVisibilityBytesPerVoxel`): 512 MB for the sun, AO, point
  light and tint channels together. `lookdev`'s bake is now 891 x 80 x 891 voxels of about 8 cm (5 cm before): 429 MB
  on the GPU read from the cache and 512 MB while baking (the bake's textures allow writes), against 1.78 GB. Its
  baked shadows are that much coarser. It bakes in 4.9 s in a precompile run, against 13.1 s.

What the dropped shading measured, reflections in GPU ms with analytic normals. Same build and bake, the two shadings
run one after the other, twice over. The live runs varied by up to 3.6 ms between repeats; another program was using
the GPU during some of them:

| View | Live shading | Bakes only |
|---|---|---|
| 4 Mirror hall | 18.36, 14.80 | 13.63, 13.74 |
| 6 Centerpiece over the pool | 19.85, 17.24 | 16.44, 15.88 |

So shading the reflected hits was about 1–1.5 ms of the 14–20 ms against the less noisy live runs. The captures showed
no visible difference. Most of csReflect's cost is marching the reflected ray through the BVHs, which is where a saving
would have to come from: half-resolution reflections, or cone/tile acceleration for reflection rays.

## 3. Visual correctness

Captures of every view and setting were looked at by eye, plus one extra close-up of the knight in the glass case
with each bake turned off in turn (`--skip 0,32,128,160,512,1024`).

### Bugs

1. **An Object inside solid glass is unlit.** The knight in its glass case (south area) renders as a black
   silhouette. Tracing the sun live (`--skip 32`) lights it correctly, so the **baked sun visibility** is the
   cause. The case is a solid glass box with the knight inside its volume. Live shadow rays pass transparent Objects
   by, but the bake seems to count a point inside a transparent Object as fully shadowed instead of tinting it.
   Live AO (`--skip 128`) doesn't fix it; live point lights (`--skip 512`) partly do. The dark patches under the
   clear glass pieces on their plinths (east area) are probably the same cause; that wasn't verified.
2. **Scene reflections stop abruptly above roughness 0.** In the material chart, roughness 0 shows the floor, the
   checkered wall and the neighboring spheres. At 0.05 the same metal shows only the sky. Its lower half reflects
   bright clouds where the dark steps and floor should be, because nothing occludes the sky reflection (no specular
   occlusion). Roughness 0 vs 0.05 reads as two different materials.
3. **Turning transparency off (`--skip 1024`) draws glass black**, not as an opaque surface of its base color. The
   diffuse share is probably still scaled by (1 − transmission). This only affects the debug setting.

### Worth checking (observed, cause not looked into)

4. Roughness 0.05, 0.15 and 0.3 look about equally sharp on every metal row. Blur appears only from 0.5. The
   roughness-to-prefiltered-sky mapping may be too sharp at low roughness.
5. The milky cylinders with transmission 0.25 and 0.5 look the same, both nearly opaque; only 0.75 shows the
   background through.

### Correct, as designed

- Tinted shadows: the jellies cast red, green and amber shadows, and the stained panes tint what is behind them.
- Thickness absorption: the blue spheres and slabs go from dark at 5 cm to faint at 3 m.
- Mirrors: the black mirror pool, the chrome ball and the gold and copper rings reflect the whole scene, including
  moving balls, panels and the playing knights.
- Textures and emissive materials look right, including all 29 swatches, the car, the props and the neon.
- Known limitations show as expected:
  - No refraction: clear glass shows only its Fresnel edges.
  - One transparent layer: overlapping stained panes show one tint.
  - One reflection bounce: mirrors seen in the hall's mirrors show the sky.
  - Moving glass (the lift, the doors) casts no shadow.

### Recommendation

1. **Fix bug 1 first**, since a glass case or aquarium around an object is common in a real scene. The bake should
   treat transparent Objects the way live shadow rays do: leave them out of the opaque sun and AO channels, and let
   them contribute only through the tint channel. That includes points inside their volume.
2. **Add specular occlusion** for rough reflections: darken the sky reflection by the baked AO or sun visibility at
   the point. That removes the lit-from-below look on rough metals and makes the step from roughness 0 to 0.05 much
   smaller. A further option is to let scene reflections reach slightly rough materials (e.g. ≤ 0.1, blurred) and
   fade into the sky reflection.
3. Look into 4 and 5 with the chart and the milky cylinders. Both are visible from view 2 and view 3 without any
   other setup.

### After the changes

- **Bug 1, fixed.** The bake took every static Object's distance, glass included, so a voxel inside the glass case
  counted as inside a solid: no sun, no point light, full occlusion. Live ambient occlusion did the same. The bake's
  distances and live AO now leave transparent Objects out, as live shadow rays do (with `--skip 1024` live AO counts
  them, as the glass is then opaque). Their shadows still come through the tint channel. The knight in the case is lit
  through the glass, and the dark patches under the clear glass pieces are gone: they had the same cause. The bake
  version went to 7, so older bakes are made again.
- **Bug 2, as designed.** Roughness 0 is a true mirror; anything rougher reflects only the sky.
- **Bug 3, fixed.** A transparent material is uploaded with its base color scaled by (1 − transmission), which is
  black for clear glass. With `--skip 1024` the shading now adds the transmitted share back to the base color, so
  glass is drawn as a solid of its base color. It casts no baked shadow then, as the bake does not depend on debug
  settings.
- **4, fixed.** The sky reflection picked its mip linearly in roughness, so up to about 0.3 it stayed near the sharpest
  mip. It now picks the mip whose texels are as wide as the GGX lobe (about 2.6 alpha radians at half height, alpha =
  roughness squared). On the chart, 0.05 stays sharp and each step after it is blurrier. This changes the look of every
  rough surface in every scene: from about 0.15 up they reflect a blurrier sky than before.
- **5, not a rendering bug.** Transmission is light passing straight through: a milky cylinder shows that share of what
  is behind it, and reflects the rest diffusely from its front. In the gallery the sun is behind the cylinders, so
  their fronts are in shade and all three read as glass of a little different contrast. Real milky glass looks white
  because it scatters the light coming through it (glTF's `KHR_materials_diffuse_transmission`), which the engine does
  not model. Seen from view 3, the two nearer cylinders are also behind a tinted slab, and only one transparent layer
  is drawn, so they do not show at all from there.

## Reproducing

```
rem Cold compile split (compiles every kernel again, one after another; writes the HLSL to the working directory)
set ENGINE_SHADER_TIMING=1
build\release\bin\lookdev.exe --precompile --size 640x480

rem One view, all three settings (views: see the camera arguments below)
build\release\bin\lookdev.exe --frames 300 --no-vsync --max-fps 0 --mute --skip 0,2048,1024 --camera 0,9,22,0,-21.12 --capture <new folder>
```

Camera arguments (`x,y,z,yaw,pitch`) of the views: 1 `0,9,22,0,-21.12`; 2 `0,4,-6.5,0,-9.87`; 3
`11,2.2,0,-90,-7.25`; 4 `-12.5,1.7,0,90,-0.74`; 5 `0,4,6.5,-180,-13.34`; 6 `3,1,3,45,8.05`; 7 `22,5,22,-135,-13.26`.
