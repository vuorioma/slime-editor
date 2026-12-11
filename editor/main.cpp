// The Slime editor: a scene of Objects, each a shape (a .slime file) or a light, placed by a translation, a
// rotation and a scale, and its one camera, the view. The Scene window, in the top left corner, lists the camera and
// the Objects with an icon for each kind, to select, add (Add: a shape, or a point or directional light) and remove;
// the Object window under it has the selected one's name, transform and params: a shape's Params (a float time Param
// follows the editor's clock, played, paused and scrubbed there) and its file's errors, a light's color, intensity,
// range, bulb and shadows, the camera's field of view, live. Lights show as icons over the view, which a click
// selects. Right of them, the view is on top, with what it shows (preview, rendered, step count, normals...) picked at
// its top right, and the File window under it has the selected Object's file,
// empty when none is, in a text editor (ImGuiColorTextEdit, coloured for Slime), errors marked at their lines;
// dragging the line between them sets the text editor's height. A click in the view selects the Object under it,
// outlined by its box, and a gizmo moves and turns it: W moves, E turns, Space switches to the Object's own axes, Ctrl
// snaps. The camera orbits a point: right drag turns it, middle drag pans, the wheel zooms, F frames the selected Object. The Export button, in
// the view's bottom right corner (or File > Export...), opens the export settings there: they mesh the selected Object, or the whole scene, and writes a .glb (Export.h); a preview draws the mesh over the view first. A
// file named on the command line (editor crate.slime) starts the scene; with none, it starts empty.
//
// Every scene has a .json file (SceneFile.h): its Objects' files, transforms and Params, the camera, the selection and
// the export settings, written a second after each change. A new scene (at the start, or File > New scene) is
// temporary: its file is made at once in a folder of its own under %LOCALAPPDATA%\Slime\scenes, with a shapes/ folder
// for its parts, so that an agent can build it from the start, finding it with --info. File > Save scene
// (Ctrl+Shift+S) moves a temporary scene's folder where the user chooses; Save scene as writes the scene file elsewhere. Open scene reads one, as does naming it on the command line (editor room.json). New
// scene, Open scene, Quit and the window's close button ask first about files with unsaved edits and a temporary scene
// that is not empty; an empty one is removed. The menu bar names the scene. A file another program changes on disk is
// read again, within a quarter of a second: the scene file once no drag or typing is under way (Undo goes back to the
// Objects before it), a .slime file with unsaved edits after asking whether to reload it or keep them.
//
// With no window: --info [scene.json] prints the scene of each editor running (which each names in a file under
// %LOCALAPPDATA%\Slime\open), or of the scene file named, as a table: its path, its parts' folder, its Objects counted by
// kind, its files' errors and warnings, and the files in its folder no Object uses (PrintInfo). --export path.glb [--voxel meters] [--triangles n] [--keep share] writes the file's mesh, simplified
// toward n triangles (10000 by default, 0 for all of them) or keep of them, where fewer, or a scene file's Objects, at
// its export settings where these are not given; --preview path.bmp|path.png [--yaw degrees] [--pitch degrees]
// [--from sides] [--projection perspective|orthographic] [--mode view] [--target x,y,z] [--extent meters] [--frames n]
// [--size WxH] draws the scene, framed whole, from that side, and writes the last of its n frames (30 by default) as an
// image; --target is the point the camera looks at and --extent the height the view covers there, in place of the
// framing's. --yaw and --pitch take comma-separated lists for several sides in one run (one list may have a single
// angle, for every side), each drawn n frames and written beside path with its angles in the name: view_30_25.png;
// --from names sides instead (front,top: view_front.png). Both return when done. Previews take turns: one waits for
// any other on the machine. The engine's own options (src/App.cpp) pass through, for benchmarks and captures.
//
// The editor keeps its own list of Objects and files, and hands the engine a Scene made from them whenever one is
// added or removed, or a file's text compiles to a new shape (Frame::Rebuild): the frames draw the scene from before
// until the new one has compiled. Every Object is dynamic, so its transform and values reach the next frame as they
// are, each frame, without a rebuild. Objects are named "#<id>" in the Scene, to find them after a rebuild.

#include "Engine.h"
#include "Export.h"
#include "SceneFile.h"
#include "slime/Builtins.h"
#include "slime/Math.h"

#include <TextEditor.h>
#include <imgui.h>

#include <windows.h>
#include <commdlg.h>
#include <wincodec.h>
#include <wrl/client.h>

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

namespace {

// --- Files and Objects

// Slime for the text editor: its special forms as keywords, its built-ins and math functions as known names, which
// show their usage and doc when the mouse is over one, keyword arguments, numbers, strings and ; comments.
const TextEditor::LanguageDefinition& SlimeLanguage() {
    static const TextEditor::LanguageDefinition language = [] {
        using Palette = TextEditor::PaletteIndex;
        TextEditor::LanguageDefinition l;
        l.mName = "Slime";
        for (const char* keyword : {"def", "defn", "fn", "let", "for", "if", "pick", "range", "->", "->>", "get", "merge", "true", "false"}) l.mKeywords.insert(keyword);
        for (const slime::NodeSpec& node : slime::Nodes()) {
            if (node.internal) continue;
            TextEditor::Identifier identifier;
            identifier.mDeclaration = node.usage + "\n" + node.doc;
            l.mIdentifiers.try_emplace(node.name, identifier);
        }
        for (const std::string& function : slime::MathFunctionNames()) {
            TextEditor::Identifier identifier;
            identifier.mDeclaration = "math: (" + function + " ...)";
            l.mIdentifiers.try_emplace(function, identifier);
        }
        l.mTokenRegexStrings = {
            {R"(\"(\\.|[^\"])*\")", Palette::String},
            {R"(:[A-Za-z][A-Za-z0-9\-]*)", Palette::Preprocessor},  // a keyword argument
            {R"([+-]?([0-9]+([.][0-9]*)?|[.][0-9]+)([eE][+-]?[0-9]+)?)", Palette::Number},
            {R"([A-Za-z_+\-*/<>=!?%][A-Za-z0-9_+\-*/<>=!?%.]*)", Palette::Identifier},
            {R"([\(\)\[\]\{\}])", Palette::Punctuation},
        };
        l.mSingleLineComment = ";";
        // Slime has no block comments; Lisp's markers, which no Slime file has, stand in for them.
        l.mCommentStart = "#|";
        l.mCommentEnd = "|#";
        // Nor a preprocessor: a character no file has.
        l.mPreprocChar = '\x01';
        l.mAutoIndentation = true;
        l.mCaseSensitive = true;
        return l;
    }();
    return language;
}

// A .slime file open in the editor: its text, as edited and as saved, and the shape of the last text that compiled.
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
    std::map<std::string, float3> colors;  // per material slot
    std::filesystem::file_time_type written;  // the file's time on disk when it was last read or saved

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
    SceneLight light;    // a light's

    bool IsShape() const { return kind == SceneObjectType::Shape; }
};

// Colors for material slots, in turn, so the parts read apart.
const float3 kPalette[] = {{0.8f, 0.55f, 0.35f}, {0.35f, 0.55f, 0.8f}, {0.45f, 0.75f, 0.4f}, {0.85f, 0.8f, 0.4f},
                           {0.7f, 0.4f, 0.75f},  {0.85f, 0.4f, 0.4f},  {0.4f, 0.8f, 0.8f},  {0.75f, 0.75f, 0.75f}};

// How long after the last key a file's text is evaluated.
constexpr float kEvaluateDelay = 0.3f;
// How often the open files are checked for changes made on disk by another program.
constexpr float kDiskCheckInterval = 0.25f;
// How long after the last change to the scene it is written to its file.
constexpr float kAutoSaveDelay = 1.0f;

// When the file at path was last written, or the epoch when it cannot be read.
std::filesystem::file_time_type WrittenAt(const std::string& path) {
    std::error_code error;
    std::filesystem::file_time_type time = std::filesystem::last_write_time(path, error);
    return error ? std::filesystem::file_time_type{} : time;
}

std::string ReadText(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return {};
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

bool WriteText(const std::string& path, const std::string& text) {
    std::ofstream out(path, std::ios::binary);
    out << text;
    return (bool)out;
}

quat RotationOf(float3 degrees) {
    quat x = AxisAngle({1, 0, 0}, Radians(degrees.x));
    quat y = AxisAngle({0, 1, 0}, Radians(degrees.y));
    quat z = AxisAngle({0, 0, 1}, Radians(degrees.z));
    return Normalize(z * y * x);
}

Transform TransformOf(const EditorObject& o) { return {o.position, RotationOf(o.rotation), o.scale}; }

// The way an Object turned by these degrees faces: its +Z.
float3 ForwardOf(float3 degrees) { return Rotate(RotationOf(degrees), {0, 0, 1}); }

// The rotation in degrees that faces +Z along forward, level (no roll).
float3 FacingRotation(float3 forward) {
    forward = Normalize(forward);
    return {-std::asin(std::clamp(forward.y, -1.0f, 1.0f)) * 180.0f / kPi, std::atan2(forward.x, forward.z) * 180.0f / kPi, 0.0f};
}

// The engine's light for a light Object: its color times its intensity, from where it stands or along its +Z.
Light LightOf(const EditorObject& o) {
    Light light;
    light.type = o.light.directional ? Light::Type::Directional : Light::Type::Point;
    light.position = o.position;
    light.direction = ForwardOf(o.rotation);
    light.color = o.light.color * o.light.intensity;
    light.range = o.light.range;
    light.bulbRadius = o.light.radius;
    light.castsShadows = o.light.shadows;
    return light;
}

// A small picture of what an Object is, centered at c and s pixels across: a cube for a shape; a bulb with rays for a
// point light, a sun with parallel beams for a directional one, both filled with their color.
void DrawKindIcon(ImDrawList* draw, ImVec2 c, float s, const EditorObject& o, ImU32 color) {
    float h = 0.5f * s, w = std::max(1.0f, s / 10.0f);
    auto at = [&](float x, float y) { return ImVec2{c.x + x * h, c.y + y * h}; };
    if (o.kind == SceneObjectType::Shape) {
        draw->AddRect(at(-0.8f, -0.4f), at(0.4f, 0.8f), color, 0.0f, 0, w);
        draw->AddLine(at(-0.8f, -0.4f), at(-0.4f, -0.8f), color, w);
        draw->AddLine(at(-0.4f, -0.8f), at(0.8f, -0.8f), color, w);
        draw->AddLine(at(0.4f, -0.4f), at(0.8f, -0.8f), color, w);
        draw->AddLine(at(0.8f, -0.8f), at(0.8f, 0.4f), color, w);
        draw->AddLine(at(0.4f, 0.8f), at(0.8f, 0.4f), color, w);
    } else {
        float3 tint = o.light.color / std::max({o.light.color.x, o.light.color.y, o.light.color.z, 1e-3f});
        ImU32 fill = IM_COL32((int)(255 * tint.x), (int)(255 * tint.y), (int)(255 * tint.z), 255);
        if (o.light.directional) {
            draw->AddCircleFilled(at(-0.3f, -0.3f), 0.42f * h, fill);
            draw->AddCircle(at(-0.3f, -0.3f), 0.42f * h, color, 0, w);
            for (float k : {-0.5f, 0.0f, 0.5f}) draw->AddLine(at(0.1f + k, 0.3f - k), at(0.55f + k, 0.75f - k), color, w);
        } else {
            draw->AddCircleFilled(c, 0.42f * h, fill);
            draw->AddCircle(c, 0.42f * h, color, 0, w);
            for (int i = 0; i < 8; ++i) {
                float a = i * kPi / 4.0f, x = std::cos(a), y = std::sin(a);
                draw->AddLine(at(0.62f * x, 0.62f * y), at(0.95f * x, 0.95f * y), color, w);
            }
        }
    }
}

// The camera's picture, as DrawKindIcon draws an Object's: its body, lens and film reels.
void DrawCameraIcon(ImDrawList* draw, ImVec2 c, float s, ImU32 color) {
    float h = 0.5f * s;
    auto at = [&](float x, float y) { return ImVec2{c.x + x * h, c.y + y * h}; };
    draw->AddRectFilled(at(-0.95f, -0.35f), at(0.25f, 0.65f), color, 0.15f * h);
    draw->AddTriangleFilled(at(0.2f, 0.15f), at(0.95f, -0.35f), at(0.95f, 0.65f), color);
    draw->AddCircleFilled(at(-0.6f, -0.62f), 0.26f * h, color);
    draw->AddCircleFilled(at(-0.05f, -0.62f), 0.26f * h, color);
}

std::string Tag(uint32_t id) { return "#" + std::to_string(id); }

enum class FileKind { Slime, Glb, Scene };

// A file to open, or to create, from the system's dialog: a .slime file, a .glb file or a scene; empty on Cancel.
std::string AskFile(bool create, FileKind kind = FileKind::Slime) {
    char file[MAX_PATH] = {};
    OPENFILENAMEA dialog = {sizeof(dialog)};
    dialog.lpstrFilter = kind == FileKind::Glb     ? "glTF binary (*.glb)\0*.glb\0"
                         : kind == FileKind::Scene ? "Scenes (*.json)\0*.json\0"
                                                   : "Slime shapes (*.slime)\0*.slime\0";
    dialog.lpstrFile = file;
    dialog.nMaxFile = MAX_PATH;
    dialog.lpstrDefExt = kind == FileKind::Glb ? "glb" : kind == FileKind::Scene ? "json" : "slime";
    dialog.Flags = OFN_NOCHANGEDIR | (create ? OFN_OVERWRITEPROMPT : OFN_FILEMUSTEXIST);
    bool chosen = create ? GetSaveFileNameA(&dialog) : GetOpenFileNameA(&dialog);
    return chosen ? std::filesystem::absolute(file).string() : std::string();
}

// The main shape's name in a file at path: its stem, a '_' read as '-'.
std::string MainName(const std::string& path) {
    std::string name = std::filesystem::path(path).stem().string();
    std::replace(name.begin(), name.end(), '_', '-');
    return name;
}

enum class Primitive { Sphere, Box };

// The text of a new file: its main shape, named like the file (a '_' read as '-'), a ball or a box, painted with a
// material the file defines at its top, to edit there.
std::string NewFileText(const std::string& path, Primitive primitive = Primitive::Sphere) {
    std::string name = MainName(path);
    const char* material = "(def surface {:color [0.8 0.55 0.35] :roughness 0.6})\n\n";
    if (primitive == Primitive::Box)
        return std::format("{}(defn {} [(size [1 1 1]) (round 0.0)]\n  \"A box size wide, tall and deep, its edges rounded by round. Origin at its center.\"\n"
                           "  (paint surface (box :size size :round round)))\n",
                           material, name);
    return std::format("{}(defn {} [(r 0.5)]\n  \"A ball r in radius. Origin at its center.\"\n  (paint surface (sphere :r r)))\n", material, name);
}

// Where temporary scenes are made, each in a folder of its own: %LOCALAPPDATA%\Slime\scenes, which the system's disk
// cleanup leaves alone, unlike %TEMP%.
std::filesystem::path TemporaryScenes() {
    wchar_t local[MAX_PATH];
    DWORD length = GetEnvironmentVariableW(L"LOCALAPPDATA", local, MAX_PATH);
    std::filesystem::path root = length > 0 && length < MAX_PATH ? std::filesystem::path(local) : std::filesystem::temp_directory_path();
    return root / "Slime" / "scenes";
}

// Whether path is inside folder.
bool Inside(const std::filesystem::path& path, const std::filesystem::path& folder) {
    std::filesystem::path relative = path.lexically_normal().lexically_relative(folder.lexically_normal());
    return !relative.empty() && *relative.begin() != "..";
}

// Where each running editor names its scene, for --info: a file per process, <pid>.txt, holding the scene file's path.
std::filesystem::path OpenEditors() { return TemporaryScenes().parent_path() / "open"; }
std::filesystem::path OpenEditorFile(DWORD process) { return OpenEditors() / std::format("{}.txt", process); }

// Whether the process is still running.
bool Running(DWORD process) {
    HANDLE handle = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, process);
    if (!handle) return false;
    DWORD code = 0;
    bool running = GetExitCodeProcess(handle, &code) && code == STILL_ACTIVE;
    CloseHandle(handle);
    return running;
}

// This program's path, for --info.
std::string ProgramPath() {
    wchar_t path[MAX_PATH];
    DWORD length = GetModuleFileNameW(nullptr, path, MAX_PATH);
    return length > 0 && length < MAX_PATH ? std::filesystem::path(path).string() : std::string("editor.exe");
}

// An ImGui text box over a std::string, which grows as it is typed into.
int ResizeCallback(ImGuiInputTextCallbackData* data) {
    if (data->EventFlag == ImGuiInputTextFlags_CallbackResize) {
        auto* text = (std::string*)data->UserData;
        text->resize((size_t)data->BufTextLen);
        data->Buf = text->data();
    }
    return 0;
}

bool InputText(const char* label, std::string& text) {
    return ImGui::InputText(label, text.data(), text.capacity() + 1, ImGuiInputTextFlags_CallbackResize, ResizeCallback, &text);
}

// --- Drawing over the view

// From world points to the window's pixels, for one camera drawing into view (its top left x, y and size z, w, in the
// window's pixels): what ImGui draws over the frame with.
class Projector {
public:
    Projector(const Camera& camera, ImVec4 view) : m_origin(view.x, view.y), m_size(view.z, view.w), m_nearZ(-camera.nearZ) {
        m_view = camera.View();
        m_projection = camera.Projection(m_size.x / std::max(m_size.y, 1.0f));
    }

    // Where p lands in the window; false when it is behind the camera.
    bool Pixel(float3 p, ImVec2& pixel) const {
        float3 v = ToView(p);
        if (v.z > m_nearZ) return false;
        pixel = ToPixel(v);
        return true;
    }

    // A line from a to b, cut at the near plane so that no part behind the camera wraps around the screen.
    void Line(ImDrawList* draw, float3 a, float3 b, ImU32 color, float thickness) const {
        a = ToView(a);
        b = ToView(b);
        if (a.z > m_nearZ && b.z > m_nearZ) return;
        if (a.z > m_nearZ) a = a + (b - a) * ((m_nearZ - a.z) / (b.z - a.z));
        else if (b.z > m_nearZ) b = b + (a - b) * ((m_nearZ - b.z) / (a.z - b.z));
        draw->AddLine(ToPixel(a), ToPixel(b), color, thickness);
    }

private:
    float4x4 m_view, m_projection;
    ImVec2 m_origin, m_size;
    float m_nearZ;

    float3 ToView(float3 p) const {
        float4 v = m_view * float4{p.x, p.y, p.z, 1.0f};
        return {v.x, v.y, v.z};
    }
    ImVec2 ToPixel(float3 v) const {
        float4 clip = m_projection * float4{v.x, v.y, v.z, 1.0f};
        return {m_origin.x + (clip.x / clip.w * 0.5f + 0.5f) * m_size.x, m_origin.y + (0.5f - clip.y / clip.w * 0.5f) * m_size.y};
    }
};

// Draws the edges of box over the frame (ImGui's background draw list), as the camera sees it in view.
void DrawBox(const Aabb& box, const Camera& camera, ImVec4 view, ImU32 color) {
    if (!(box.min.x <= box.max.x)) return;
    Projector projector(camera, view);
    ImDrawList* draw = ImGui::GetBackgroundDrawList();
    // Corner c is on the max side along X for bit 1, Y for bit 2, Z for bit 4.
    float3 corners[8];
    for (int c = 0; c < 8; ++c)
        corners[c] = {c & 1 ? box.max.x : box.min.x, c & 2 ? box.max.y : box.min.y, c & 4 ? box.max.z : box.min.z};
    for (int c = 0; c < 8; ++c)
        for (int bit : {1, 2, 4})
            if (!(c & bit)) projector.Line(draw, corners[c], corners[c | bit], color, 1.5f);
}

float PixelLength(ImVec2 v) { return std::sqrt(v.x * v.x + v.y * v.y); }

// The distance in pixels from p to the segment from a to b.
float SegmentDistance(ImVec2 p, ImVec2 a, ImVec2 b) {
    ImVec2 ab = {b.x - a.x, b.y - a.y}, ap = {p.x - a.x, p.y - a.y};
    float t = std::clamp((ap.x * ab.x + ap.y * ab.y) / std::max(ab.x * ab.x + ab.y * ab.y, 1e-6f), 0.0f, 1.0f);
    return PixelLength({ap.x - ab.x * t, ap.y - ab.y * t});
}

// The rotation in degrees about X, then Y, then Z that q is (q = Z * Y * X, as RotationOf makes it).
float3 EulerOf(quat q) {
    float4x4 m = RotationMatrix(q);
    float y = std::asin(std::clamp(-m.m[2][0], -1.0f, 1.0f));
    float x = std::atan2(m.m[2][1], m.m[2][2]);
    float z = std::atan2(m.m[1][0], m.m[0][0]);
    // At Y = +-90 degrees X and Z turn about one axis: all of it goes to X.
    if (std::abs(m.m[2][0]) > 0.9999f) {
        z = 0.0f;
        x = std::atan2(-m.m[1][2], m.m[1][1]);
    }
    constexpr float kDegrees = 180.0f / kPi;
    return {x * kDegrees, y * kDegrees, z * kDegrees};
}

// --- The gizmo

// Handles on the selected Object, drawn over the frame: three arrows that move it along X, Y and Z (W), or three
// rings that turn it about them (E); the axes the world's, or the Object's own (Space). Ctrl snaps: 0.1 m, 15 degrees.
class Gizmo {
public:
    enum class Mode { Translate, Rotate };
    Mode mode = Mode::Translate;
    bool local = false;

    bool Dragging() const { return m_active >= 0; }

    // Draws the handles of the Object at position, turned by rotation (degrees), and drags them. began is set on the frame a drag starts, for undo. Returns whether the
    // mouse is the gizmo's: over a handle, or dragging one.
    bool Update(float3& position, float3& rotation, const Camera& camera, ImVec4 view, bool& began) {
        began = false;
        ImGuiIO& io = ImGui::GetIO();
        Projector projector(camera, view);
        ImVec2 center;
        if (!projector.Pixel(position, center)) {
            m_active = -1;
            return false;
        }
        quat orientation = RotationOf(rotation);
        float size = 0.18f * Length(camera.position - position);
        float3 axes[3] = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}};
        if (local)
            for (float3& axis : axes) axis = Rotate(orientation, axis);
        const ImU32 colors[3] = {IM_COL32(230, 70, 70, 255), IM_COL32(90, 200, 90, 255), IM_COL32(80, 130, 240, 255)};
        const ImU32 highlight = IM_COL32(255, 220, 80, 255);
        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        ImVec2 mouse = io.MousePos;

        // The handle under the mouse, unless a drag holds one.
        int hovered = -1;
        float best = 8.0f;
        std::vector<ImVec2> ring[3];
        for (int a = 0; a < 3; ++a) {
            if (mode == Mode::Translate) {
                ImVec2 end;
                if (!projector.Pixel(position + axes[a] * size, end)) continue;
                float d = SegmentDistance(mouse, center, end);
                if (d < best) best = d, hovered = a;
            } else {
                float3 u = Normalize(Cross(axes[a], std::abs(axes[a].y) < 0.9f ? float3{0, 1, 0} : float3{1, 0, 0}));
                float3 v = Cross(axes[a], u);
                for (int k = 0; k <= 64; ++k) {
                    float angle = 2.0f * kPi * k / 64;
                    ImVec2 pixel;
                    if (projector.Pixel(position + (u * std::cos(angle) + v * std::sin(angle)) * size, pixel)) ring[a].push_back(pixel);
                }
                for (size_t k = 1; k < ring[a].size(); ++k) {
                    float d = SegmentDistance(mouse, ring[a][k - 1], ring[a][k]);
                    if (d < best) best = d, hovered = a;
                }
            }
        }
        if (io.WantCaptureMouse && m_active < 0) hovered = -1;

        // A drag starts on a handle, and holds it until the button is let go.
        if (m_active < 0 && hovered >= 0 && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            m_active = hovered;
            m_startMouse = mouse;
            m_startCenter = center;
            m_startPosition = position;
            m_startOrientation = orientation;
            m_axis = axes[hovered];
            began = true;
        }
        if (m_active >= 0 && !ImGui::IsMouseDown(ImGuiMouseButton_Left)) m_active = -1;
        if (m_active >= 0) Drag(position, rotation, camera, projector, size, io.KeyCtrl);

        for (int a = 0; a < 3; ++a) {
            ImU32 color = a == m_active || (m_active < 0 && a == hovered) ? highlight : colors[a];
            if (mode == Mode::Translate) {
                ImVec2 end;
                if (!projector.Pixel(position + axes[a] * size, end)) continue;
                draw->AddLine(center, end, color, 3.0f);
                draw->AddCircleFilled(end, 5.0f, color);
            } else if (ring[a].size() > 1) {
                draw->AddPolyline(ring[a].data(), (int)ring[a].size(), color, ImDrawFlags_None, 2.5f);
            }
        }
        draw->AddCircleFilled(center, 3.0f, IM_COL32(255, 255, 255, 200));
        return m_active >= 0 || hovered >= 0;
    }

private:
    int m_active = -1;  // the axis being dragged
    ImVec2 m_startMouse, m_startCenter;
    float3 m_startPosition;
    quat m_startOrientation;
    float3 m_axis;

    void Drag(float3& position, float3& rotation, const Camera& camera, const Projector& projector, float size, bool snap) {
        ImVec2 mouse = ImGui::GetIO().MousePos;
        if (mode == Mode::Translate) {
            // The mouse's move along the axis as the screen shows it, in the axis's meters.
            ImVec2 end;
            if (!projector.Pixel(m_startPosition + m_axis * size, end)) return;
            ImVec2 screen = {end.x - m_startCenter.x, end.y - m_startCenter.y};
            float length = std::max(PixelLength(screen), 1.0f);
            float along = ((mouse.x - m_startMouse.x) * screen.x + (mouse.y - m_startMouse.y) * screen.y) / (length * length) * size;
            if (snap) along = std::round(along / 0.1f) * 0.1f;
            position = m_startPosition + m_axis * along;
            return;
        }
        // The mouse's turn about the Object's center on the screen. Seen from the side the axis points to, a turn
        // about it goes counterclockwise; the screen's Y points down, so its angles go clockwise.
        float start = std::atan2(m_startMouse.y - m_startCenter.y, m_startMouse.x - m_startCenter.x);
        float now = std::atan2(mouse.y - m_startCenter.y, mouse.x - m_startCenter.x);
        float angle = now - start;
        if (Dot(m_axis, camera.position - m_startPosition) > 0.0f) angle = -angle;
        if (snap) angle = std::round(angle / Radians(15.0f)) * Radians(15.0f);
        rotation = EulerOf(Normalize(AxisAngle(m_axis, angle) * m_startOrientation));
    }
};

// --- The camera

// A camera orbiting target, distance away, turned yaw about Y (0 looks from +Z) and pitch above the ground.
struct Orbit {
    float3 target = {0, 0.5f, 0};
    float distance = 4.0f;
    float yaw = 0.0f;
    float pitch = Radians(20.0f);
    float fovDegrees = 60.0f;  // vertical; a camera Object's when looking through it

    Camera ToCamera() const {
        float3 offset = {std::cos(pitch) * std::sin(yaw), std::sin(pitch), std::cos(pitch) * std::cos(yaw)};
        Camera camera;
        camera.fovY = Radians(fovDegrees);
        camera.position = target + offset * distance;
        float3 forward = -offset;
        camera.yaw = std::atan2(-forward.x, -forward.z);
        camera.pitch = std::asin(std::clamp(forward.y, -1.0f, 1.0f));
        return camera;
    }

    // Right drag turns, middle drag pans, the wheel zooms: unless the mouse is over a window.
    void Update() {
        ImGuiIO& io = ImGui::GetIO();
        if (io.WantCaptureMouse) return;
        if (ImGui::IsMouseDown(ImGuiMouseButton_Right)) {
            yaw -= io.MouseDelta.x * 0.006f;
            pitch = std::clamp(pitch + io.MouseDelta.y * 0.006f, Radians(-89.0f), Radians(89.0f));
        }
        if (ImGui::IsMouseDown(ImGuiMouseButton_Middle)) {
            Camera camera = ToCamera();
            float k = distance * 0.0015f;
            target = target - camera.Right() * (io.MouseDelta.x * k) + camera.Up() * (io.MouseDelta.y * k);
        }
        if (io.MouseWheel != 0.0f) distance = std::clamp(distance * std::pow(0.88f, io.MouseWheel), 0.05f, 500.0f);
    }

    // With the mouse captured (Escape): the mouse turns the camera about where it stands, and WASD moves it in the
    // XZ plane, Shift faster.
    void Fly(const InputState& input, float dt) {
        if (!input.looking) return;
        if (input.mouseDelta.x != 0.0f || input.mouseDelta.y != 0.0f) {
            float3 eye = ToCamera().position;
            yaw -= input.mouseDelta.x * 0.0025f;
            pitch = std::clamp(pitch + input.mouseDelta.y * 0.0025f, Radians(-89.0f), Radians(89.0f));
            target = eye - float3{std::cos(pitch) * std::sin(yaw), std::sin(pitch), std::cos(pitch) * std::cos(yaw)} * distance;
        }
        auto axis = [&](uint32_t positive, uint32_t negative) {
            return (input.keyDown[positive] ? 1.0f : 0.0f) - (input.keyDown[negative] ? 1.0f : 0.0f);
        };
        float3 forward = {-std::sin(yaw), 0.0f, -std::cos(yaw)}, right = {std::cos(yaw), 0.0f, -std::sin(yaw)};
        float3 move = forward * axis(ScanCode::W, ScanCode::S) + right * axis(ScanCode::D, ScanCode::A);
        if (Dot(move, move) == 0.0f) return;
        float speed = input.keyDown[ScanCode::LeftShift] ? 16.0f : 4.0f;  // meters per second
        target += Normalize(move) * (speed * dt);
    }
};

// --- The editor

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
    std::vector<ExportItem> ExportItems() const {
        std::vector<ExportItem> items;
        for (int i = 0; i < (int)objects.size(); ++i) {
            if (!exportScene && i != selected) continue;
            const EditorObject& o = objects[i];
            if (!o.IsShape() || !files[o.file].shape) continue;
            const SlimeFile& file = files[o.file];
            items.push_back({o.name, *file.shape, ValuesOf(o, *file.shape), TransformOf(o), file.colors});
        }
        return items;
    }

    // Undo and redo: the Objects as they were before each change (an Object added or removed, a drag, an edit). Each
    // change is a revision of the scene; undone back to the saved one, the scene is as saved again.
    void Remember() {
        m_undo.push_back({objects, selected, m_revision});
        if (m_undo.size() > 200) m_undo.erase(m_undo.begin());
        m_redo.clear();
        m_revision = ++m_lastRevision;
    }
    void Undo() { Step(m_undo, m_redo); }
    void Redo() { Step(m_redo, m_undo); }

    // Opens path as a file of the editor, or finds it open: its index, or -1 when it cannot be read. missing: a file
    // that cannot be read is opened anyway, empty and with that as its error, so that a scene keeps its Objects (and
    // saving the file makes it).
    int OpenFile(const std::string& path, float time, bool missing = false) {
        std::string absolute = std::filesystem::absolute(path).string();
        for (size_t i = 0; i < files.size(); ++i)
            if (files[i].path == absolute) return (int)i;
        std::error_code error;
        bool readable = std::filesystem::is_regular_file(absolute, error);
        if (!readable && !missing) {
            message = absolute + ": cannot read the file";
            return -1;
        }
        SlimeFile file;
        file.path = absolute;
        file.editor = NewTextEditor();
        file.written = WrittenAt(absolute);
        file.editor->SetText(ReadText(absolute));
        // The text as the editor holds it (its line ends) is the saved text: saving writes it.
        file.text = file.saved = file.editor->GetText();
        files.push_back(std::move(file));
        if (readable) {
            Evaluate(files.back(), time);
        } else {
            files.back().error = files.back().Name() + ": cannot read the file";
            files.back().editedAt = time;
        }
        return (int)files.size() - 1;
    }

    static std::unique_ptr<TextEditor> NewTextEditor() {
        auto editor = std::make_unique<TextEditor>();
        editor->SetLanguageDefinition(SlimeLanguage());
        editor->SetPalette(TextEditor::GetDarkPalette());
        editor->SetShowWhitespaces(false);
        editor->SetTabSize(2);
        return editor;
    }

    // Adds an Object of file, selected, where the camera looks.
    void AddObject(size_t file, float3 position) {
        Remember();
        EditorObject o;
        o.id = m_nextId++;
        o.file = file;
        o.name = std::filesystem::path(files[file].path).stem().string();
        int same = 0;
        for (const EditorObject& other : objects)
            if (other.IsShape() && other.file == file) ++same;
        if (same) o.name += " " + std::to_string(same + 1);
        o.position = position;
        objects.push_back(std::move(o));
        selected = (int)objects.size() - 1;
        rebuild = true;
    }

    void RemoveSelected() {
        if (selected < 0) return;
        Remember();
        objects.erase(objects.begin() + selected);
        selected = objects.empty() ? -1 : std::min(selected, (int)objects.size() - 1);
        rebuild = true;
    }

    // The file's text, made a shape; on an error, the shape before stays.
    void Evaluate(SlimeFile& file, float time) {
        file.stale = false;
        file.editedAt = time;
        try {
            file.shape = Shape::FromSlimeText(file.path, file.text, &file.warnings);
            file.error.clear();
            file.errorLine = file.errorColumn = 0;
            file.editor->SetErrorMarkers({});
            for (const std::string& slot : file.shape->MaterialSlots())
                if (!file.colors.contains(slot)) file.colors[slot] = kPalette[file.colors.size() % std::size(kPalette)];
            rebuild = true;
        } catch (const ShapeError& error) {
            file.error = error.what();
            file.errorLine = error.line;
            file.errorColumn = error.column;
            TextEditor::ErrorMarkers markers;
            if (error.line > 0) markers[(int)error.line] = error.what();
            file.editor->SetErrorMarkers(markers);
        }
    }

    // Writes the file. False when it was not written (an error, in message).
    bool Save(SlimeFile& file) {
        if (!WriteText(file.path, file.text)) {
            message = file.path + ": cannot write the file";
            return false;
        }
        file.written = WrittenAt(file.path);
        file.saved = file.text;
        return true;
    }

    // --- Files changed on disk by another program. One without unsaved edits takes the new text, its cursor kept, and
    // is evaluated again; one with them asks first (ChangedOnDiskDialog). Its own saves change nothing: the text on
    // disk is the saved one.

    void CheckDisk(float time) {
        if (time - m_diskCheckedAt < kDiskCheckInterval || m_changedOnDisk >= 0) return;
        m_diskCheckedAt = time;
        // The scene file, written by another program: read again with the camera kept, once a drag or the typing in a
        // field has ended. It takes the place of a change here not yet saved, which Undo gives back.
        if (!scenePath.empty() && !Editing()) {
            std::filesystem::file_time_type now = WrittenAt(scenePath);
            if (now != m_sceneWritten && now != std::filesystem::file_time_type{}) {
                m_sceneWritten = now;
                bool replaced = SceneDirty();
                ReloadScene(time);
                if (replaced)
                    message = SceneName() + " changed on disk before your last change was saved, and was read again: Undo gives your change back";
                return;
            }
        }
        for (size_t i = 0; i < files.size(); ++i) {
            SlimeFile& file = files[i];
            std::filesystem::file_time_type now = WrittenAt(file.path);
            if (now == file.written || now == std::filesystem::file_time_type{}) continue;
            if (!file.Dirty()) {
                Reload(file, now);
                continue;
            }
            // Edited here too: asks, unless the text on disk is the editor's already.
            TextEditor disk;
            disk.SetText(ReadText(file.path));
            if (disk.GetText() == file.text) {
                file.saved = file.text;
                file.written = now;
                continue;
            }
            m_changedOnDisk = (int)i;
            m_changedOnDiskAt = now;
            return;
        }
    }

    // The file's text read again from disk, written at now: evaluated on the next frame, its unsaved edits dropped.
    void Reload(SlimeFile& file, std::filesystem::file_time_type now) {
        file.written = now;
        TextEditor::Coordinates cursor = file.editor->GetCursorPosition();
        std::string text = ReadText(file.path);
        file.editor->SetText(text);
        file.editor->SetCursorPosition(cursor);
        std::string held = file.editor->GetText();
        if (held == file.text && held == file.saved) return;
        file.text = file.saved = held;
        file.stale = true;
        file.editedAt = -kEvaluateDelay;
    }

    // Reload, losing the edits made here, or Keep mine, asked again only when the file changes on disk again.
    void ChangedOnDiskDialog() {
        if (m_changedOnDisk < 0) return;
        if (m_changedOnDisk >= (int)files.size()) {
            m_changedOnDisk = -1;
            return;
        }
        SlimeFile& file = files[m_changedOnDisk];
        if (!ImGui::IsPopupOpen("Changed on disk")) ImGui::OpenPopup("Changed on disk");
        ImVec2 display = ImGui::GetIO().DisplaySize;
        ImGui::SetNextWindowPos({display.x * 0.5f, display.y * 0.5f}, ImGuiCond_Appearing, {0.5f, 0.5f});
        if (!ImGui::BeginPopupModal("Changed on disk", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) return;
        ImGui::Text("%s has changed on disk, and has unsaved edits here.", file.Name().c_str());
        ImGui::Spacing();
        if (ImGui::Button("Reload")) {
            ImGui::CloseCurrentPopup();
            Reload(file, m_changedOnDiskAt);
            m_changedOnDisk = -1;
        }
        ImGui::SameLine();
        if (ImGui::Button("Keep mine")) {
            ImGui::CloseCurrentPopup();
            file.written = m_changedOnDiskAt;
            m_changedOnDisk = -1;
        }
        ImGui::EndPopup();
    }

    // --- The scene's file (SceneFile.h): its Objects, the camera, the selection and the export settings. The camera
    // and the selection are saved, but moving them is not a change to save. Every scene has a file, written a second
    // after each change (AutoSave), so that an agent writing it too starts from what the editor shows: a new scene's
    // is in a temporary folder (NewTemporaryScene) until Save scene moves the folder where the user chooses.

    std::string scenePath;  // empty only for --preview and --export, and when a temporary scene could not be made
    std::filesystem::file_time_type m_sceneWritten{};  // when the scene file was last read or written here

    // A temporary scene: in a folder of its own under TemporaryScenes().
    bool Temporary() const { return !scenePath.empty() && Inside(scenePath, TemporaryScenes()); }
    std::string SceneName() const {
        if (scenePath.empty()) return "Untitled scene";
        return Temporary() ? "Untitled scene (temporary)" : std::filesystem::path(scenePath).filename().string();
    }
    bool SceneDirty() const { return m_revision != m_savedRevision || m_exportChanged; }
    bool FilesDirty() const { return std::any_of(files.begin(), files.end(), [](const SlimeFile& f) { return f.Dirty(); }); }
    void MarkSceneSaved() {
        m_savedRevision = m_revision;
        m_exportChanged = false;
    }

    SceneFile ToSceneFile() const {
        constexpr float kDegrees = 180.0f / kPi;
        SceneFile scene;
        for (const EditorObject& o : objects) {
            SceneFileObject out;
            out.type = o.kind;
            out.name = o.name;
            out.position = o.position;
            out.rotation = o.rotation;
            out.scale = o.scale;
            out.light = o.light;
            if (o.IsShape()) {
                const SlimeFile& file = files[o.file];
                out.file = file.path;
                out.params = o.params;
                // A bool Param (a checkbox) is written as true or false.
                if (file.shape)
                    for (const auto& [field, type] : file.shape->ParamTypes())
                        if (type == "uint" && o.params.contains(field)) out.bools.insert(field);
            }
            scene.objects.push_back(std::move(out));
        }
        scene.selected = selected;
        scene.environment = environment;
        scene.camera = SceneFileCamera{orbit.target, orbit.distance, orbit.yaw * kDegrees, orbit.pitch * kDegrees, orbit.fovDegrees};
        scene.exportScene = exportScene;
        scene.exportSettings = exportSettings;
        scene.exportOptions = exportOptions;
        return scene;
    }

    // Writes the scene to its file; choose, a temporary scene or one without a file: to one the dialog asks for, a
    // temporary scene's folder moved there with it. False when it was not written (Cancel, or an error, in message).
    bool SaveScene(bool choose) {
        std::string path = scenePath;
        if (choose || Temporary() || path.empty()) path = AskFile(true, FileKind::Scene);
        if (path.empty()) return false;
        if (Temporary() && !MoveTemporaryScene(path)) return false;
        if (!WriteSceneFile(path, ToSceneFile())) {
            message = path + ": cannot write the file";
            return false;
        }
        scenePath = std::filesystem::absolute(path).string();
        m_sceneWritten = WrittenAt(scenePath);
        MarkSceneSaved();
        return true;
    }

    // Moves what the temporary scene's folder holds (its shapes/, and an agent's work/, brief and previews) into the
    // folder of path, which must not have any of it already, and removes the folder; the open files in it go with it,
    // and are evaluated again, as a new path is a new module. The scene file is written there after. An agent still
    // writing to the old folder fails, and the skill has it ask for a new base prompt. False when nothing was moved.
    bool MoveTemporaryScene(const std::string& path) {
        namespace fs = std::filesystem;
        fs::path from = fs::path(scenePath).parent_path(), to = fs::path(path).parent_path();
        if (Inside(to, from) || to.lexically_normal() == from.lexically_normal()) {
            message = "Choose a folder outside the temporary scene's, " + from.string();
            return false;
        }
        std::error_code error;
        std::vector<fs::path> entries;
        for (const fs::directory_entry& entry : fs::directory_iterator(from, error)) {
            if (entry.path().filename() == fs::path(scenePath).filename()) continue;  // written anew there
            if (fs::exists(to / entry.path().filename())) {
                message = (to / entry.path().filename()).string() + " already exists: save the scene in an empty folder";
                return false;
            }
            entries.push_back(entry.path());
        }
        if (error) {
            message = from.string() + ": cannot read the folder";
            return false;
        }
        for (const fs::path& entry : entries) {
            fs::path target = to / entry.filename();
            fs::rename(entry, target, error);
            if (error) {  // another drive: copied, then removed
                error.clear();
                fs::copy(entry, target, fs::copy_options::recursive, error);
                if (!error) fs::remove_all(entry, error);
            }
            if (error) {
                message = std::format("{}: cannot move it to {} ({}); what was moved is there", entry.string(), to.string(), error.message());
                return false;
            }
        }
        fs::remove_all(from, error);
        for (SlimeFile& file : files) {
            if (!Inside(file.path, from)) continue;
            file.path = (to / fs::path(file.path).lexically_normal().lexically_relative(from.lexically_normal())).string();
            file.written = WrittenAt(file.path);
            file.stale = true;
            file.editedAt = -kEvaluateDelay;
        }
        return true;
    }

    // A new empty scene, its file written at once in a new folder under TemporaryScenes(), with a shapes/ folder: an
    // agent can write to it from the start. The scene left, a temporary one that is still empty, is removed.
    void NewTemporaryScene() {
        namespace fs = std::filesystem;
        RemoveIfEmpty();
        ClearScene();
        auto now = std::chrono::zoned_time{std::chrono::current_zone(), std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now())};
        std::string stem = std::format("untitled-{:%Y-%m-%d-%H%M%S}", now);
        fs::path folder = TemporaryScenes() / stem;
        for (int n = 2; fs::exists(folder); ++n) folder = TemporaryScenes() / std::format("{}-{}", stem, n);
        std::error_code error;
        fs::create_directories(folder / "shapes", error);
        std::string path = (folder / "scene.json").string();
        if (error || !WriteSceneFile(path, ToSceneFile())) {
            message = folder.string() + ": cannot make the temporary scene there";
            return;
        }
        scenePath = path;
        m_sceneWritten = WrittenAt(scenePath);
    }

    // Removes the temporary scene's folder when it holds nothing but its scene file and empty folders, and the scene
    // no Object: before another scene takes its place, and on quitting.
    void RemoveIfEmpty() {
        if (!Temporary() || !objects.empty()) return;
        namespace fs = std::filesystem;
        fs::path folder = fs::path(scenePath).parent_path();
        std::error_code error;
        for (const fs::directory_entry& entry : fs::recursive_directory_iterator(folder, error))
            if (!entry.is_directory() && entry.path() != fs::path(scenePath)) return;
        if (!error) fs::remove_all(folder, error);
    }

    // The scene written to its file a second after the last change, once no drag and no typing in a field is under
    // way, so that the file is always what the editor shows. A change on disk not read yet is read first (CheckDisk).
    void AutoSave(float time) {
        if (Editing()) m_editingAt = time;
        if (scenePath.empty() || !SceneDirty() || Editing() || time - m_editingAt < kAutoSaveDelay) return;
        std::filesystem::file_time_type now = WrittenAt(scenePath);
        if (now != m_sceneWritten && now != std::filesystem::file_time_type{}) return;
        if (!WriteSceneFile(scenePath, ToSceneFile())) {
            message = scenePath + ": cannot write the file";
            m_editingAt = time + 5.0f;  // tried again in a while
            return;
        }
        m_sceneWritten = WrittenAt(scenePath);
        MarkSceneSaved();
    }

    // A mouse button is down, or a field has the keyboard: a change may be under way.
    static bool Editing() { return ImGui::IsAnyMouseDown() || ImGui::IsAnyItemActive(); }

    // Names the scene in this process's file under OpenEditors(), for --info, whenever it is another one.
    void Publish() {
        if (scenePath == m_published) return;
        std::error_code error;
        std::filesystem::create_directories(OpenEditors(), error);
        if (WriteText(OpenEditorFile(GetCurrentProcessId()).string(), scenePath)) m_published = scenePath;
    }

    // An empty scene, without a file: its files closed, with their unsaved edits.
    void ClearScene() {
        objects.clear();
        environment.reset();
        files.clear();
        selected = -1;
        m_undo.clear();
        m_redo.clear();
        m_revision = ++m_lastRevision;
        MarkSceneSaved();
        scenePath.clear();
        m_renaming = 0;
        exported = {};
        showPreview = false;
        exportMessage.clear();
        rebuild = true;
    }

    // The scene of a file in place of this one. An Object whose file cannot be read stays, not compiled; a Param its
    // file does not have, or of another size, is left out. What was left out, and the files that do not compile, are
    // in message. False when the file is not a scene (and the scene stays as it was).
    // reload: the scene file read again, the camera and the selection as they are, the open files kept with their
    // unsaved edits, and the Objects before it a step Undo goes back to (then written to the file again, as a change).
    void ReloadScene(float time) {
        Orbit kept = orbit;
        int keptSelected = selected;
        std::string path = scenePath;
        if (!LoadScene(path, time, true)) return;
        orbit = kept;
        m_framePending = false;
        if (keptSelected < (int)objects.size()) selected = keptSelected;
    }

    bool LoadScene(const std::string& path, float time, bool reload = false) {
        std::vector<std::string> warnings;
        SceneFile scene;
        try {
            scene = ReadSceneFile(path, warnings);
        } catch (const SceneFileError& error) {
            message = error.what();
            return false;
        }
        if (reload) {
            Remember();
            objects.clear();
            environment.reset();
            m_renaming = 0;
            rebuild = true;
            MarkSceneSaved();  // what the file has
        } else {
            ClearScene();
        }
        scenePath = std::filesystem::absolute(path).string();
        m_sceneWritten = WrittenAt(scenePath);
        for (const SceneFileObject& in : scene.objects) {
            EditorObject o;
            o.id = m_nextId++;
            o.name = in.name;
            o.kind = in.type;
            o.position = in.position;
            o.rotation = in.rotation;
            o.scale = in.scale;
            o.light = in.light;
            if (!o.IsShape()) {
                objects.push_back(std::move(o));
                continue;
            }
            size_t file = (size_t)OpenFile(in.file, time, true);
            o.file = file;
            o.params = in.params;
            if (const std::optional<Shape>& shape = files[file].shape) {
                for (auto it = o.params.begin(); it != o.params.end();) {
                    auto standard = shape->ParamDefaults().find(it->first);
                    if (standard == shape->ParamDefaults().end())
                        warnings.push_back(std::format("{}: {} has no Param {}; left out", o.name, files[file].Name(), it->first));
                    else if (standard->second.count != it->second.count)
                        warnings.push_back(std::format("{}: {} is {} numbers, not {}; left out", o.name, it->first, standard->second.count, it->second.count));
                    else {
                        ++it;
                        continue;
                    }
                    it = o.params.erase(it);
                }
            }
            objects.push_back(std::move(o));
        }
        selected = scene.selected;
        if (scene.camera) {
            orbit.target = scene.camera->target;
            orbit.distance = std::clamp(scene.camera->distance, 0.05f, 500.0f);
            orbit.yaw = Radians(scene.camera->yaw);
            orbit.pitch = Radians(std::clamp(scene.camera->pitch, -89.0f, 89.0f));
            orbit.fovDegrees = scene.camera->fov;
            m_framePending = false;
        } else {
            m_framePending = true;
        }
        environment = scene.environment;
        exportScene = scene.exportScene;
        exportSettings = scene.exportSettings;
        exportOptions = scene.exportOptions;
        for (const SlimeFile& file : files)
            if (!file.error.empty()) warnings.push_back(file.error);
        message.clear();
        for (const std::string& warning : warnings) message += (message.empty() ? "" : "\n") + SceneName() + ": " + warning;
        return true;
    }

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
                     uint32_t view, bool orthographic, bool alongAxes) {
        preview = true;
        m_framePending = true;  // framed whole, even when a scene file has a camera
        m_previewSides = std::move(sides);
        m_framesPerSide = std::max(framesPerSide, 1u);
        m_previewTarget = target;
        m_previewView = view;
        m_orthographic = orthographic;
        m_previewExtent = extent;
        m_alongAxes = alongAxes;
    }

    // The values an Object gives its shape: the file's defaults, with the ones set in the editor that the shape still has.
    // A shape whose Params have a float time, which follows the clock.
    static bool Timed(const Shape& shape) {
        const auto& types = shape.ParamTypes();
        return std::any_of(types.begin(), types.end(), [](const auto& t) { return t.first == "time" && t.second == "float"; });
    }

    // The Object's values: those set in the editor, the file's defaults for the rest, and the clock for time.
    ShapeParams ValuesOf(const EditorObject& o, const Shape& shape) const {
        ShapeParams values = shape.ParamDefaults();
        for (auto& [field, value] : values) {
            auto set = o.params.find(field);
            if (set != o.params.end() && set->second.count == value.count) value = set->second;
        }
        if (Timed(shape)) values["time"] = clock;
        return values;
    }

    // The Scene the engine draws: every Object whose file has compiled.
    Scene BuildScene() {
        Scene scene;
        // On black, with neither fog nor haze over it; the sky still lights it. A scene file's environment in its place.
        scene.environment.background = float3{0, 0, 0};
        scene.environment.fogDensity = 0.0f;
        if (environment) {
            scene.environment.sky = environment->sky;
            scene.environment.skyIntensity = environment->intensity;
            scene.environment.background = environment->background;
            scene.environment.sunThreshold = environment->sunThreshold;
        }
        for (const EditorObject& o : objects) {
            if (!o.IsShape() || !files[o.file].shape) continue;
            const SlimeFile& file = files[o.file];
            MaterialNames materials;
            for (const std::string& slot : file.shape->MaterialSlots()) {
                if (slot == "default" && !file.shape->PaintsFallback()) continue;
                // A material the file defines is the scene's own (Scene::Add); the palette colours the others.
                if (file.shape->DefinedMaterial(slot)) continue;
                auto color = file.colors.find(slot);
                float3 c = color != file.colors.end() ? color->second : kPalette[0];
                materials.byName[slot] = scene.AddMaterial(Plain(slot.c_str(), c, 0.6f));
            }
            Object object(Tag(o.id), *file.shape, ValuesOf(o, *file.shape), materials);
            object.dynamic = true;
            object.local = TransformOf(o);
            try {
                scene.Add(object);
            } catch (const ShapeError& error) {
                message = error.what();
            }
        }
        scene.lights = SceneLights();
        scene.AddCamera(orbit.ToCamera().position, orbit.target);
        return scene;
    }

    // The engine's lights: one per light Object.
    std::vector<Light> SceneLights() const {
        std::vector<Light> lights;
        for (const EditorObject& o : objects)
            if (o.kind == SceneObjectType::Light) lights.push_back(LightOf(o));
        return lights;
    }

    // Each frame: the Objects' transforms and values into the engine's scene, and a new scene when one is due.
    void Sync(Frame& frame) {
        std::map<std::string, const EditorObject*, std::less<>> byTag;
        for (const EditorObject& o : objects)
            if (o.IsShape()) byTag[Tag(o.id)] = &o;
        for (Object& object : frame.scene.objects) {
            auto it = byTag.find(object.name);
            // Removed in the editor, and still in the scene until the next one compiles.
            if (it == byTag.end()) {
                object.visible = false;
                continue;
            }
            const EditorObject& o = *it->second;
            object.visible = true;
            object.local = TransformOf(o);
            // Every value as the file has it now, its defaults too, which an edit may have changed: for the fields
            // the shape the engine has takes, as it may be a compile behind.
            const SlimeFile& file = files[o.file];
            if (!object.shape || !file.shape) continue;
            ShapeParams values = ValuesOf(o, *file.shape);
            for (auto& [field, value] : object.params) {
                auto now = values.find(field);
                if (now != values.end() && now->second.count == value.count) value = now->second;
            }
        }
        // The lights as they are now: moved, recolored or dimmed in place (a light added or removed rebuilds).
        frame.scene.lights = SceneLights();
        // A scene with no Object would have no shapes to compile: the last one stays, its Objects hidden.
        bool any = std::any_of(objects.begin(), objects.end(), [&](const EditorObject& o) { return o.IsShape() && files[o.file].shape.has_value(); });
        if (rebuild && any) frame.Rebuild(BuildScene());
        rebuild = false;
    }

    void Update(Frame& frame) {
        if (preview) {
            if (m_orthographic) orbit.fovDegrees = kOrthographicFov;
            FrameAll(frame);
            size_t side = std::min<size_t>(m_previewFrame / m_framesPerSide, m_previewSides.size() - 1);
            orbit.yaw = Radians(m_previewSides[side].yaw);
            orbit.pitch = Radians(m_previewSides[side].pitch);
            if (m_previewFrame % m_framesPerSide == m_framesPerSide - 1) frame.capture = m_previewSides[side].path;
            ++m_previewFrame;
            frame.camera = orbit.ToCamera();
            // The orbit's own angles, which ToCamera finds again from its direction but for straight up or down (top and
            // bottom), where that direction has no yaw: from the top, the front is at the bottom of the image.
            frame.camera.yaw = orbit.yaw;
            frame.camera.pitch = -orbit.pitch;
            frame.view = m_previewView;
            Sync(frame);
            return;
        }
        // The files changed on disk, and the ones edited a moment ago, made shapes.
        CheckDisk(frame.time);
        for (SlimeFile& file : files)
            if (file.stale && frame.time - file.editedAt >= kEvaluateDelay) Evaluate(file, frame.time);
        if (playing) clock += frame.dt;

        // The answer to last frame's click: the Object under it, or none.
        if (frame.picked) {
            selected = -1;
            if (*frame.picked >= 0 && *frame.picked < (int32_t)frame.scene.objects.size()) {
                const std::string& tag = frame.scene.objects[*frame.picked].name;
                for (int i = 0; i < (int)objects.size(); ++i)
                    if (Tag(objects[i].id) == tag) selected = i;
            }
        }

        ImGuiIO& io = ImGui::GetIO();
        if (!io.WantCaptureKeyboard && !frame.input.looking) {  // captured, WASD moves the camera
            if (ImGui::IsKeyPressed(ImGuiKey_F)) FrameSelected();
            if (ImGui::IsKeyPressed(ImGuiKey_W)) gizmo.mode = Gizmo::Mode::Translate;
            if (ImGui::IsKeyPressed(ImGuiKey_E)) gizmo.mode = Gizmo::Mode::Rotate;
            if (ImGui::IsKeyPressed(ImGuiKey_Space)) gizmo.local = !gizmo.local;
            if (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_Z)) Undo();
            if (io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_Y)) Redo();
        }
        if (io.KeyCtrl && !io.KeyShift && ImGui::IsKeyPressed(ImGuiKey_S, false)) SaveSelected();
        if (io.KeyCtrl && io.KeyShift && ImGui::IsKeyPressed(ImGuiKey_S, false)) SaveScene(false);
        if (io.KeyCtrl && !io.WantCaptureKeyboard && ImGui::IsKeyPressed(ImGuiKey_D, false)) CopySelected();
        if (frame.closeRequested) Ask(Pending::Quit, frame.time);

        MenuBar(frame);
        UnsavedDialog(frame.time);
        ChangedOnDiskDialog();
        SceneWindow(frame);
        FileWindow(frame);
        Splitter();
        ViewWindow(frame);
        ExportWindow();
        AutoSave(frame.time);
        Publish();
        FrameFromBounds(frame);
        orbit.Update();
        orbit.Fly(frame.input, frame.dt);
        frame.camera = orbit.ToCamera();
        // The view: right of the Scene and Shape windows and above the text editor (there, empty, with nothing selected
        // too, so the view keeps its place). The engine renders the scene into it alone, at its size.
        ImVec2 display = ImGui::GetIO().DisplaySize;
        m_view = {kSideWidth, m_menuHeight, std::max(display.x - kSideWidth, 1.0f), std::max(FileTop() - m_menuHeight, 1.0f)};
        frame.viewport = {m_view.x, m_view.y, m_view.z, m_view.w};
        Outline(frame);
        DrawIcons(frame);
        DrawPreview(frame.camera);
        // The gizmo has the mouse over its handles; elsewhere a click picks.
        bool gizmoMouse = false;
        if (selected >= 0) {
            bool began = false;
            EditorObject& o = objects[selected];
            EditorObject before = o;
            gizmoMouse = gizmo.Update(o.position, o.rotation, frame.camera, m_view, began);
            if (began) {
                std::swap(o, before);
                Remember();
                std::swap(o, before);
            }
        }
        Click(frame, gizmoMouse);
        Sync(frame);
        if (m_quit) frame.close = true;
    }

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
    void Step(std::vector<Snapshot>& from, std::vector<Snapshot>& to) {
        if (from.empty()) return;
        to.push_back({objects, selected, m_revision});
        Snapshot back = std::move(from.back());
        from.pop_back();
        m_revision = back.revision;
        bool same = back.objects.size() == objects.size();
        for (size_t i = 0; same && i < objects.size(); ++i) same = back.objects[i].id == objects[i].id;
        objects = std::move(back.objects);
        selected = std::min(back.selected, (int)objects.size() - 1);
        if (!same) rebuild = true;
    }

    // Does what (a new scene, another scene, quitting) now, or once the "Unsaved changes" dialog has been answered
    // when the scene or a file has changes that are not saved, or the scene is temporary and not empty.
    void Ask(Pending what, float time) {
        m_pending = what;
        if (SceneDirty() || FilesDirty() || (Temporary() && !objects.empty())) m_askUnsaved = true;
        else RunPending(time);
    }

    // A temporary scene left unsaved stays in its folder, but for an empty one, which is removed.
    void RunPending(float time) {
        Pending what = std::exchange(m_pending, Pending::None);
        if (what == Pending::NewScene) {
            NewTemporaryScene();
        } else if (what == Pending::OpenScene) {
            std::string path = AskFile(false, FileKind::Scene);
            if (path.empty()) return;
            std::string left = Temporary() && objects.empty() ? scenePath : std::string();
            if (LoadScene(path, time) && !left.empty() && left != scenePath) {
                std::swap(left, scenePath);  // RemoveIfEmpty looks at the scene it is in
                RemoveIfEmpty();
                std::swap(left, scenePath);
            }
        } else if (what == Pending::Quit) {
            RemoveIfEmpty();
            m_quit = true;
        }
    }

    // Save (the scene, and every file with unsaved edits), Don't save, or Cancel, before what waits goes ahead.
    void UnsavedDialog(float time) {
        if (std::exchange(m_askUnsaved, false)) ImGui::OpenPopup("Unsaved changes");
        ImVec2 display = ImGui::GetIO().DisplaySize;
        ImGui::SetNextWindowPos({display.x * 0.5f, display.y * 0.5f}, ImGuiCond_Appearing, {0.5f, 0.5f});
        if (!ImGui::BeginPopupModal("Unsaved changes", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) return;
        if (Temporary())
            ImGui::Text("The scene is temporary, in %s: Save moves it where you choose.",
                        std::filesystem::path(scenePath).parent_path().string().c_str());
        else if (SceneDirty())
            ImGui::Text("%s has unsaved changes.", SceneName().c_str());
        std::string edited;
        for (const SlimeFile& file : files)
            if (file.Dirty()) edited += (edited.empty() ? "" : ", ") + file.Name();
        if (!edited.empty()) ImGui::Text("Files with unsaved edits: %s", edited.c_str());
        ImGui::Spacing();
        if (ImGui::Button("Save")) {
            ImGui::CloseCurrentPopup();
            bool saved = (!SceneDirty() && !Temporary()) || SaveScene(false);
            for (SlimeFile& file : files)
                if (saved && file.Dirty()) saved = Save(file);
            if (saved) RunPending(time);
            else m_pending = Pending::None;
        }
        ImGui::SameLine();
        if (ImGui::Button("Don't save")) {
            ImGui::CloseCurrentPopup();
            RunPending(time);
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel")) {
            ImGui::CloseCurrentPopup();
            m_pending = Pending::None;
        }
        ImGui::EndPopup();
    }

    // A left click in the view, the button let go where it went down, asks the engine what is under it.
    void Click(Frame& frame, bool gizmoMouse) {
        ImGuiIO& io = ImGui::GetIO();
        if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) m_pressInView = !io.WantCaptureMouse && !gizmoMouse;
        if (ImGui::IsMouseReleased(ImGuiMouseButton_Left)) {
            if (m_pressInView && io.MouseDragMaxDistanceSqr[ImGuiMouseButton_Left] < 16.0f) {
                int icon = IconAt(io.MousePos);
                if (icon >= 0) selected = icon;
                else frame.Pick({io.MousePos.x, io.MousePos.y});
            }
            m_pressInView = false;
        }
    }

    // The selected Object's box, over the frame.
    void Outline(Frame& frame) const {
        if (selected < 0) return;
        std::string tag = Tag(objects[selected].id);
        for (size_t i = 0; i < frame.scene.objects.size() && i < frame.bounds.size(); ++i)
            if (frame.scene.objects[i].name == tag) DrawBox(frame.bounds[i], frame.camera, m_view, IM_COL32(255, 200, 80, 255));
    }

    static constexpr float kSideWidth = 330.0f;
    static constexpr float kSplitterHeight = 6.0f;  // the strip between the view and the text editor that drags
    static constexpr float kMinPaneHeight = 80.0f;  // the least the view or the text editor is left

    // The top of the File window: m_fileHeight from the bottom, always leaving the view and the text editor some height.
    float FileTop() {
        ImVec2 display = ImGui::GetIO().DisplaySize;
        float space = display.y - m_menuHeight;
        m_fileHeight = std::max(std::min(m_fileHeight, space - kMinPaneHeight), std::min(kMinPaneHeight, space));
        return display.y - m_fileHeight;
    }

    SlimeFile* SelectedFile() { return selected >= 0 && objects[selected].IsShape() ? &files[objects[selected].file] : nullptr; }

    void SaveSelected() {
        if (SlimeFile* file = SelectedFile()) Save(*file);
    }

    void CopySelected() {
        if (selected < 0) return;
        Remember();
        EditorObject copy = objects[selected];
        copy.id = m_nextId++;
        copy.name += " copy";
        copy.position = copy.position + float3{1, 0, 0};
        objects.push_back(std::move(copy));
        selected = (int)objects.size() - 1;
        rebuild = true;
    }

    // Asks for the selected Object to be framed, once its box is known (Frame::bounds): at the start, and on F.
    void FrameSelected() { m_framePending = true; }

    // The camera around the selected Object's box, far enough back to see all of it.
    void FrameFromBounds(const Frame& frame) {
        if (!m_framePending || selected < 0) return;
        if (!objects[selected].IsShape()) {
            orbit.target = objects[selected].position;
            orbit.distance = 3.0f;
            m_framePending = false;
            return;
        }
        std::string tag = Tag(objects[selected].id);
        for (size_t i = 0; i < frame.scene.objects.size() && i < frame.bounds.size(); ++i) {
            const Aabb& box = frame.bounds[i];
            if (frame.scene.objects[i].name != tag || !(box.min.x <= box.max.x)) continue;
            float radius = std::max(Length(box.HalfSize()), 0.05f);
            orbit.target = box.Center();
            orbit.distance = 1.15f * radius / std::sin(0.5f * frame.camera.fovY);
            m_framePending = false;
        }
    }

    // The camera around every Object's box, once they are all known: for --preview.
    void FrameAll(const Frame& frame) {
        if (!m_framePending) return;
        Aabb all;
        all.min = float3{1e30f, 1e30f, 1e30f};
        all.max = float3{-1e30f, -1e30f, -1e30f};
        size_t known = 0;
        for (size_t i = 0; i < frame.scene.objects.size() && i < frame.bounds.size(); ++i) {
            const Aabb& box = frame.bounds[i];
            if (!frame.scene.objects[i].shape || !(box.min.x <= box.max.x)) continue;
            all.min = Min(all.min, box.min);
            all.max = Max(all.max, box.max);
            ++known;
        }
        if (known == 0) return;
        float radius = std::max(Length(all.HalfSize()), 0.05f);
        orbit.target = m_previewTarget.value_or(all.Center());
        // --extent, the height the view covers at the target: so far back that it does, in either projection.
        float halfFov = Radians(0.5f * (m_orthographic ? kOrthographicFov : orbit.fovDegrees));
        if (m_previewExtent) {
            orbit.distance = 0.5f * *m_previewExtent / std::tan(halfFov);
        } else if (m_orthographic) {
            // Half the view's height: the box's largest half size seen along an axis, else its radius, and wide
            // enough for the box in a view taller than wide.
            float3 half = all.HalfSize();
            float size = m_alongAxes ? std::max({half.x, half.y, half.z, 0.05f}) : radius;
            ImVec2 display = ImGui::GetIO().DisplaySize;
            float aspect = display.x > 0.0f && display.y > 0.0f ? display.x / display.y : 1.0f;
            orbit.distance = 1.08f * size * std::max(1.0f, 1.0f / aspect) / std::tan(halfFov);
        } else {
            orbit.distance = 1.1f * radius / std::sin(halfFov);
        }
        m_framePending = false;
    }

    // Where a new Object goes: the point the camera orbits, on the ground.
    float3 NewPlace() const { return {orbit.target.x, 0.0f, orbit.target.z}; }

    void AddFromDialog(float time) {
        std::string path = AskFile(false);
        if (path.empty()) return;
        int file = OpenFile(path, time);
        if (file >= 0) AddObject((size_t)file, NewPlace());
    }

    // A new file of a primitive, written in the scene's shapes/ folder, and an Object of it. Its name is one no open
    // file and no file there has, as a shape's module is named like its file.
    void NewFile(float time, Primitive primitive) {
        std::filesystem::path folder = (scenePath.empty() ? std::filesystem::current_path() : std::filesystem::path(scenePath).parent_path()) / "shapes";
        std::string base = primitive == Primitive::Box ? "new_box" : "new_sphere";
        std::string path;
        for (int n = 1; path.empty(); ++n) {
            std::string stem = n == 1 ? base : std::format("{}_{}", base, n);
            std::string candidate = std::filesystem::absolute(folder / (stem + ".slime")).string();
            std::error_code error;
            bool taken = std::filesystem::exists(candidate, error) ||
                         std::any_of(files.begin(), files.end(), [&](const SlimeFile& f) { return std::filesystem::path(f.path).stem() == stem; });
            if (!taken) path = candidate;
        }
        std::error_code error;
        std::filesystem::create_directories(folder, error);
        if (!WriteText(path, NewFileText(path, primitive))) {
            message = path + ": cannot write the file";
            return;
        }
        int file = OpenFile(path, time);
        if (file >= 0) AddObject((size_t)file, NewPlace());
    }

    void MenuBar(Frame& frame) {
        if (!ImGui::BeginMainMenuBar()) return;
        m_menuHeight = ImGui::GetWindowSize().y;
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("New scene")) Ask(Pending::NewScene, frame.time);
            if (ImGui::MenuItem("Open scene...")) Ask(Pending::OpenScene, frame.time);
            if (ImGui::MenuItem("Save scene", "Ctrl+Shift+S")) SaveScene(false);
            if (ImGui::MenuItem("Save scene as...")) SaveScene(true);
            ImGui::Separator();
            if (ImGui::MenuItem("New sphere")) NewFile(frame.time, Primitive::Sphere);
            if (ImGui::MenuItem("New box")) NewFile(frame.time, Primitive::Box);
            if (ImGui::MenuItem("Open file...")) AddFromDialog(frame.time);
            if (ImGui::MenuItem("Save", "Ctrl+S", false, SelectedFile() != nullptr)) SaveSelected();
            if (ImGui::MenuItem("Save all")) {
                for (SlimeFile& file : files)
                    if (file.Dirty()) Save(file);
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Export...", nullptr, showExport)) showExport = !showExport;
            ImGui::Separator();
            if (ImGui::MenuItem("Quit")) Ask(Pending::Quit, frame.time);
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Edit")) {
            if (ImGui::MenuItem("Undo", "Ctrl+Z", false, !m_undo.empty())) Undo();
            if (ImGui::MenuItem("Redo", "Ctrl+Y", false, !m_redo.empty())) Redo();
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("Object")) {
            if (ImGui::MenuItem("Add from file...")) AddFromDialog(frame.time);
            if (ImGui::MenuItem("Add sphere")) NewFile(frame.time, Primitive::Sphere);
            if (ImGui::MenuItem("Add box")) NewFile(frame.time, Primitive::Box);
            if (ImGui::MenuItem("Copy", "Ctrl+D", false, selected >= 0)) CopySelected();
            if (ImGui::MenuItem("Remove", nullptr, false, selected >= 0)) RemoveSelected();
            ImGui::EndMenu();
        }
        if (ImGui::BeginMenu("View")) {
            if (ImGui::MenuItem("Frame selected", "F", false, selected >= 0)) FrameSelected();
            ImGui::Separator();
            // The viewer's shots: front, back, left, right 15 degrees above, and top.
            const std::pair<const char*, float> sides[] = {{"Front", 0.0f}, {"Back", 180.0f}, {"Left", 90.0f}, {"Right", -90.0f}};
            for (const auto& [name, yaw] : sides)
                if (ImGui::MenuItem(name)) {
                    orbit.yaw = Radians(yaw);
                    orbit.pitch = Radians(15.0f);
                }
            if (ImGui::MenuItem("Top")) orbit.pitch = Radians(89.0f);
            ImGui::EndMenu();
        }
        ImGui::TextDisabled("  %s%s", SceneName().c_str(), SceneDirty() ? " *" : "");
        if (frame.compiling) ImGui::TextDisabled("  compiling...");
        ImGui::EndMainMenuBar();
    }

    // The Scene window's height: the top left corner, above the Object window.
    float SceneHeight() const { return std::min(0.35f * (ImGui::GetIO().DisplaySize.y - m_menuHeight), 300.0f); }

    // The Objects, in the top left corner, to select, add and remove.
    void SceneWindow(Frame& frame) {
        ImVec2 display = ImGui::GetIO().DisplaySize;
        ImGui::SetNextWindowPos({0, m_menuHeight});
        ImGui::SetNextWindowSize({kSideWidth, SceneHeight()});
        ImGui::Begin("Scene", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
        if (ImGui::Button("Add")) ImGui::OpenPopup("add");
        if (ImGui::BeginPopup("add")) {
            if (ImGui::BeginMenu("Shape")) {
                if (ImGui::MenuItem("From a .slime file...")) AddFromDialog(frame.time);
                if (ImGui::MenuItem("New sphere")) NewFile(frame.time, Primitive::Sphere);
                if (ImGui::MenuItem("New box")) NewFile(frame.time, Primitive::Box);
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Light")) {
                if (ImGui::MenuItem("Point light")) AddLight(false);
                if (ImGui::MenuItem("Directional light")) AddLight(true);
                ImGui::EndMenu();
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Copy of the selected", "Ctrl+D", false, selected >= 0)) CopySelected();
            ImGui::EndPopup();
        }
        ImGui::SameLine();
        ImGui::BeginDisabled(selected < 0);
        if (ImGui::Button("Remove")) RemoveSelected();
        ImGui::EndDisabled();

        // The list fills the window, and scrolls beyond it.
        ImGui::BeginChild("objects", {0, 0}, ImGuiChildFlags_Borders);
        float iconSize = ImGui::GetTextLineHeight();
        // The camera, the scene's one, which is the view: first, always there.
        {
            ImVec2 row = ImGui::GetCursorScreenPos();
            DrawCameraIcon(ImGui::GetWindowDrawList(), {row.x + 0.5f * iconSize, row.y + 0.5f * iconSize}, iconSize, ImGui::GetColorU32(ImGuiCol_Text));
            ImGui::SetCursorScreenPos({row.x + iconSize + 6.0f, row.y});
            if (ImGui::Selectable("Camera", m_cameraSelected)) {
                m_cameraSelected = true;
                selected = -1;
            }
        }
        for (int i = 0; i < (int)objects.size(); ++i) {
            const EditorObject& o = objects[i];
            ImGui::PushID((int)o.id);
            // The kind's icon, then the name.
            ImVec2 row = ImGui::GetCursorScreenPos();
            DrawKindIcon(ImGui::GetWindowDrawList(), {row.x + 0.5f * iconSize, row.y + 0.5f * iconSize}, iconSize, o,
                         ImGui::GetColorU32(ImGuiCol_Text));
            ImGui::SetCursorScreenPos({row.x + iconSize + 6.0f, row.y});
            if (m_renaming == (int)o.id) {
                // Renamed in place: Enter or a click elsewhere ends it.
                EditorObject& named = objects[i];
                if (m_focusRename) ImGui::SetKeyboardFocusHere();
                m_focusRename = false;
                std::string before = named.name;
                InputText("##name", named.name);
                if (ImGui::IsItemActivated()) {
                    std::swap(named.name, before);
                    Remember();
                    std::swap(named.name, before);
                }
                if (ImGui::IsItemDeactivated()) m_renaming = 0;
                ImGui::PopID();
                continue;
            }
            std::string label = o.name;
            if (o.IsShape()) label += std::string(files[o.file].Dirty() ? " *" : "") + (files[o.file].shape ? "" : "  (not compiled)");
            if (ImGui::Selectable(label.c_str(), i == selected, ImGuiSelectableFlags_AllowDoubleClick)) {
                selected = i;
                if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left)) {
                    m_renaming = (int)o.id;
                    m_focusRename = true;
                }
            }
            ImGui::PopID();
        }
        ImGui::EndChild();
        ImGui::End();
        ObjectWindow(frame);
    }

    // The selected Object, in the bottom left corner: its name, transform and Params, and what the editor has to say.
    void ObjectWindow(const Frame& frame) {
        ImVec2 display = ImGui::GetIO().DisplaySize;
        float top = m_menuHeight + SceneHeight();
        ImGui::SetNextWindowPos({0, top});
        ImGui::SetNextWindowSize({kSideWidth, display.y - top});
        ImGui::Begin("Object", nullptr, ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
        // An Object selected anywhere (a click in the view, a new one) leaves the camera.
        if (selected >= 0) m_cameraSelected = false;
        if (m_cameraSelected) CameraPanel();
        if (selected >= 0) {
            EditorObject& o = objects[selected];
            // Each edit is one step to undo: the state before it is kept as it starts.
            EditorObject before = o;
            bool started = false;
            InputText("Name", o.name);
            started |= ImGui::IsItemActivated();
            ImGui::TextDisabled("%s", KindName(o).c_str());
            ImGui::SeparatorText("Transform");
            ImGui::DragFloat3("Position", &o.position.x, 0.01f, 0, 0, "%.3f m");
            started |= ImGui::IsItemActivated();
            ImGui::DragFloat3("Rotation", &o.rotation.x, 0.5f, 0, 0, "%.1f deg");
            started |= ImGui::IsItemActivated();
            // A light or a camera has no size.
            ImGui::BeginDisabled(!o.IsShape());
            ImGui::DragFloat("Scale", &o.scale, 0.005f, 0.001f, 1000.0f, "%.3f", ImGuiSliderFlags_AlwaysClamp);
            started |= ImGui::IsItemActivated();
            ImGui::EndDisabled();
            if (ImGui::Button("Reset transform")) {
                started = true;
                o.position = {};
                o.rotation = {};
                o.scale = 1.0f;
            }
            ImGui::SeparatorText("Params");
            if (o.kind == SceneObjectType::Light) started |= LightControls(o);
            if (started) {
                std::swap(objects[selected], before);
                Remember();
                std::swap(objects[selected], before);
            }
            if (o.IsShape()) {
                if (files[o.file].shape) ParamControls(o, *files[o.file].shape);
                FileStatus(files[o.file], frame);
            }
        }
        if (!message.empty()) {
            ImGui::Separator();
            ImGui::PushTextWrapPos(0);
            ImGui::TextColored({1.0f, 0.5f, 0.4f, 1.0f}, "%s", message.c_str());
            ImGui::PopTextWrapPos();
            if (ImGui::SmallButton("Dismiss")) message.clear();
        }
        ImGui::End();
    }

    // The camera's name, transform and params, as an Object's: where the view is and which way it looks, which move it,
    // and its field of view, live.
    void CameraPanel() {
        Camera view = orbit.ToCamera();
        std::string name = "Camera";
        ImGui::BeginDisabled();
        InputText("Name", name);
        ImGui::EndDisabled();
        ImGui::TextDisabled("The view");
        ImGui::SeparatorText("Transform");
        float3 position = view.position;
        if (ImGui::DragFloat3("Position", &position.x, 0.01f, 0, 0, "%.3f m")) orbit.target = orbit.target + (position - view.position);
        float3 rotation = FacingRotation(orbit.target - view.position);
        if (ImGui::DragFloat3("Rotation", &rotation.x, 0.5f, 0, 0, "%.1f deg")) {
            // Turned about where it stands.
            rotation.x = std::clamp(rotation.x, -89.0f, 89.0f);
            float3 forward = ForwardOf({rotation.x, rotation.y, 0.0f});
            orbit.yaw = std::atan2(-forward.x, -forward.z);
            orbit.pitch = std::asin(std::clamp(-forward.y, -1.0f, 1.0f));
            orbit.target = view.position + forward * orbit.distance;
        }
        ImGui::SeparatorText("Params");
        ImGui::DragFloat("Field of view", &orbit.fovDegrees, 0.2f, 5.0f, 150.0f, "%.1f deg", ImGuiSliderFlags_AlwaysClamp);
    }

    // What an Object is, under its name: a shape's file, or the kind of light.
    std::string KindName(const EditorObject& o) const {
        if (o.IsShape()) return files[o.file].Name();
        return o.light.directional ? "Directional light" : "Point light";
    }

    // A light's params; true when an edit starts, for undo. Its kind changing makes the scene again.
    bool LightControls(EditorObject& o) {
        SceneLight& l = o.light;
        bool started = false;
        int kind = l.directional ? 1 : 0;
        const char* kinds[] = {"Point", "Directional"};
        if (ImGui::Combo("Kind", &kind, kinds, 2)) {
            l.directional = kind == 1;
            started = rebuild = true;
        }
        ImGui::ColorEdit3("Color", &l.color.x);
        started |= ImGui::IsItemActivated();
        ImGui::DragFloat("Intensity", &l.intensity, 0.05f, 0.0f, 1000.0f, "%.2f", ImGuiSliderFlags_AlwaysClamp);
        started |= ImGui::IsItemActivated();
        if (!l.directional) {
            ImGui::DragFloat("Range", &l.range, 0.05f, 0.1f, 1000.0f, "%.2f m", ImGuiSliderFlags_AlwaysClamp);
            started |= ImGui::IsItemActivated();
            ImGui::DragFloat("Bulb radius", &l.radius, 0.002f, 0.0f, 5.0f, "%.3f m", ImGuiSliderFlags_AlwaysClamp);
            started |= ImGui::IsItemActivated();
        }
        started |= ImGui::Checkbox("Shadows", &l.shadows);
        return started;
    }

    // A light where the camera looks, 2 m above it; a directional one shining down and ahead.
    void AddLight(bool directional) {
        Remember();
        EditorObject o;
        o.id = m_nextId++;
        o.kind = SceneObjectType::Light;
        o.light.directional = directional;
        o.name = directional ? "sun" : "light";
        o.position = orbit.target + float3{0, 2, 0};
        if (directional) o.rotation = {50, 30, 0};
        objects.push_back(std::move(o));
        selected = (int)objects.size() - 1;
        rebuild = true;
    }

    // The lights' icons over the view, where they stand (a directional light's with a line the way it shines), and
    // where each landed, for a click to pick.
    void DrawIcons(const Frame& frame) {
        m_icons.clear();
        Projector projector(frame.camera, m_view);
        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        for (int i = 0; i < (int)objects.size(); ++i) {
            const EditorObject& o = objects[i];
            if (o.IsShape()) continue;
            ImVec2 p;
            if (!projector.Pixel(o.position, p)) continue;
            if (p.x < m_view.x || p.y < m_view.y || p.x > m_view.x + m_view.z || p.y > m_view.y + m_view.w) continue;
            ImU32 color = i == selected ? IM_COL32(255, 200, 80, 255) : IM_COL32(235, 235, 235, 235);
            if (o.light.directional)
                projector.Line(draw, o.position, o.position + ForwardOf(o.rotation) * 0.6f, color, 1.5f);
            draw->AddCircleFilled(p, 13.0f, IM_COL32(20, 20, 20, 160));
            DrawKindIcon(draw, p, 18.0f, o, color);
            m_icons.push_back({i, p});
        }
    }

    // The light whose icon is under the mouse, or -1.
    int IconAt(ImVec2 mouse) const {
        for (const auto& [index, p] : m_icons)
            if (PixelLength({mouse.x - p.x, mouse.y - p.y}) <= 13.0f) return index;
        return -1;
    }

    // Find (Ctrl+F): the next place the text holds what is asked for, from the cursor, wrapping around, selected. Go to
    // line (Ctrl+G): the cursor to the start of a line.
    void FindAndLine(SlimeFile& file) {
        ImGuiIO& io = ImGui::GetIO();
        bool editorFocused = ImGui::IsWindowFocused(ImGuiFocusedFlags_ChildWindows);
        if (editorFocused && io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_F, false)) m_showFind = m_focusBox = true, m_showLine = false;
        if (editorFocused && io.KeyCtrl && ImGui::IsKeyPressed(ImGuiKey_G, false)) m_showLine = m_focusBox = true, m_showFind = false;
        TextEditor& editor = *file.editor;
        if (m_showFind) {
            ImGui::SetNextItemWidth(200);
            if (std::exchange(m_focusBox, false)) ImGui::SetKeyboardFocusHere();
            bool next = ImGui::InputText("##find", m_find.data(), m_find.capacity() + 1,
                                         ImGuiInputTextFlags_CallbackResize | ImGuiInputTextFlags_EnterReturnsTrue, ResizeCallback, &m_find);
            ImGui::SameLine();
            next |= ImGui::SmallButton("Next");
            ImGui::SameLine();
            if (ImGui::SmallButton("x##find")) m_showFind = false;
            if (next && !m_find.empty()) FindNext(editor);
        }
        if (m_showLine) {
            ImGui::SetNextItemWidth(120);
            if (std::exchange(m_focusBox, false)) ImGui::SetKeyboardFocusHere();
            bool go = ImGui::InputInt("Line", &m_line, 0, 0, ImGuiInputTextFlags_EnterReturnsTrue);
            ImGui::SameLine();
            go |= ImGui::SmallButton("Go");
            ImGui::SameLine();
            if (ImGui::SmallButton("x##line")) m_showLine = false;
            if (go) {
                int line = std::clamp(m_line, 1, std::max(editor.GetTotalLines(), 1)) - 1;
                editor.SetCursorPosition({line, 0});
                m_showLine = false;
            }
        }
    }

    // Selects the next place the editor's text holds m_find, after the cursor, wrapping around.
    void FindNext(TextEditor& editor) const {
        std::vector<std::string> lines = editor.GetTextLines();
        TextEditor::Coordinates cursor = editor.GetCursorPosition();
        int start = cursor.mLine, total = (int)lines.size();
        for (int k = 0; k <= total; ++k) {
            int line = (start + k) % std::max(total, 1);
            size_t from = 0;
            // On the cursor's line, from the cursor, which a find leaves at the end of what it found (columns count tabs
            // as the editor shows them; Slime files have none).
            if (k == 0) from = (size_t)cursor.mColumn;
            if (line >= total || from > lines[line].size()) continue;
            size_t at = lines[line].find(m_find, from);
            if (at == std::string::npos) continue;
            TextEditor::Coordinates begin(line, (int)at), end(line, (int)(at + m_find.size()));
            editor.SetCursorPosition(end);
            editor.SetSelection(begin, end);
            return;
        }
    }

    // Meshes what the settings say; with path, writes it too.
    // On a thread of its own (ShapeProbe has a device of its own), so the window goes on drawing; ExportDone takes
    // the result once it is ready.
    void RunExport(const std::string& path) {
        if (m_exporting.valid()) return;
        std::vector<ExportItem> items = ExportItems();
        if (items.empty()) {
            exportMessage = exportScene ? "No Object has compiled." : "Select an Object that has compiled.";
            return;
        }
        m_exportPath = path;
        m_exportProgress = std::make_shared<std::atomic<float>>(0.0f);
        m_exporting = std::async(std::launch::async, [items = std::move(items), settings = exportSettings, path, options = exportOptions,
                                                      progress = m_exportProgress] {
            return Export(items, settings, path, [&](float done) { progress->store(done); }, options);
        });
        exportMessage = path.empty() ? "Meshing..." : "Meshing and writing...";
    }

    void ExportDone() {
        if (!m_exporting.valid() || m_exporting.wait_for(std::chrono::seconds(0)) != std::future_status::ready) return;
        exported = m_exporting.get();
        showPreview = exported.error.empty();
        if (!exported.error.empty()) exportMessage = exported.error;
        else exportMessage = std::format("{} triangles{}", exported.triangles, m_exportPath.empty() ? "" : ", written to " + m_exportPath);
    }

    // The export settings, in the bottom right corner of the view; closed, a button there opens them.
    void ExportWindow() {
        ExportDone();
        ImVec2 display = ImGui::GetIO().DisplaySize;
        ImGui::SetNextWindowPos({display.x - 10.0f, FileTop() - 10.0f}, ImGuiCond_Always, {1.0f, 1.0f});
        if (!showExport) {
            ImGui::SetNextWindowBgAlpha(0.75f);
            ImGui::Begin("##export button", nullptr,
                         ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                             ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
            if (ImGui::Button("Export")) showExport = true;
            ImGui::End();
            return;
        }
        if (!ImGui::Begin("Export", &showExport,
                          ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
                              ImGuiWindowFlags_NoSavedSettings)) {
            ImGui::End();
            return;
        }
        // A change to the settings is a change to the scene's file.
        auto state = [&] {
            return std::tuple(exportScene, exportSettings.voxel, exportSettings.padding, exportSettings.cells, exportOptions.triangles,
                              exportOptions.keep, exportOptions.error);
        };
        auto before = state();
        int scope = exportScene ? 1 : 0;
        ImGui::RadioButton("Selected Object", &scope, 0);
        ImGui::SameLine();
        ImGui::RadioButton("Whole scene", &scope, 1);
        exportScene = scope == 1;
        float millimeters = exportSettings.voxel * 1000.0f;
        if (ImGui::DragFloat("Voxel", &millimeters, 0.05f, 0.1f, 100.0f, "%.2f mm", ImGuiSliderFlags_Logarithmic | ImGuiSliderFlags_AlwaysClamp))
            exportSettings.voxel = millimeters / 1000.0f;
        ImGui::DragFloat("Padding", &exportSettings.padding, 0.001f, 0.0f, 1.0f, "%.3f m", ImGuiSliderFlags_AlwaysClamp);
        int cells = (int)exportSettings.cells;
        if (ImGui::SliderInt("Brick cells", &cells, 4, 16)) exportSettings.cells = (uint32_t)cells;
        ImGui::TextDisabled("In each shape's own meters; at most %u cells along a side.", exportSettings.maxCells);
        int triangles = (int)exportOptions.triangles;
        if (ImGui::InputInt("Triangles", &triangles, 1000, 10000)) exportOptions.triangles = (uint32_t)std::max(triangles, 0);
        ImGui::SetItemTooltip("The most triangles a mesh keeps, about; 0 for no limit.");
        float keep = exportOptions.keep * 100.0f;
        if (ImGui::SliderFloat("Keep", &keep, 1.0f, 100.0f, "%.0f%% of the triangles", ImGuiSliderFlags_AlwaysClamp)) exportOptions.keep = keep / 100.0f;
        ImGui::BeginDisabled(exportOptions.keep >= 1.0f && exportOptions.triangles == 0);
        float error = exportOptions.error * 100.0f;
        if (ImGui::DragFloat("Most error", &error, 0.01f, 0.01f, 10.0f, "%.2f%% of the size", ImGuiSliderFlags_AlwaysClamp))
            exportOptions.error = error / 100.0f;
        ImGui::EndDisabled();
        if (state() != before) m_exportChanged = true;
        bool busy = m_exporting.valid();
        ImGui::BeginDisabled(busy);
        if (ImGui::Button("Preview")) RunExport({});
        ImGui::SameLine();
        if (ImGui::Button("Export .glb...")) {
            std::string path = AskFile(true, FileKind::Glb);
            if (!path.empty()) RunExport(path);
        }
        ImGui::EndDisabled();
        ImGui::Checkbox("Show the mesh", &showPreview);
        if (!exportMessage.empty()) {
            ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + 340);
            ImGui::TextColored(exported.error.empty() ? ImVec4{0.7f, 0.9f, 0.7f, 1} : ImVec4{1.0f, 0.5f, 0.4f, 1}, "%s", exportMessage.c_str());
            ImGui::PopTextWrapPos();
        }
        if (busy) ImGui::ProgressBar(m_exportProgress->load(), {-1, 0});
        ImGui::End();
    }

    // The last mesh made, as lines over the frame: at most kPreviewTriangles of it, spread over all of it.
    void DrawPreview(const Camera& camera) const {
        constexpr size_t kPreviewTriangles = 60000;
        if (!showPreview || exported.meshes.empty()) return;
        Projector projector(camera, m_view);
        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        size_t total = std::max<size_t>(exported.triangles, 1);
        size_t step = std::max<size_t>(1, total / kPreviewTriangles);
        for (size_t i = 0; i < exported.meshOfItem.size(); ++i) {
            const TriangleMesh& mesh = exported.meshes[exported.meshOfItem[i]];
            const Transform& t = exported.transforms[i];
            for (size_t k = 0; k + 2 < mesh.indices.size(); k += 3 * step) {
                float3 a = t.Apply(mesh.positions[mesh.indices[k]]);
                float3 b = t.Apply(mesh.positions[mesh.indices[k + 1]]);
                float3 c = t.Apply(mesh.positions[mesh.indices[k + 2]]);
                projector.Line(draw, a, b, IM_COL32(120, 220, 255, 60), 1.0f);
                projector.Line(draw, b, c, IM_COL32(120, 220, 255, 60), 1.0f);
                projector.Line(draw, c, a, IM_COL32(120, 220, 255, 60), 1.0f);
            }
        }
    }

    // The clock, in place of a time Param's drag: play or pause, scrub (which pauses), back to 0. Not a change to undo
    // or to save: every Object's time follows it.
    void TimeControls() {
        if (ImGui::Button(playing ? "Pause" : "Play", {ImGui::GetFrameHeight() * 2.5f, 0})) playing = !playing;
        ImGui::SameLine();
        ImGui::SetNextItemWidth(ImGui::CalcItemWidth() - ImGui::GetItemRectSize().x - ImGui::GetStyle().ItemSpacing.x);
        if (ImGui::DragFloat("##clock", &clock, 0.01f, 0.0f, 0.0f, "%.2f s")) playing = false;
        ImGui::SameLine(0, ImGui::GetStyle().ItemInnerSpacing.x);
        ImGui::TextUnformatted("time");
        if (clock != 0.0f) {
            ImGui::SameLine();
            if (ImGui::SmallButton("reset")) clock = 0.0f;
        }
    }

    void ParamControls(EditorObject& o, const Shape& shape) {
        // Each edit is one step to undo, as the transform's are.
        EditorObject before = o;
        bool started = false;
        ShapeParams values = ValuesOf(o, shape);
        for (const auto& [field, type] : shape.ParamTypes()) {
            ImGui::PushID(field.c_str());
            auto it = values.find(field);
            if (it == values.end()) {
                ImGui::PopID();
                continue;
            }
            if (field == "time" && type == "float") {
                TimeControls();
                ImGui::PopID();
                continue;
            }
            ParamValue value = it->second;
            const ParamValue& standard = shape.ParamDefaults().at(field);
            bool changed = false;
            if (type == "uint") {
                bool on = value.v[0] != 0.0f;
                changed = ImGui::Checkbox(field.c_str(), &on);
                value.v[0] = on ? 1.0f : 0.0f;
            } else if (type == "int") {
                int n = (int)std::lround(value.v[0]);
                changed = ImGui::DragInt(field.c_str(), &n, 0.1f);
                value.v[0] = (float)n;
            } else {
                // Unbounded, at a speed from the default's size.
                float size = 0.0f;
                for (uint32_t c = 0; c < standard.count; ++c) size = std::max(size, std::abs(standard.v[c]));
                float speed = std::max(size, 0.1f) * 0.005f;
                changed = ImGui::DragScalarN(field.c_str(), ImGuiDataType_Float, value.v, (int)value.count, speed, nullptr, nullptr, "%.3f");
            }
            started |= ImGui::IsItemActivated();
            if (changed) o.params[field] = value;
            if (!(value == standard)) {
                ImGui::SameLine();
                if (ImGui::SmallButton("reset")) {
                    started = true;
                    o.params.erase(field);
                }
            }
            ImGui::PopID();
        }
        if (shape.ParamTypes().empty()) {
            ImGui::TextDisabled("The shape has no Params.");
        } else if (ImGui::SmallButton("Reset all")) {
            started = true;
            o.params.clear();
        }
        if (started) {
            std::swap(o, before);
            Remember();
            std::swap(o, before);
        }
    }

    // What the view shows, in its top right corner: the quick preview, the rendered image, or one of the renderer's
    // debug views.
    void ViewWindow(Frame& frame) {
        ImGui::SetNextWindowPos({ImGui::GetIO().DisplaySize.x - 10.0f, m_menuHeight + 10.0f}, ImGuiCond_Always, {1.0f, 0.0f});
        ImGui::SetNextWindowBgAlpha(0.75f);
        ImGui::Begin("##view", nullptr,
                     ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
                         ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
        ImGui::SetNextItemWidth(160.0f);
        if (ImGui::BeginCombo("##view", ViewName(frame.view))) {
            // Preview and Rendered first, then the debug views.
            auto item = [&](uint32_t view) {
                if (ImGui::Selectable(ViewName(view), view == frame.view)) frame.view = view;
            };
            item(kViewPreview);
            item(kViewLit);
            ImGui::Separator();
            for (uint32_t i = 0; i < kViewCount; ++i)
                if (i != kViewPreview && i != kViewLit) item(i);
            ImGui::EndCombo();
        }
        ImGui::End();
    }

    // The line between the view and the text editor: dragged, it moves, and the text editor takes the height below it.
    void Splitter() {
        ImVec2 display = ImGui::GetIO().DisplaySize;
        float top = FileTop();
        ImGui::SetNextWindowPos({kSideWidth, top - 0.5f * kSplitterHeight});
        ImGui::SetNextWindowSize({display.x - kSideWidth, kSplitterHeight});
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
        ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, {1, 1});
        ImGui::Begin("##splitter", nullptr,
                     ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoSavedSettings |
                         ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoNav);
        ImGui::PopStyleVar(2);
        ImGui::InvisibleButton("##drag", {display.x - kSideWidth, kSplitterHeight});
        bool active = ImGui::IsItemActive(), hovered = ImGui::IsItemHovered();
        if (active) m_fileHeight -= ImGui::GetIO().MouseDelta.y;
        if (active || hovered) ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeNS);
        ImGuiCol color = active ? ImGuiCol_SeparatorActive : hovered ? ImGuiCol_SeparatorHovered : ImGuiCol_Separator;
        ImGui::GetWindowDrawList()->AddLine({kSideWidth, top}, {display.x, top}, ImGui::GetColorU32(color), active || hovered ? 3.0f : 1.0f);
        ImGui::End();
    }

    // The selected Object's file, right of the Scene and Shape windows and under the view: its text alone, no title and
    // no frame.
    void FileWindow(Frame& frame) {
        ImVec2 display = ImGui::GetIO().DisplaySize;
        float top = FileTop();
        ImGui::SetNextWindowPos({kSideWidth, top});
        ImGui::SetNextWindowSize({display.x - kSideWidth, display.y - top});
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {0, 0});
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::Begin("File", nullptr,
                     ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse |
                         ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoBringToFrontOnFocus);
        ImGui::PopStyleVar(2);
        SlimeFile* file = SelectedFile();
        if (!file) {
            ImGui::End();
            return;
        }
        FindAndLine(*file);
        file->editor->Render("##text", {-1, -1}, false);
        if (file->editor->IsTextChanged()) {
            file->text = file->editor->GetText();
            file->stale = true;
            file->editedAt = frame.time;
        }
        ImGui::End();
    }

    // What the selected Object's file has to say, under the Object window's controls: its error (a click puts the text
    // editor's cursor there), the engine's compile error, its warnings; or that it compiled. A * marks unsaved edits.
    void FileStatus(SlimeFile& file, const Frame& frame) {
        ImGui::SeparatorText(file.Dirty() ? "File *" : "File");
        ImGui::PushTextWrapPos(0);
        if (!file.error.empty()) {
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4{1.0f, 0.5f, 0.4f, 1.0f});
            if (ImGui::Selectable(file.error.c_str()) && file.errorLine > 0)
                file.editor->SetCursorPosition({(int)file.errorLine - 1, (int)std::max(file.errorColumn, 1u) - 1});
            ImGui::PopStyleColor();
        }
        if (!frame.compileError.empty()) ImGui::TextColored({1.0f, 0.5f, 0.4f, 1.0f}, "%s", frame.compileError.c_str());
        for (const std::string& w : file.warnings) ImGui::TextColored({0.95f, 0.8f, 0.4f, 1.0f}, "%s", w.c_str());
        if (file.error.empty() && frame.compileError.empty() && file.warnings.empty())
            ImGui::TextDisabled(frame.compiling ? "Compiling..." : file.stale ? "Edited" : "Compiled");
        ImGui::PopTextWrapPos();
    }
};

}  // namespace

// Writes path's mesh to glb, with no window: the slots coloured from the palette. Returns the process's exit code.
// --info prints a table: a name, then its value, one to a row; a value of several lines takes a row each, its name on
// the first.
void Row(const char* name, const std::string& value) { printf("%-16s%s\n", name, value.c_str()); }
void Rows(const char* name, const std::vector<std::string>& values) {
    if (values.empty()) Row(name, "none");
    for (size_t i = 0; i < values.size(); ++i) Row(i == 0 ? name : "", values[i]);
}

// --info: a scene file's facts, for an agent to find its way, its Objects being in the file itself: where it and its
// parts are, how many Objects of each kind, the files' errors and warnings, and the .slime files in its folder that no
// Object uses yet.
void PrintScene(const std::string& path) {
    namespace fs = std::filesystem;
    Row("Scene path", std::format("\"{}\"", fs::absolute(path).string()));
    Editor editor;
    if (!editor.LoadScene(path, 0.0f)) {
        Row("Error", editor.message);
        return;
    }
    fs::path folder = fs::path(editor.scenePath).parent_path();
    Row("Temporary", editor.Temporary() ? "yes: saving it moves its folder, and these paths stop working; run --info again" : "no");
    Row("Shapes folder", std::format("\"{}\"", (folder / "shapes").string()));
    size_t lights = 0;
    for (const EditorObject& o : editor.objects)
        if (!o.IsShape()) ++lights;
    Row("Objects", std::to_string(editor.objects.size()));
    Row("Shapes", std::to_string(editor.objects.size() - lights));
    Row("Lights", std::to_string(lights));
    Row("Shape files", std::to_string(editor.files.size()));
    auto shown = [&](const std::string& file) {
        fs::path relative = fs::path(file).lexically_relative(folder);
        return (relative.empty() || *relative.begin() == ".." ? fs::path(file) : relative).generic_string();
    };
    std::vector<std::string> errors, warnings, unused;
    for (const SlimeFile& file : editor.files) {
        if (!file.error.empty()) errors.push_back(file.error);
        for (const std::string& warning : file.warnings) warnings.push_back(shown(file.path) + ": " + warning);
    }
    // What reading the scene warned of, but the files' errors.
    std::istringstream lines(editor.message);
    for (std::string line; std::getline(lines, line);)
        if (std::none_of(editor.files.begin(), editor.files.end(), [&](const SlimeFile& f) { return !f.error.empty() && line.ends_with(f.error); }))
            warnings.push_back(line);
    std::error_code error;
    for (const fs::directory_entry& entry : fs::recursive_directory_iterator(folder, error)) {
        if (entry.path().extension() != ".slime") continue;
        fs::path absolute = fs::absolute(entry.path()).lexically_normal();
        if (std::none_of(editor.files.begin(), editor.files.end(), [&](const SlimeFile& f) { return fs::path(f.path).lexically_normal() == absolute; }))
            unused.push_back(shown(absolute.string()));
    }
    Rows("Errors", errors);
    Rows("Warnings", warnings);
    Rows("Unused files", unused);
}

// --info: the scene file named, or with none the scene of each editor running, a blank line between them; a file under
// OpenEditors() whose process has ended is removed.
int PrintInfo(const std::string& sceneFile) {
    Row("Program", std::format("\"{}\"", ProgramPath()));
    if (!sceneFile.empty()) {
        PrintScene(sceneFile);
        return 0;
    }
    size_t running = 0;
    std::error_code error;
    for (const std::filesystem::directory_entry& entry : std::filesystem::directory_iterator(OpenEditors(), error)) {
        DWORD process = (DWORD)strtoul(entry.path().stem().string().c_str(), nullptr, 10);
        if (process == 0 || !Running(process)) {
            std::filesystem::remove(entry.path(), error);
            continue;
        }
        printf("\n");
        Row("Process id", std::to_string(process));
        PrintScene(ReadText(entry.path().string()));
        ++running;
    }
    if (running == 0) Row("Editors", "none running: ask the user to open the Slime editor, or name a scene: --info scene.json");
    return 0;
}

int ExportFile(const std::string& path, const std::string& glb, float voxel, float keep, uint32_t triangles) {
    std::vector<std::string> warnings;
    try {
        Shape shape = Shape::FromSlimeText(std::filesystem::absolute(path).string(), ReadText(path), &warnings);
        for (const std::string& w : warnings) fprintf(stderr, "%s\n", w.c_str());
        ExportItem item = {std::filesystem::path(path).stem().string(), shape, shape.ParamDefaults(), Transform{}, {}};
        for (const std::string& slot : shape.MaterialSlots()) item.colors[slot] = kPalette[item.colors.size() % std::size(kPalette)];
        MeshSettings settings;
        settings.voxel = voxel;
        ExportOptions options;
        options.keep = keep;
        options.triangles = triangles;
        ExportResult result = Export({item}, settings, glb, [](float done) { printf("\rMeshing %3.0f%%", done * 100.0f); }, options);
        printf("\n");
        if (!result.error.empty()) {
            fprintf(stderr, "%s\n", result.error.c_str());
            return 1;
        }
        printf("%s: %zu triangles\n", glb.c_str(), result.triangles);
        return 0;
    } catch (const ShapeError& error) {
        fprintf(stderr, "%s\n", error.what());
        return 1;
    }
}

// Writes a scene file's Objects to glb, with no window, at the scene's export settings or the ones given: the slots
// coloured from the palette. Returns the process's exit code.
int ExportScene(const std::string& path, const std::string& glb, std::optional<float> voxel, std::optional<float> keep,
                std::optional<uint32_t> triangles) {
    Editor editor;
    if (!editor.LoadScene(path, 0.0f)) {
        fprintf(stderr, "%s\n", editor.message.c_str());
        return 1;
    }
    if (!editor.message.empty()) fprintf(stderr, "%s\n", editor.message.c_str());
    editor.exportScene = true;
    if (voxel) editor.exportSettings.voxel = *voxel;
    if (keep) editor.exportOptions.keep = *keep;
    if (triangles) editor.exportOptions.triangles = *triangles;
    std::vector<ExportItem> items = editor.ExportItems();
    if (items.empty()) {
        fprintf(stderr, "%s: no Object has compiled\n", path.c_str());
        return 1;
    }
    ExportResult result = Export(items, editor.exportSettings, glb, [](float done) { printf("\rMeshing %3.0f%%", done * 100.0f); }, editor.exportOptions);
    printf("\n");
    if (!result.error.empty()) {
        fprintf(stderr, "%s\n", result.error.c_str());
        return 1;
    }
    printf("%s: %zu Objects, %zu triangles\n", glb.c_str(), items.size(), result.triangles);
    return 0;
}

// The .bmp at from written as a .png at to, by the Windows Imaging Component; false, and to left as it was, when it fails.
static bool SavePng(const std::filesystem::path& from, const std::filesystem::path& to) {
    bool com = SUCCEEDED(CoInitializeEx(nullptr, COINIT_MULTITHREADED));
    bool ok = false;
    {
        Microsoft::WRL::ComPtr<IWICImagingFactory> factory;
        Microsoft::WRL::ComPtr<IWICBitmapDecoder> decoder;
        Microsoft::WRL::ComPtr<IWICBitmapFrameDecode> source;
        Microsoft::WRL::ComPtr<IWICStream> stream;
        Microsoft::WRL::ComPtr<IWICBitmapEncoder> encoder;
        Microsoft::WRL::ComPtr<IWICBitmapFrameEncode> frame;
        std::filesystem::path temp = to;
        temp += ".part";
        ok = SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) &&
             SUCCEEDED(factory->CreateDecoderFromFilename(from.c_str(), nullptr, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &decoder)) &&
             SUCCEEDED(decoder->GetFrame(0, &source)) && SUCCEEDED(factory->CreateStream(&stream)) &&
             SUCCEEDED(stream->InitializeFromFilename(temp.c_str(), GENERIC_WRITE)) &&
             SUCCEEDED(factory->CreateEncoder(GUID_ContainerFormatPng, nullptr, &encoder)) &&
             SUCCEEDED(encoder->Initialize(stream.Get(), WICBitmapEncoderNoCache)) && SUCCEEDED(encoder->CreateNewFrame(&frame, nullptr)) &&
             SUCCEEDED(frame->Initialize(nullptr)) && SUCCEEDED(frame->WriteSource(source.Get(), nullptr)) && SUCCEEDED(frame->Commit()) &&
             SUCCEEDED(encoder->Commit());
        frame.Reset();
        encoder.Reset();
        stream.Reset();
        std::error_code error;
        if (ok) std::filesystem::rename(temp, to, error);
        if (!ok || error) std::filesystem::remove(temp, error);
        ok = ok && !error;
    }
    if (com) CoUninitialize();
    return ok;
}

// A comma-separated list of angles in degrees, as --yaw and --pitch take them: 0,90,180.
static std::vector<float> Angles(const char* text) {
    std::vector<float> angles;
    for (const char* at = text; *at;) {
        char* end = nullptr;
        float angle = strtof(at, &end);
        if (end == at) return {};
        angles.push_back(angle);
        at = *end == ',' ? end + 1 : end;
        if (*end && *end != ',') return {};
    }
    return angles;
}

// A view's name for --mode: the view menu's, in lower case with dashes for spaces ("material-ids").
std::string ModeName(uint32_t view) {
    std::string name = ViewName(view);
    for (char& c : name) c = c == ' ' ? '-' : (char)std::tolower((unsigned char)c);
    return name;
}

// Every --mode, as the usage lists them: preview and rendered first, as the view menu has them.
std::string PreviewModes() {
    std::string modes = ModeName(kViewPreview) + "|" + ModeName(kViewLit);
    for (uint32_t i = 0; i < kViewCount; ++i)
        if (i != kViewPreview && i != kViewLit) modes += "|" + ModeName(i);
    return modes;
}

int main(int argc, char** argv) {
    // The first .slime file on the command line, if any, and the first scene file (.json), if any.
    std::string first, sceneFile, glb, preview;
    bool info = false;
    std::optional<float> voxel, keep;
    std::optional<uint32_t> triangles;
    std::vector<float> yaws = {35.0f}, pitches = {25.0f};
    uint32_t framesPerSide = 30;
    std::optional<float3> target;
    std::optional<float> extent;
    std::string mode = "rendered", from, projection = "perspective";
    // Anything else on the command line is an error, not ignored: a mistyped --preview would otherwise open the editor's
    // window on a new scene, as agents checking their work found.
    static const char* const kValued[] = {"--export", "--voxel", "--keep",  "--triangles", "--preview",    "--yaw",   "--pitch",
                                          "--target", "--frames", "--mode", "--from",      "--projection", "--extent"};
    for (int i = 1; i < argc; ++i) {
        bool valued = AppOptionValues(argv[i]) == 1 ||
                      std::any_of(std::begin(kValued), std::end(kValued), [&](const char* name) { return strcmp(argv[i], name) == 0; });
        if (valued && i + 1 == argc) {
            fprintf(stderr, "%s: needs a value after it\n", argv[i]);
            return 2;
        }
        std::string extension = std::filesystem::path(argv[i]).extension().string();
        if (strcmp(argv[i], "--export") == 0) glb = argv[++i];
        else if (strcmp(argv[i], "--voxel") == 0) voxel = (float)atof(argv[++i]);
        else if (strcmp(argv[i], "--keep") == 0) keep = std::clamp((float)atof(argv[++i]), 0.01f, 1.0f);
        else if (strcmp(argv[i], "--triangles") == 0) triangles = (uint32_t)std::max(atoi(argv[++i]), 0);
        else if (strcmp(argv[i], "--preview") == 0) preview = argv[++i];
        else if (strcmp(argv[i], "--info") == 0) info = true;
        else if (strcmp(argv[i], "--yaw") == 0) yaws = Angles(argv[++i]);
        else if (strcmp(argv[i], "--pitch") == 0) pitches = Angles(argv[++i]);
        else if (strcmp(argv[i], "--target") == 0) {
            float3 t;
            if (sscanf_s(argv[++i], "%f,%f,%f", &t.x, &t.y, &t.z) != 3) {
                fprintf(stderr, "--target %s: three numbers, x,y,z\n", argv[i]);
                return 2;
            }
            target = t;
        } else if (strcmp(argv[i], "--distance") == 0) {
            fprintf(stderr, "--distance: replaced by --extent meters, the height the view covers at --target, in either projection\n");
            return 2;
        } else if (strcmp(argv[i], "--frames") == 0) framesPerSide = (uint32_t)std::max(atoi(argv[++i]), 1);
        else if (strcmp(argv[i], "--mode") == 0) mode = argv[++i];
        else if (strcmp(argv[i], "--from") == 0) from = argv[++i];
        else if (strcmp(argv[i], "--projection") == 0) projection = argv[++i];
        else if (strcmp(argv[i], "--extent") == 0) extent = std::max((float)atof(argv[++i]), 0.01f);
        else if (int values = AppOptionValues(argv[i]); values >= 0) i += values;
        else if (argv[i][0] == '-') {
            fprintf(stderr, "%s: not an option of the editor%s\n", argv[i], strchr(argv[i], '=') ? " (a value goes after a space, not '=')" : "");
            return 2;
        } else if (extension == ".slime" && first.empty()) first = argv[i];
        else if (extension == ".json" && sceneFile.empty()) sceneFile = argv[i];
        else {
            fprintf(stderr, "%s: not an option, nor the one .slime file or scene file (.json) the editor takes\n", argv[i]);
            return 2;
        }
    }
    if (info) return PrintInfo(sceneFile);
    if (!glb.empty()) {
        if (!sceneFile.empty()) return ExportScene(sceneFile, glb, voxel, keep, triangles);
        if (first.empty()) {
            fprintf(stderr, "usage: editor shape.slime|scene.json --export shape.glb [--voxel meters] [--triangles n] [--keep share]\n");
            return 2;
        }
        return ExportFile(first, glb, voxel.value_or(MeshSettings().voxel), keep.value_or(1.0f), triangles.value_or(ExportOptions().triangles));
    }
    std::string previewKind = std::filesystem::path(preview).extension().string();
    if (!preview.empty() && ((first.empty() && sceneFile.empty()) || (previewKind != ".bmp" && previewKind != ".png"))) {
        fprintf(stderr, "usage: editor shape.slime|scene.json --preview image.bmp|image.png [--yaw degrees] [--pitch degrees] "
                        "[--from front,back,left,right,top,bottom] [--projection perspective|orthographic] [--mode %s] "
                        "[--target x,y,z] [--extent meters] [--frames n] [--size WxH]\n",
                        PreviewModes().c_str());
        return 2;
    }
    // The view, by the name the editor's view menu gives it, in lower case with dashes for spaces.
    uint32_t view = kViewCount;
    for (uint32_t i = 0; i < kViewCount; ++i)
        if (ModeName(i) == mode) view = i;
    if (!preview.empty() && view == kViewCount) {
        fprintf(stderr, "--mode %s: not one of %s\n", mode.c_str(), PreviewModes().c_str());
        return 2;
    }
    bool orthographic = projection == "orthographic";
    if (!preview.empty() && !orthographic && projection != "perspective") {
        fprintf(stderr, "--projection %s: perspective or orthographic\n", projection.c_str());
        return 2;
    }
    // --from: sides by name, in place of --yaw and --pitch. Left is the shape's own, +X, as front is +Z.
    std::vector<std::string> fromNames;
    if (!from.empty()) {
        bool angles = false;
        for (int i = 1; i < argc; ++i) angles = angles || strcmp(argv[i], "--yaw") == 0 || strcmp(argv[i], "--pitch") == 0;
        if (angles) {
            fprintf(stderr, "--from: in place of --yaw and --pitch, not with them\n");
            return 2;
        }
        static const std::pair<const char*, std::pair<float, float>> kSides[] = {
            {"front", {0.0f, 0.0f}}, {"back", {180.0f, 0.0f}}, {"left", {90.0f, 0.0f}},
            {"right", {-90.0f, 0.0f}}, {"top", {0.0f, 90.0f}}, {"bottom", {0.0f, -90.0f}}};
        yaws.clear();
        pitches.clear();
        for (std::string_view rest = from; !rest.empty();) {
            size_t comma = rest.find(',');
            std::string_view name = rest.substr(0, comma);
            rest = comma == std::string_view::npos ? std::string_view() : rest.substr(comma + 1);
            auto side = std::find_if(std::begin(kSides), std::end(kSides), [&](const auto& s) { return name == s.first; });
            if (side == std::end(kSides)) {
                fprintf(stderr, "--from %s: not one of front, back, left, right, top, bottom\n", std::string(name).c_str());
                return 2;
            }
            fromNames.emplace_back(name);
            yaws.push_back(side->second.first);
            pitches.push_back(side->second.second);
        }
    }
    Editor editor;
    // A scene file named on the command line is the scene; one that cannot be read leaves it empty, and says why.
    if (!sceneFile.empty()) {
        if (!editor.LoadScene(sceneFile, 0.0f) && !preview.empty()) {
            fprintf(stderr, "%s\n", editor.message.c_str());
            return 1;
        }
        // Its warnings and the files that do not compile, which the preview draws without.
        if (!preview.empty() && !editor.message.empty()) fprintf(stderr, "%s\n", editor.message.c_str());
        editor.rebuild = false;
        first.clear();
    }
    // Else a new temporary scene, which the file named on the command line, if any, starts (written to the scene file a
    // second later); one that does not compile leaves it empty, and the Scene window adds to it.
    if (sceneFile.empty() && preview.empty()) editor.NewTemporaryScene();
    if (!first.empty()) {
        int file = editor.OpenFile(first, 0.0f);
        if (file >= 0 && editor.files[file].shape) {
            editor.AddObject((size_t)file, {0, 0, 0});
            editor.rebuild = false;
            if (!preview.empty()) editor.MarkSceneSaved();
        } else if (file >= 0) {
            editor.message = editor.files[file].error;
            if (!preview.empty()) {
                fprintf(stderr, "%s\n", editor.message.c_str());
                return 1;
            }
        }
    }
    Scene scene = editor.BuildScene();
    AppSettings settings = {.title = "Slime editor", .width = 1536, .height = 1024, .captureMouse = false, .watchFiles = false,
                            .showCompiles = false, .confirmClose = preview.empty(), .stats = false,
                            .view = preview.empty() ? kViewPreview : view, .maxDistance = 200.0f, .haze = 0.0f};
    // Orthographic, the camera stands far off, and a hit's tolerance, a share of the distance, narrows with the lens to
    // stay about a pixel's footprint.
    if (!preview.empty() && orthographic) {
        settings.maxDistance = 1e6f;
        settings.hitEpsilon *= std::tan(Radians(0.5f * Editor::kOrthographicFov)) / std::tan(Radians(30.0f));
    }
    auto update = [&](Frame& frame) { editor.Update(frame); };
    if (preview.empty()) {
        int code = RunApp(argc, argv, scene, settings, update);
        std::error_code error;
        std::filesystem::remove(OpenEditorFile(GetCurrentProcessId()), error);
        return code;
    }

    // A preview is a scripted run in a hidden window: n frames a side, the last of each captured into a folder of its own,
    // then written where it was asked for.
    if (yaws.empty() || pitches.empty() || (yaws.size() > 1 && pitches.size() > 1 && yaws.size() != pitches.size())) {
        fprintf(stderr, "--yaw and --pitch: lists of angles, of the same length unless one has a single angle\n");
        return 2;
    }
    // One preview at a time on the machine: each takes gigabytes and the GPU the editor runs on, and several at once
    // (agents building parts side by side) ran out of both. Windows frees the mutex when its holder ends, even by a crash.
    HANDLE previewLock = CreateMutexW(nullptr, FALSE, L"Local\\SlimeEditorPreview");
    if (previewLock && WaitForSingleObject(previewLock, 0) == WAIT_TIMEOUT) {
        fprintf(stderr, "waiting for another preview to finish\n");
        WaitForSingleObject(previewLock, INFINITE);
    }
    std::filesystem::path folder = std::filesystem::temp_directory_path() / std::format("slime_preview_{}", GetCurrentProcessId());
    std::filesystem::remove_all(folder);
    std::filesystem::create_directories(folder);
    size_t count = std::max(yaws.size(), pitches.size());
    std::vector<Editor::PreviewSide> sides;
    std::vector<std::filesystem::path> outputs;
    for (size_t i = 0; i < count; ++i) {
        float yaw = yaws[yaws.size() == 1 ? 0 : i], pitch = pitches[pitches.size() == 1 ? 0 : i];
        sides.push_back({yaw, pitch, (folder / std::format("side_{}.bmp", i)).string()});
        std::filesystem::path output = preview;
        if (count > 1 && !fromNames.empty()) output.replace_filename(std::format("{}_{}{}", output.stem().string(), fromNames[i], previewKind));
        else if (count > 1) output.replace_filename(std::format("{}_{}_{}{}", output.stem().string(), yaw, pitch, previewKind));
        outputs.push_back(output);
    }
    editor.PreviewFrom(sides, framesPerSide, target, extent, view, orthographic, !fromNames.empty());
    // The command line, but the frames (every side's) and the preview's own options that take a value.
    std::vector<char*> args;
    for (int i = 0; i < argc; ++i) {
        if (strcmp(argv[i], "--frames") == 0 || strcmp(argv[i], "--projection") == 0 || strcmp(argv[i], "--mode") == 0 ||
            strcmp(argv[i], "--from") == 0 || strcmp(argv[i], "--extent") == 0) {
            ++i;
            continue;
        }
        args.push_back(argv[i]);
    }
    std::string total = std::to_string(framesPerSide * count);
    char hidden[] = "--hidden", framesFlag[] = "--frames";
    args.insert(args.end(), {hidden, framesFlag, total.data()});
    int code = RunApp((int)args.size(), args.data(), scene, settings, update);
    bool drawn = true;
    for (size_t i = 0; i < count; ++i) {
        std::error_code error;
        const std::filesystem::path& output = outputs[i];
        if (!std::filesystem::exists(sides[i].path)) {
            fprintf(stderr, "%s: no image was drawn\n", output.string().c_str());
            drawn = false;
            continue;
        }
        if (previewKind == ".png") {
            if (SavePng(sides[i].path, output.string())) printf("wrote %s\n", output.string().c_str());
            continue;
        }
        std::filesystem::copy_file(sides[i].path, output, std::filesystem::copy_options::overwrite_existing, error);
        if (!error) printf("wrote %s\n", output.string().c_str());
    }
    std::error_code error;
    std::filesystem::remove_all(folder, error);
    return code ? code : drawn ? 0 : 1;
}
