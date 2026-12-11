# The Slime editor

`bin/editor.exe`: a scene of Objects, each a shape (a `.slime` file) or a light, placed by a translation, a rotation
and a scale, and its one camera, the view. A file named on the command line (`editor crate.slime`) starts the scene;
with none, it starts empty.

## Windows

- **Scene window** (top left, `Outline.cpp`; dragging the side bar's right edge sets its width): the camera and the Objects, with an icon for each kind, to select, add
  (Add: a shape, or a point or directional light), rename and remove.
- **Object window** (under it, `Properties.cpp`): the selected one's name, transform and params, live: a shape's Params
  (a float `time` Param follows the editor's clock, played, paused and scrubbed there) and its slots;
  a light's color, intensity, range, bulb and shadows; the camera's field of view. A slot (variants of one material
  together) shows its material, picked from the material files its name may find, and under it its material's Params,
  each the slot's own value, the Object's Param of that name, or the default. After them, Edit source opens the
  material's file in the File window (its edits show once saved), and a slot whose material is guessed offers to make
  its file in the scene's `materials/`.
- **View** (right, top, `Viewport.cpp`): what it shows (preview, rendered, step count, normals...) is picked at its top
  right. While the shown file compiles, or when it does not, its bottom left corner says so: its errors (a click
  goes to the line), the engine's, its warnings, and a * for unsaved edits. A click selects the Object under it, outlined by its box; lights show as icons, which a click selects. A gizmo
  moves and turns the selection: W moves, E turns, Space switches to the Object's own axes, Ctrl snaps. The camera
  orbits a point: right drag turns it, middle drag pans, the wheel zooms, F frames the selected Object.
- **File window** (under the view, `Code.cpp`): the selected Object's file in a text editor (ImGuiColorTextEdit,
  coloured for Slime), errors marked at their lines; empty when none is selected. Dragging the line above it sets its
  height. Ctrl+F finds, Ctrl+G goes to a line.
- **Export** (`Menu.cpp`): the button in the view's bottom right corner, or File > Export..., opens the export settings
  there. They mesh the selected Object, or the whole scene, and write a `.glb` (`Export.h`); a preview draws the mesh
  over the view first.

## Scene files

Every scene has a `.json` file (`SceneFile.h`): its Objects' files, transforms and Params, the slots each binds to
another material or gives values, the camera, the selection and the export settings, written a second after each change
(`Saving.cpp`). The scene's own materials are files in `materials/` beside it.

- A new scene (at the start, or File > New scene) is temporary: its file is made at once in a folder of its own under
  `%LOCALAPPDATA%\Slime\scenes`, with a `shapes/` folder for its parts, so that an agent can build it from the start,
  finding it with `--info`.
- File > Save scene (Ctrl+Shift+S) moves a temporary scene's folder where the user chooses; Save scene as writes the
  scene file elsewhere. Open scene reads one, as does naming it on the command line (`editor room.json`).
- New scene, Open scene, Quit and the window's close button ask first about files with unsaved edits and a temporary
  scene that is not empty; an empty one is removed. The menu bar names the scene.
- A file another program changes on disk is read again within a quarter of a second: the scene file once no drag or
  typing is under way (Undo goes back to the Objects before it), a `.slime` file with unsaved edits after asking
  whether to reload it or keep them. A material file the scene uses written, or one added to a `materials/` folder its
  slots look in, makes the scene again.

## With no window (`Headless.cpp`)

- `--info [scene.json]` prints the scene of each editor running (which each names in a file under
  `%LOCALAPPDATA%\Slime\open`), or of the scene file named, as a table: its path, its parts' folder, its Objects
  counted by kind, its files' errors and warnings, each Object's slots with the material file each finds (or that it is
  guessed), and the files in its folder no Object uses.
- `--export path.glb [--voxel meters] [--triangles n] [--keep share]` writes the file's mesh, simplified toward n
  triangles (10000 by default, 0 for all of them) or keep of them, where fewer; or a scene file's Objects, at its
  export settings where these are not given.
- `--preview path.bmp|path.png [--yaw degrees] [--pitch degrees] [--from sides] [--projection perspective|orthographic]
  [--mode view] [--target x,y,z] [--extent meters] [--frames n] [--size WxH]` draws the scene, framed whole, from that
  side, and writes the last of its n frames (30 by default) as an image. `--target` is the point the camera looks at
  and `--extent` the height the view covers there, in place of the framing's. `--yaw` and `--pitch` take
  comma-separated lists for several sides in one run (one list may have a single angle, for every side), each drawn n
  frames and written beside path with its angles in the name: `view_30_25.png`. `--from` names sides instead
  (`front,top`: `view_front.png`). Previews take turns: one waits for any other on the machine. It names the slots
  whose materials are guessed.

All of them return when done. The engine's own options (`src/App.cpp`) pass through, for benchmarks and captures.

## How it works

The editor keeps its own list of Objects and files, and hands the engine a Scene made from them whenever one is added
or removed, or a file's text compiles to a new shape (`Frame::Rebuild`): the frames draw the scene from before until
the new one has compiled. Every Object is dynamic, so its transform and values reach the next frame as they are, each
frame, without a rebuild. Objects are named `#<id>` in the Scene, to find them after a rebuild.

## Code

| File | What |
|---|---|
| `main.cpp` | The command line; then the window, or a run with no window |
| `Editor.h` | The editor's Objects and files, and the `Editor` class: its state, and each method's comment |
| `Editor.cpp` | Objects, evaluating files, undo, the Scene handed to the engine, each frame (`Update`) |
| `Outline.cpp`, `Properties.cpp`, `Viewport.cpp`, `Code.cpp` | One window each, as above |
| `Menu.cpp` | The menu bar, the Export window, the unsaved-changes dialog |
| `Saving.cpp` | The scene's file, auto-save, temporary scenes, files changed on disk |
| `Headless.cpp` | `--info`, `--export`, and writing `--preview`'s images |
| `Tools.h` | Drawing over the view, the gizmo, the orbiting camera |
| `Files.h` | Files and the system: text files, the file dialog, temporary scenes, Slime colouring |
| `SceneFile.h`, `Export.h` | The scene file's JSON; meshing and glTF export |
