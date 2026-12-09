# Creating objects

An object is a shape (Slime) plus its materials (C++). Each lives in its own folder, `content/objects/<name>/`. See
`barrel/` for a small, complete example.

# Technical

Read these first:
- The Slime skill, `slime/docs/SKILL.md` (the same as `slime/docs/slime.html`).
- The existing objects in `content/objects/`, for idiom. 

An object's files:
- `shapes/<name>.slime`: The main shape of the object.
- `textures/` (optional): `.jpg` or `.png` images. The buildcopies and compresses them on its own.
- `<name>.cpp`: a builder in `namespace Objects` that adds the materials to the scene and returns
  `Object("<Name>", LoadShape("<name>"), {slot0, slot1, ...})`.
- `Objects.h`: declare the builder, with a comment giving the object's size and where its origin is.
- `Objects.cpp`: add the object's entry to `Library()`, named after its folder, with how the viewer (`examples/_viewer`,
  out of the build) frames it. Preview it with `build\release\bin\editor.exe content\objects\<name>\shapes\<name>.slime`,
  which compiles only that object; edits in its text editor show as you type.

# Workflow

- Ask follow-up questions until you have a clear idea of what to create. This includes the overall shape, parts, detailing, materials, image textures, and animation.
- You are allowed to request for reference data: for example images, ortographic top-side-front-back views or 3d models.
- Use textures for fine detail: this includes color patterns, paintings, text, edge wear.  
- Work in quick sessions: spend at most a few minutes on each iteration. 
- Render front, back, left, right and top views with the editor, no window needed:
  `editor.exe <file>.slime --preview front.bmp --yaw 0 --pitch 15` (back: `--yaw 180`, left: `90`, right: `-90`, top: `--pitch 89`).
- Ask for feedback after each iteration. Keep going until the user says it is complete.
