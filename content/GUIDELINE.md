# Creating library shapes and materials

The library is two folders: shapes in `content/shapes/`, materials in `content/materials/`. A shape paints named slots,
`(paint @oak ...)`, and each slot finds the material file named like it (`oak.slime`), so a library shape shows in its
materials wherever it is placed, and any scene can bind its slots to others. See `content/shapes/barrel.slime` and
`content/materials/oak.slime` for a small, complete example.

# Technical

Read these first:
- The Slime skill, `slime/docs/SKILL.md` (the same as `slime/docs/slime.html`), Part 5 for materials.
- The existing shapes and materials, for idiom.

A shape:
- `content/shapes/<name>.slime`, its main function named like the file, its doc string giving its size and where its
  origin is. Shape files there can be imported by name from any Slang shape file.
- Paint with the library's materials by their names where they fit (`@oak`, `@iron`, `@brass`, `@glass`...: the table
  in Part 5 of the skill). A material of its own goes in `content/shapes/materials/<material>.slime`, which this
  folder's slots find first; name it after the shape when it is the shape's alone (`book_red.slime`).
- Preview it with `build\release\bin\editor.exe content\shapes\<name>.slime`; edits in its text editor show as you type.
  `--preview` and `--info` name the slots whose materials are guessed.

A material:
- `content/materials/<name>.slime`, or in a folder inside it for order; stems are unique across the library (a test
  checks). Its main function, named like the file, gives the material's dictionary; its doc string is what the skill's
  table of the library shows, so say what it looks like and what it is for. Run `slime --docs slime\docs` after adding
  one: the docs list the library.
- Its parameters are its Params, each with a default: a shape's parameter of the same name sets it (`wear`, `rust`,
  `seed`), so name them as shapes do.
- `textures/` beside it holds its `.jpg` and `.png` images, by a path relative to the file
  (`"textures/CrateWood_Albedo.jpg"`); the build compresses them. Credit them in `textures/CREDITS.md`.

# Workflow

- Ask follow-up questions until you have a clear idea of what to create. This includes the overall shape, parts, detailing, materials, image textures, and animation.
- You are allowed to request for reference data: for example images, ortographic top-side-front-back views or 3d models.
- Use textures for fine detail: this includes color patterns, paintings, text, edge wear.
- Work in quick sessions: spend at most a few minutes on each iteration.
- Render front, back, left, right and top views with the editor, no window needed:
  `editor.exe <file>.slime --preview views.png --from front,back,left,right,top`.
- Ask for feedback after each iteration. Keep going until the user says it is complete.
