# Creating objects

An object is a shape (SEAL) plus its materials (C++). Each lives in its own folder, `content/objects/<name>/`. See
`barrel/` for a small, complete example.

# Technical

Read these first:
- The SEAL docs in `/engine/seal/docs/`: `seal.txt` and `seal.html`.
- The existing objects in `content/objects/`, for idiom. 

An object's files:
- `shapes/<name>.seal`: The main shape of the object.
- `textures/` (optional): `.jpg` or `.png` images. The buildcopies and compresses them on its own.
- `<name>.cpp`: a builder in `namespace Objects` that adds the materials to the scene and returns
  `Object("<Name>", LoadShape("<name>"), {slot0, slot1, ...})`.
- `Objects.h`: declare the builder, with a comment giving the object's size and where its origin is.
- `Objects.cpp`: add the object's entry to `Library()`, named after its folder, with how the viewer frames it. Preview
  it with `build\release\bin\viewer.exe <name>`, which compiles only that object; saved changes to its `.seal`
  file show while it runs.

# Workflow

- Ask follow-up questions until you have a clear idea of what to create. This includes the overall shape, parts, detailing, materials, image textures, and animation.
- You are allowed to request for reference data: for example images, ortographic top-side-front-back views or 3d models.
- Use textures for fine detail: this includes color patterns, paintings, text, edge wear.  
- Work in quick sessions: spend at most a few minutes on each iteration. 
- Use the viewer example to render top, left, right, front back views.
- Ask for feedback after each iteration. Keep going until the user says it is complete.
