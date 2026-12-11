# Named material slots

Plan, 2026-12-11. Shapes say *where* a surface is painted; materials say *what* it is. A shape paints named slots, a
material is a file of its own, compiled on its own, and the scene binds slots to materials, by default by name.

## Goals

- A library shape can be placed with any materials, and a library material used by any shape.
- A material compiles once per scene, not once per shape that uses it. A shape edit never recompiles materials, a
  material edit never recompiles shapes.
- A shape previews alone in color, with no setup: a slot named `:wood` finds `wood`.
- The agent's workflow stays one rule: shape files hold geometry and slot names, material files hold materials.

## The language

**Shapes paint slots.** `paint` takes a keyword, the slot's name:

```clojure
; barrel.slime
(defn barrel [(rust 0.2) (seed 0)]
  (translate :offset [0 0.45 0]
    (paint :wood (smooth-intersect ...))
    (paint :rusty-iron/hoops (torus ...))
    (paint :rusty-iron/lid (cylinder ...))))
```

- `(paint :slot ...)` and `(paint :region r :slot ...)`. A dictionary in `paint` is an error that says to name a slot
  and put the material in a material file.
- **Variants**: `:material/variant`. The part before the slash is the material the slot finds by default; the part
  after only tells slots apart. `:rusty-iron/hoops` and `:rusty-iron/lid` both find `rusty_iron`, and the scene can
  bind each to its own material or give each its own values. A slot is named in full everywhere: `rusty-iron/lid` in
  Properties, scene JSON and C++.
- `(pick i :red :green :blue)` picks a slot by a parameter, as `pick` picks materials today.
- Slot 0, `default`, stays: a leaf inside no `paint`.
- Smooth unions keep blending between slots as now (`MaterialSet`); shading resolves both slots.

**A material file is one material.** Like a shape file, its main `defn` is named after the file (`MainName`:
`rusty_iron.slime` → `rusty-iron`), and that function is the material; other `def`s and `defn`s in it are helpers.

```clojure
; content/materials/rusty_iron.slime
(def iron {:color [0.25 0.24 0.23] :roughness 0.5 :metallic 1})
(def rust-color {:color [0.35 0.15 0.06] :roughness 0.9})

(defn rusty-iron [(rust 0.2) (seed 0)]
  "Iron with rust in the cavities, more of it as rust grows."
  (mix :factor (* rust (cavity :radius 0.02)) iron rust-color))
```

- The main `defn` gives a dictionary. Its parameters are the material's Params: numbers, vectors, bools, with
  defaults, as a shape's. A constant material is `(defn iron [] {...})`.
- The surface built-ins (`cavity`, `edge`, `noise`, `blur`, `grow`, `texture`, `mix`, `remap`) and `:height` work as
  today. Textures resolve relative to the material file.
- Importing a material file (with the `import` plan) gives its main `defn`, as importing a shape file gives its shape:
  `rusty_iron.slime` can build on `iron.slime` with `(import iron)` and `(merge (iron) {...})`.

**Finding a material by name.** A material is named by its file's stem, `"rusty_iron"` (`-` and `_` alike, as
`MainName`). The editor finds a slot's default by the slot's name without its variant, first match wins:

1. the shape's folder's `materials/` (a library object's bespoke ones: `content/objects/barrel/shapes/materials/`),
2. the scene's folder's `materials/`,
3. `content/materials/`, folders inside it included (`content/materials/metals/rusty_iron.slime`), for organizing;
   stems must be unique there, which a test checks.

**A guessed color.** A slot whose name finds no material gets a constant one guessed from its material name: a color
word in it (`:red-paint`, `:dark-green`) gives that color, anything else a muted color from a hash of the name, so it
is stable from run to run and two slots tell apart. Variants of one guessed name share its color. `--preview`, `--info`
and the Properties window say which slots are guessed, so the agent knows to write or bind them.

**Material values are set at scene level, per slot.** The shape names slots; it never gives a material values. An
Object's values for a material go by slot, and a material's Param no one sets keeps the material file's default:

```json
"params": {"rust": 0.4},
"materials": {
  "rusty-iron/hoops": {"material": "rusty_iron", "params": {"rust": 0.8}},
  "rusty-iron/lid": {"material": "brass"}
}
```

**Shape Params reach materials by name.** An Object's value for a shape Param also sets every bound material's Param
of that name, unless the slot sets it itself. `{"rust": 0.4}` above rusts the barrel's geometry and its lid's iron
alike, and the hoops' own `0.8` wins over it; this is what the lookdev crates and barrels do today with one `wear`.
So a value resolves: the slot's own, else the Object's Param of that name, else the material's default.

A library object's variant values (hoops rustier than the lid) live where the object is placed: its C++ builder for
the library, the scene JSON otherwise. If many objects turn out to need such values baked in, `paint` can take
arguments later, `(paint :rusty-iron/hoops :rust (* 2 rust) ...)`, without breaking this.

## The engine

**Material callables** (the big change). Today a procedural material's code is in every part callable that paints it
(`SlangShape::SurfaceFunctions`, `kCallSurface` in `src/ShapeCalls.cpp`), reading the shape's `Params`.

- Slime compiles a material file to a module: a struct with `Params`, `surface(SurfaceInput, Params) -> SurfaceValues`
  and `height`. The code now in `SlangShape::Define` moves to a new `slime/src/slime/Material.cpp` (`Code`/`Expr`
  shared with `SlangShape`). A material whose dictionary is all constants compiles to data, no module.
- `ShapeCalls` makes a unit per procedural material, hashed and cached like parts (`CallableSource` with only the
  `kCallSurface` kind). Part callables lose `kCallSurface` and the material code: smaller, and a shape edit leaves
  materials compiled.
- `GpuMaterial` gains the material's callable index. `materialSurface` (`slang/march/march.slang`) calls
  `mapSurface(m.callable, ...)` instead of the Object's part callable.

**Values.** An Object's values buffer holds the shape's Params, then a block per slot bound to a procedural material,
with that material's Params resolved as above (slot, Object, default). Per Object and slot the GPU keeps the material
ID (as now) and the offset of the slot's block; the material callable loads its Params from there
(`GenerateLoadParams` with an offset, `Pose.paramsOffset` + slot offset). Two slots bound to one material share its
callable and differ only in their blocks. Value edits still never compile.

What an edit costs:

| Edit | Compiles |
|---|---|
| A material's value on an Object or slot; a shape Param | nothing |
| A material file's code | that material's callable alone; reverting it hits the disk cache |
| A material file of constants only | nothing: data in `GpuMaterial` |
| A shape's geometry | its changed parts; no material |
| Binding a slot to another material | nothing, or that material once if no Object used it yet |

**Scene** (`src/core/Scene.{h,cpp}`):

- `Scene::MaterialId(name, near)` finds the material file by the lookup above (`near` the shape's folder), compiles it
  once, and returns the ID; one Material per file however many Objects use it. A name with no file gives the guessed
  color's Material, one per name. Replaces `DefinedMaterialId`'s `path|slot` keys and `m_definedByValue`.
- `Material` gains `params` (layout and defaults), its file, and whether it is guessed; `code` stays as the identity for
  caching.
- `MaterialNames` values may be names or IDs: `{{"wood", "oak"}, {"rusty-iron/lid", brass}}`. Slots left out are
  found by their name without the variant. Naming a slot the shape lacks stays an error.
- `Object::slotParams`, by full slot name: the per-slot values, as `params` for the shape. Setting a name the bound
  material lacks is an error, as for shape Params, except when the material was swapped: then the Properties window
  shows it greyed out and `--info` lists it, rather than failing the load.
- `ReloadFiles` and the editor's watcher also watch the bound material files and the `materials/` folders: a new file
  that a guessed slot's name now finds binds it; a material file edit recompiles only that material.

**Scene JSON** (`editor/SceneFile.cpp`): per Object, `"materials"` by full slot name, each with `"material"` (only when
bound to other than its own name) and `"params"` (only those it sets), as above. Version 2; a v1 file has none, so it
loads unchanged.

**glTF export** (`editor/Export.cpp`): follows the Object's bound IDs; check that procedural materials still bake through
the new callables, and that guessed ones export as their color.

## The editor

- Properties: a row per slot, variants of one material grouped, its material in a combo listing the material files
  found (shape folder, scene, library) with guessed ones marked, and under it the slot's material Params: each showing
  whether it is the slot's own, from the Object's Param of that name, or the default. "Duplicate as variant" on a slot
  is not needed: variants are made in the shape file.
- Code window: opens a slot's material file; on a guessed slot, offers to create `materials/<slot>.slime` in the scene.
- `--info` lists each Object's slots, what each found, and which are guessed, for agents.

## Migration

- A one-off tool (`slime.exe --migrate x.slime`): writes each material `def` a shape paints with to
  `materials/<def>.slime` beside it as a main `defn`, turns `(paint wood ...)` into `(paint :wood ...)`, and turns the
  shape Params a material reads into that material's Params (same names, so Objects' values keep working through
  sharing by name). A `materials/` file already there with other contents means two shapes in one folder disagree about
  `wood`: the tool names the file and slot after the shape (`crate_wood.slime`, `:crate-wood`). Two `def`s that differ
  only in values a Param could carry (`(merge oak {:rust 0.8})`) become one material with that Param and two variant
  slots, their values written to the C++ builder or scene JSON. Inline material expressions in `paint`,
  `(paint (mix ...) ...)`, get a generated name and a note to rename.
- Run it over `content/objects/`, `examples/`; `content/_objects/` later, by the same tool.
- C++ builders lose their `AddMaterial` copies: `Object("Barrel", LoadShape("barrel"))`. `Barrel(scene, tint)` style
  arguments become material Params.
- Start `content/materials/` from the migrated objects: the common ones (`wood`, `iron`, `steel`, `brass`, `glass`,
  `concrete`...) promoted out of objects' folders and deduplicated into one with Params, so bare slot names find good
  defaults.

## Docs and tests

- `Docs.cpp`: Part 5 rewritten (slots and variants, material files, finding by name, guessed colors, values per slot
  and by name), `paint`'s
  entry, the examples; regenerate `SKILL.md`/`slime.html`. A generated list of `content/materials/` with each main
  `defn`'s docstring, so the agent knows which slot names find a material. `content/GUIDELINE.md`, `README.md` Concepts,
  `editor/README.md`.
- `slime_tests`: `paint` with slots, `pick` of slots, the dictionary-in-`paint` error, material files (constant,
  procedural, with Params, helpers, textures relative to the file, a missing or misnamed main `defn`).
- `sdf_engine_tests`: lookup order, variants finding their material, guessed colors (color words, stable hash, shared
  by variants), binding by name and by ID, unknown slot errors, one Material per file, a value resolving slot then
  Object then default, two slots of one material with their own values, unique stems in `content/materials/`, scene JSON round trip v1
  and v2, a procedural material callable on the GPU (`tests/GpuShapes.h`) giving the same values as before migration
  for a lookdev shape.
- Compile timing before and after on `examples/lookdev` and `examples/supermarket`: a shape edit and a material edit.

## Order

1. **Material callables, no language change.** The shape file's material `def`s compile as their own modules, with the
   Params they read. Proves the GPU side and the compile win alone.
2. **Material files and finding by name**; `Scene::MaterialId`; guessed colors; values per slot and by name.
3. **`(paint :slot ...)` and variants**, the old form an error; the migration tool; migrate content and builders.
4. **Scene JSON v2 and the editor's slot UI.**
5. **Docs**, `content/materials/` defaults, `_objects/` migration.

Each step leaves the build and `ctest` green.

## Open decisions

- **Guessing**: color words plus a hash (recommended), or a hash alone.
- **Arguments on `paint`** for variant values baked into a shape: left out for now; add if library objects need them.
