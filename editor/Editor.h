#pragma once

// The editor (README.md): its Objects and files, and the Editor class, whose methods are in a file per window:
// Outline.cpp (the Scene window), Properties.cpp (the Object window), Viewport.cpp (the view), Code.cpp (the text
// editor), Menu.cpp (the menu bar, the Export window and the dialogs), Saving.cpp (the scene's file and files
// changed on disk) and Editor.cpp (the rest: Objects, evaluation, the Scene handed to the engine, each frame).

#include "Engine.h"
#include "core/Materials.h"
#include "Export.h"
#include "SceneFile.h"
#include "slime/Builtins.h"
#include "slime/Math.h"

#include <TextEditor.h>
#include <imgui.h>

#include <windows.h>
#include <commdlg.h>

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <format>
#include <future>
#include <fstream>
#include <iterator>
#include <map>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "Files.h"
#include "Tools.h"

// A .slime file open in the editor: its text, as edited and as saved, and the shape of the last text that compiled. A
// material file (one in a materials/ folder) has no shape: the scene reads it from disk, so its edits show once saved.
struct SlimeFile {
    std::string path;
    std::string text;
    std::string saved;
    std::unique_ptr<TextEditor> editor;  // its own undo, cursor and colouring
    std::optional<Shape> shape;
    std::string error;  // the text's error, empty when it compiled
    uint32_t errorLine = 0;  // from 1; 0 when the error is not at a line
    uint32_t errorColumn = 0;
    std::vector<std::string> warnings;
    bool stale = false;      // edited since it was last evaluated
    float editedAt = 0.0f;   // when, in the frame's time
    std::filesystem::file_time_type written;  // the file's time on disk when it was last read or saved
    bool material = false;   // a material file

    bool Dirty() const { return text != saved; }
    std::string Name() const { return std::filesystem::path(path).filename().string(); }
};

// An Object of the scene: a file, placed. Rotation is in degrees about X, then Y, then Z.
// An Object of the scene: a shape from a .slime file, or a light. Each has a name, a transform and params; a
// directional light shines along its +Z.
struct EditorObject {
    uint32_t id = 0;
    std::string name;
    SceneObjectType kind = SceneObjectType::Shape;
    size_t file = 0;  // a shape's, into Editor::files
    float3 position;
    float3 rotation;
    float scale = 1.0f;
    ShapeParams params;  // a shape's values set in the editor; the file's defaults for the rest
    // A shape's slots bound to another material than their name finds, or given values for their material's Params,
    // by full slot name.
    SceneSlots slots;
    SceneLight light;    // a light's

    bool IsShape() const { return kind == SceneObjectType::Shape; }
};


// How long after the last key a file's text is evaluated.
constexpr float kEvaluateDelay = 0.3f;
// How often the open files are checked for changes made on disk by another program.
constexpr float kDiskCheckInterval = 0.25f;
// How long after the last change to the scene it is written to its file.
constexpr float kAutoSaveDelay = 1.0f;

class Editor {
public:
    std::vector<SlimeFile> files;
    std::vector<EditorObject> objects;
    int selected = -1;  // into objects
    Orbit orbit;
    bool rebuild = false;  // the scene the engine has is not the editor's: hand it a new one
    std::string message;   // the last thing the editor has to say: a file it could not write, say
    Gizmo gizmo;
    // The clock every Object's time Param follows, in seconds: running while playing, and scrubbed by hand.
    float clock = 0.0f;
    bool playing = true;

    // Export: its window, its settings, and the last mesh made, drawn over the view while the preview is on.
    bool showExport = false;
    bool exportScene = false;  // every Object, or the selected one
    MeshSettings exportSettings;
    ExportOptions exportOptions;
    std::optional<SceneFileEnvironment> environment;  // the scene file's, or none for the editor's own
    ExportResult exported;
    bool showPreview = false;
    std::string exportMessage;

    // The Objects to export, whose files have compiled: the selected one, or all of them.
    std::vector<ExportItem> ExportItems() const;

    // Undo and redo: the Objects as they were before each change (an Object added or removed, a drag, an edit). Each
    // change is a revision of the scene; undone back to the saved one, the scene is as saved again.
    void Remember();
    void Undo() { Step(m_undo, m_redo); }
    void Redo() { Step(m_redo, m_undo); }

    // Opens path as a file of the editor, or finds it open: its index, or -1 when it cannot be read. missing: a file
    // that cannot be read is opened anyway, empty and with that as its error, so that a scene keeps its Objects (and
    // saving the file makes it).
    int OpenFile(const std::string& path, float time, bool missing = false);

    static std::unique_ptr<TextEditor> NewTextEditor();

    // Adds an Object of file, selected, where the camera looks.
    void AddObject(size_t file, float3 position);

    void RemoveSelected();

    // The file's text, made a shape; on an error, the shape before stays.
    void Evaluate(SlimeFile& file, float time);

    // Writes the file. False when it was not written (an error, in message).
    bool Save(SlimeFile& file);

    // --- Files changed on disk by another program. One without unsaved edits takes the new text, its cursor kept, and
    // is evaluated again; one with them asks first (ChangedOnDiskDialog). Its own saves change nothing: the text on
    // disk is the saved one.

    void CheckDisk(float time);

    // The file's text read again from disk, written at now: evaluated on the next frame, its unsaved edits dropped.
    void Reload(SlimeFile& file, std::filesystem::file_time_type now);

    // Reload, losing the edits made here, or Keep mine, asked again only when the file changes on disk again.
    void ChangedOnDiskDialog();

    // --- The scene's file (SceneFile.h): its Objects, the camera, the selection and the export settings. The camera
    // and the selection are saved, but moving them is not a change to save. Every scene has a file, written a second
    // after each change (AutoSave), so that an agent writing it too starts from what the editor shows: a new scene's
    // is in a temporary folder (NewTemporaryScene) until Save scene moves the folder where the user chooses.

    std::string scenePath;  // empty only for --preview and --export, and when a temporary scene could not be made
    std::filesystem::file_time_type m_sceneWritten{};  // when the scene file was last read or written here

    // A temporary scene: in a folder of its own under TemporaryScenes().
    bool Temporary() const { return !scenePath.empty() && Inside(scenePath, TemporaryScenes()); }
    std::string SceneName() const;
    bool SceneDirty() const { return m_revision != m_savedRevision || m_exportChanged; }
    bool FilesDirty() const { return std::any_of(files.begin(), files.end(), [](const SlimeFile& f) { return f.Dirty(); }); }
    void MarkSceneSaved();

    SceneFile ToSceneFile() const;

    // Writes the scene to its file; choose, a temporary scene or one without a file: to one the dialog asks for, a
    // temporary scene's folder moved there with it. False when it was not written (Cancel, or an error, in message).
    bool SaveScene(bool choose);

    // Moves what the temporary scene's folder holds (its shapes/, and an agent's work/, brief and previews) into the
    // folder of path, which must not have any of it already, and removes the folder; the open files in it go with it,
    // and are evaluated again, as a new path is a new module. The scene file is written there after. An agent still
    // writing to the old folder fails, and the skill has it ask for a new base prompt. False when nothing was moved.
    bool MoveTemporaryScene(const std::string& path);

    // A new empty scene, its file written at once in a new folder under TemporaryScenes(), with a shapes/ folder: an
    // agent can write to it from the start. The scene left, a temporary one that is still empty, is removed.
    void NewTemporaryScene();

    // Removes the temporary scene's folder when it holds nothing but its scene file and empty folders, and the scene
    // no Object: before another scene takes its place, and on quitting.
    void RemoveIfEmpty();

    // The scene written to its file a second after the last change, once no drag and no typing in a field is under
    // way, so that the file is always what the editor shows. A change on disk not read yet is read first (CheckDisk).
    void AutoSave(float time);

    // A mouse button is down, or a field has the keyboard: a change may be under way.
    static bool Editing() { return ImGui::IsAnyMouseDown() || ImGui::IsAnyItemActive(); }

    // Names the scene in this process's file under OpenEditors(), for --info, whenever it is another one.
    void Publish();

    // An empty scene, without a file: its files closed, with their unsaved edits.
    void ClearScene();

    // The scene of a file in place of this one. An Object whose file cannot be read stays, not compiled; a Param its
    // file does not have, or of another size, is left out. What was left out, and the files that do not compile, are
    // in message. False when the file is not a scene (and the scene stays as it was).
    // reload: the scene file read again, the camera and the selection as they are, the open files kept with their
    // unsaved edits, and the Objects before it a step Undo goes back to (then written to the file again, as a change).
    void ReloadScene(float time);

    bool LoadScene(const std::string& path, float time, bool reload = false);

    // --preview: the scene drawn, framed whole from each side in turn (yaw and pitch in degrees), framesPerSide frames
    // each, the last saved at the side's path; with no window and no panels, in view (kView*). target, the point
    // looked at, and extent, the height in meters the view covers there, take the place of the framing's where given.
    // Orthographic, it is seen from far off through a lens so narrow (kOrthographicFov) that sizes vary by under 1%
    // front to back, every side at one scale: the scene's box with a margin, from any side when every side is along an
    // axis (alongAxes).
    struct PreviewSide {
        float yaw = 0.0f;
        float pitch = 0.0f;
        std::string path;
    };
    static constexpr float kOrthographicFov = 0.5f;  // degrees
    bool preview = false;
    void PreviewFrom(std::vector<PreviewSide> sides, uint32_t framesPerSide, std::optional<float3> target, std::optional<float> extent,
                     uint32_t view, bool orthographic, bool alongAxes);

    // The values an Object gives its shape: the file's defaults, with the ones set in the editor that the shape still has.
    // A shape whose Params have a float time, which follows the clock.
    static bool Timed(const Shape& shape);

    // The Object's values: those set in the editor, the file's defaults for the rest, and the clock for time.
    ShapeParams ValuesOf(const EditorObject& o, const Shape& shape) const;

    // The Scene the engine draws: every Object whose file has compiled, its slots bound to their materials (Scene::Add):
    // the one a slot's name finds in the shape's folder's materials/, the scene's, or the library's, unless the Object
    // binds it to another. Kept in built, for the Object window's slots and the export.
    Scene BuildScene();
    Scene built;
    // The scene's folder, whose materials/ the slots look in after their shape's: empty for none.
    std::string SceneFolder() const;
    // The index in built of the Object with this id, or -1 when it is not there (its file has not compiled).
    int BuiltIndex(uint32_t id) const;
    // A shape Object's material values per slot, as the Scene takes them (Object::slotParams).
    static std::map<std::string, ShapeParams, std::less<>> SlotParamsOf(const EditorObject& o);

    // The engine's lights: one per light Object.
    std::vector<Light> SceneLights() const;

    // Each frame: the Objects' transforms and values into the engine's scene, and a new scene when one is due.
    void Sync(Frame& frame);

    void Update(Frame& frame);

private:
    uint32_t m_nextId = 1;
    float m_menuHeight = 0.0f;
    ImVec4 m_view;  // where the scene is drawn (Frame::viewport): its top left x, y and size z, w, in the window's pixels
    float m_fileHeight = 256.0f;  // the text editor's height, set by dragging the line above it
    bool m_pressInView = false;  // the left button went down over the view, not a window or the gizmo
    bool m_framePending = true;  // frame the selected Object once its box is known: the first one, at the start
    float m_diskCheckedAt = 0.0f;  // when the files were last checked for changes on disk
    int m_changedOnDisk = -1;  // the file changed on disk while it has unsaved edits, asking what to keep; -1 for none
    std::filesystem::file_time_type m_changedOnDiskAt;  // and when it was written
    std::optional<float3> m_previewTarget;  // --target, for --preview
    std::vector<std::pair<int, ImVec2>> m_icons;  // the lights' icons this frame: Object and pixel
    bool m_cameraSelected = false;  // the Scene window's Camera is, in place of an Object
    std::vector<PreviewSide> m_previewSides;
    uint32_t m_framesPerSide = 1;
    uint32_t m_previewView = kViewLit;
    bool m_orthographic = false;
    std::optional<float> m_previewExtent;
    bool m_alongAxes = false;
    uint32_t m_previewFrame = 0;  // frames drawn so far
    // An export under way (RunExport): its result, how far it has got, and the file it writes, or none for a preview.
    std::future<ExportResult> m_exporting;
    std::shared_ptr<std::atomic<float>> m_exportProgress;
    std::string m_exportPath;
    int m_renaming = 0;          // the id of the Object being renamed in the list, 0 for none
    bool m_focusRename = false;
    // Find (Ctrl+F) and go to line (Ctrl+G) in the text editor.
    std::string m_find;
    int m_line = 1;
    bool m_showFind = false, m_showLine = false;
    bool m_focusBox = false;  // the find or line box takes the keyboard on the frame it opens
    struct Snapshot {
        std::vector<EditorObject> objects;
        int selected = -1;
        uint64_t revision = 0;
    };
    std::vector<Snapshot> m_undo, m_redo;
    // The scene's revision now, the last one made, and the one in its file; the export settings changed since.
    uint64_t m_revision = 0, m_lastRevision = 0, m_savedRevision = 0;
    bool m_exportChanged = false;
    // What waits for an answer about unsaved changes (the "Unsaved changes" dialog), and whether to open it.
    enum class Pending { None, NewScene, OpenScene, Quit };
    Pending m_pending = Pending::None;
    bool m_askUnsaved = false;
    bool m_quit = false;  // close the window after this frame
    float m_editingAt = 0.0f;  // when a drag or the typing in a field was last under way (AutoSave)
    std::string m_published;   // the scene path this process's file under OpenEditors() names (Publish)

    // Puts back the last state of from, keeping the present one in to. A new scene is due when the Objects are not
    // the same ones.
    void Step(std::vector<Snapshot>& from, std::vector<Snapshot>& to);

    // Does what (a new scene, another scene, quitting) now, or once the "Unsaved changes" dialog has been answered
    // when the scene or a file has changes that are not saved, or the scene is temporary and not empty.
    void Ask(Pending what, float time);

    // A temporary scene left unsaved stays in its folder, but for an empty one, which is removed.
    void RunPending(float time);

    // Save (the scene, and every file with unsaved edits), Don't save, or Cancel, before what waits goes ahead.
    void UnsavedDialog(float time);

    // A left click in the view, the button let go where it went down, asks the engine what is under it.
    void Click(Frame& frame, bool gizmoMouse);

    // The selected Object's box, over the frame.
    void Outline(Frame& frame) const;

    float m_sideWidth = 370.0f;  // the Scene and Object windows' width, set by dragging their right edge
    static constexpr float kSplitterHeight = 6.0f;  // the strip between the view and the text editor that drags
    static constexpr float kMinPaneHeight = 80.0f;  // the least the view or the text editor is left
    static constexpr float kMinSideWidth = 240.0f;  // the least the side bar is left
    static constexpr float kMinViewWidth = 200.0f;  // and the view
    static constexpr float kControlWidth = 215.0f;  // the Object window's sliders, fields and combos, whatever its width

    // The Scene and Object windows' width: m_sideWidth, always leaving the view and the side bar some width.
    float SideWidth();

    // The top of the File window: m_fileHeight from the bottom, always leaving the view and the text editor some height.
    float FileTop();

    // The file the File window shows: a material file opened from a slot (m_shownFile), else the selected Object's.
    SlimeFile* SelectedFile() {
        if (m_shownFile >= 0 && m_shownFile < (int)files.size()) return &files[m_shownFile];
        return selected >= 0 && objects[selected].IsShape() ? &files[objects[selected].file] : nullptr;
    }
    int m_shownFile = -1;
    int m_shownFor = -1;  // the Object selected when it was opened: selecting another shows that one's file again
    // The material files the built scene reads and the materials/ folders its slots look in, with their times on disk:
    // one written, added or removed makes the scene again.
    std::map<std::string, std::filesystem::file_time_type> m_materialTimes;

    void SaveSelected();

    void CopySelected();

    // Asks for the selected Object to be framed, once its box is known (Frame::bounds): at the start, and on F.
    void FrameSelected() { m_framePending = true; }

    // The camera around the selected Object's box, far enough back to see all of it.
    void FrameFromBounds(const Frame& frame);

    // The camera around every Object's box, once they are all known: for --preview.
    void FrameAll(const Frame& frame);

    // Where a new Object goes: the point the camera orbits, on the ground.
    float3 NewPlace() const { return {orbit.target.x, 0.0f, orbit.target.z}; }

    void AddFromDialog(float time);

    // A new file of a primitive, written in the scene's shapes/ folder, and an Object of it. Its name is one no open
    // file and no file there has, as a shape's module is named like its file.
    void NewFile(float time, Primitive primitive);

    void MenuBar(Frame& frame);

    // The Scene window's height: the top left corner, above the Object window.
    float SceneHeight() const { return std::min(0.35f * (ImGui::GetIO().DisplaySize.y - m_menuHeight), 300.0f); }

    // The Objects, in the top left corner, to select, add and remove.
    void SceneWindow(Frame& frame);

    // The selected Object, in the bottom left corner: its name, transform and Params, and what the editor has to say.
    void ObjectWindow(const Frame& frame);

    // The camera's name, transform and params, as an Object's: where the view is and which way it looks, which move it,
    // and its field of view, live.
    void CameraPanel();

    // What an Object is, under its name: a shape's file, or the kind of light.
    std::string KindName(const EditorObject& o) const;

    // A light's params; true when an edit starts, for undo. Its kind changing makes the scene again.
    bool LightControls(EditorObject& o);

    // A light where the camera looks, 2 m above it; a directional one shining down and ahead.
    void AddLight(bool directional);

    // The lights' icons over the view, where they stand (a directional light's with a line the way it shines), and
    // where each landed, for a click to pick.
    void DrawIcons(const Frame& frame);

    // The light whose icon is under the mouse, or -1.
    int IconAt(ImVec2 mouse) const;

    // Find (Ctrl+F): the next place the text holds what is asked for, from the cursor, wrapping around, selected. Go to
    // line (Ctrl+G): the cursor to the start of a line.
    void FindAndLine(SlimeFile& file);

    // Selects the next place the editor's text holds m_find, after the cursor, wrapping around.
    void FindNext(TextEditor& editor) const;

    // Meshes what the settings say; with path, writes it too.
    // On a thread of its own (ShapeProbe has a device of its own), so the window goes on drawing; ExportDone takes
    // the result once it is ready.
    void RunExport(const std::string& path);

    void ExportDone();

    // The export settings, in the bottom right corner of the view; closed, a button there opens them.
    void ExportWindow();

    // The last mesh made, as lines over the frame: at most kPreviewTriangles of it, spread over all of it.
    void DrawPreview(const Camera& camera) const;

    // The clock, in place of a time Param's drag: play or pause, scrub (which pauses), back to 0. Not a change to undo
    // or to save: every Object's time follows it.
    void TimeControls();

    void ParamControls(EditorObject& o, const Shape& shape);

    // The Object's slots, a material's variants together: each one's material, picked from the material files its name
    // may find (guessed ones marked), and its material's Params, each the slot's own value, the Object's Param of that
    // name, or the material's default. After them, Edit source opens the material's file in the File window; a guessed
    // slot offers to make one in the scene's materials/.
    void MaterialControls(EditorObject& o, float time);
    std::vector<std::string> m_choices;  // the material files the selected Object's slots may be bound to
    std::string m_choicesNear;           // the shape's folder they were found for
    double m_choicesAt = -1.0;           // and when
    // A new material file for a guessed slot's material, named like it, in the scene's materials/: opened in the File
    // window. Its text is the guess's color, to start from.
    void NewMaterialFile(const std::string& name, const Material& guess, float time);

    // What the view shows, in its top right corner: the quick preview, the rendered image, or one of the renderer's
    // debug views.
    void ViewWindow(Frame& frame);

    // The view each frame, after the windows: framing, the camera, where the view is, the selection's outline, the
    // lights' icons, the export's preview, the gizmo and what a click picks.
    void Viewport(Frame& frame);

    // The line between the view and the text editor: dragged, it moves, and the text editor takes the height below it.
    void Splitter();

    // The line between the side bar and the view: dragged, it moves, and the side bar takes the width left of it.
    void SideSplitter();

    // The selected Object's file, right of the Scene and Shape windows and under the view: its text alone, no title and
    // no frame.
    void FileWindow(Frame& frame);

    // What the file the File window shows has to say, in the view's bottom left corner, while it compiles or does not:
    // its name, a * for unsaved edits, and its error (a click puts the text editor's cursor there), the engine's compile
    // error, its warnings; or that it is compiling. Hidden otherwise.
    void CompileStatus(const Frame& frame);
};
