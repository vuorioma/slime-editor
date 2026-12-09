# Shader recompile speed: measurements and options

Measured 2026-12-09 with `ENGINE_SHADER_TIMING=1` on the release build (`build/release/bin/editor.exe`). No code was changed
for this note.

## Where the time goes

| Scene | `csMain` (Slang + DXC) | `csMain` pipeline creation | Other kernels |
|---|---|---|---|
| Editor default (one cube) | 0.6 s | 0.2 s | ≤ 0.15 s each |
| Hall (18 shapes), finite-difference normals (the default when run from the build) | **4.5 s** (3.7 s of it DXC) | 1.1 s | `csTileDepth` 1.1 s, `accel/bounds` 0.4 s |
| Hall, `--normals analytic` | **10.7 s** (10.1 s DXC) | 3.3 s | — |

- **The cost grows with the number of shapes in the scene, and nearly all of it is DXC.** The generated scene module
  (`src/core/SceneModule.cpp`) puts every shape into one `switch`. DXIL inlines everything, so each call site in
  `csMain` gets its own copy of every shape's code. Slang's own share is only about 0.3 s.
- **Editing one shape recompiles all of them**, because the shader cache key hashes every module together.
- **Compiler settings don't help.** On the dumped `csMain` HLSL, DXC took 4.0 / 3.5 / 3.7 s at `-O0` / `-O1` / `-O3`, and
  turning validation off (`-Vd`) saved nothing. The time is in the size of the code.
- Slang setup: a bare `slangc` run takes 0.2 s for an empty file and 1.1 s with `import sdf`. Loading the hall scene's
  modules into a session took about 1.5 s.

## What to change, in order of payoff

### 1. Stop recompiling shapes that didn't change

The only fix that keeps edits fast as scenes grow.

- **Recommended: a Slime interpreter for dev runs.** Turn the `.slime` file into bytecode and have a fixed interpreter
  kernel evaluate it, so a Slime edit is a buffer upload with no shader compile at all. Release runs keep generating
  Slang as now. Frames run slower, which is the trade we now want. Hand-written `.slang` shapes and custom `fn`s would
  still compile.
- **Alternative: compile the edited shape on its own.** Put the edited shape's objects in a small separate pipeline set,
  march both sets and keep the nearer hit. That is exact for what the camera sees, because objects already combine with
  a hard min. Shadows and AO need the result from both sets. Fold everything back into the full pipeline in the
  background once editing goes idle. Each edit then costs about what the one-cube scene does (~0.8 s).

### 2. Fewer copies of the shape code in each kernel

`csMain` inlines `mapDist` four times: the march (`slang/march/march.slang:400`), soft shadows (`:509`), AO (`:541`) and the
normal taps (`:458`). It also inlines `mapMaterial` once (`:1051`). Two ways to cut that:

- Merge the shadow, AO and normal-tap loops into one query loop with a phase variable, so the distance code is compiled
  once for all of them.
- Or split `csMain` in dev runs into `csMarch` and `csShade` (writing intermediate per-pixel results to buffers between
  them), so the halves compile on parallel threads.

The engine already does this for `objectsDistance` and the normal taps; it needs extending. Compile time scales with the
number of copies, so `csMain` should drop by roughly half.

### 3. Remove setup overhead from every rebuild

A quick fix in `src/ShaderCompiler.cpp`.

- `StartRebuild` (`:253`) creates a new Slang global session and loads the `sdf` library plus every shape file.
- `CompileEntries` (`:302–319`) then gives *each* entry, `csMain` included, another fresh session on its own thread, so
  the main session is never used to compile. The setup cost lands on the critical path twice.
- Fix: compile `csMain` on the main session, start loading the worker sessions in parallel with reflection, and reuse
  one global session.
- Estimated 2–3 s saved per edit on the hall scene (from the timings above; a live reload was not timed).

### 4. Keep finite-difference normals for dev runs

Already the default when run from the build; analytic normals take 2.4× as long to compile on the hall scene.

## Suggested order

Do #3 first (small, self-contained), then #2. #1 is the real fix but a bigger project.

## Reproducing

```
set ENGINE_SHADER_TIMING=1
build\release\bin\editor.exe examples\hall\hall.json --frames 2 --hidden
```

Timing mode skips the cache, compiles one kernel at a time, prints each stage, and writes each kernel's HLSL to the
working directory.

## Spike: each part as a DXR callable shader (2026-12-09)

`spike/CallableSpike.cpp` (target `callable_spike`, on branch `spike/callable-shaders`) splits a generated Slime module
into one module per part and compiles each part's distance and material code as its own callable shader. It then marches
one view of `street.slime` (32 parts, RTX 4070, 1280×720) two ways: with every part inlined into one compute kernel (the
engine's way), and with a ray generation shader that calls a part's callable for each evaluation. The march is simplified:
box culling, tetrahedral normals and plain lighting, with no shadows or AO.

| What | Time |
|---|---|
| One edited part, both callables, Slang session with `sdf` already loaded | **0.6 s** (distance alone 0.3 s) |
| Adding the recompiled part to the existing state object (`AddToStateObject`) | **0.02 s** |
| All 32 parts' callables, 12 threads, fresh sessions (an edit that touches every part) | 6.0–6.3 s |
| Creating the full state object (65 libraries) | 4.3–5.7 s |
| Ray generation shader (holds no shape code) | 0.09 s |
| Inline kernel for comparison: compile, all parts, two call sites | 17–21 s |
| GPU frame: inline vs callables | 205 ms vs 321 ms (**1.6×** slower) |

- Images match except 1,123 scattered single pixels (≤ 26/255), where rounding differs between inlined and separately
  compiled code.
- Emitting each part as its own module is required. One callable that calls `evalPart(6, …)` on the full generated
  module still takes 4.4 s, because Slang emits every part's code and DXC compiles all of it before removing the unused parts.
- Conclusion: an edit to one part should take well under 1 s plus Slime evaluation. An edit to every part takes about
  6 s on fresh sessions, and less if each worker thread keeps its session warm.
