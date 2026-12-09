// One object of the library (content/objects) on black, lit by the sky. The object is named on the command
// line (viewer yellow_sports_car); when none is, a dialog asks for its name first. Only its shape is compiled. The
// dropdown at the top right, or Left and Right, start the viewer again with another object, named on its command line
// so the dialog does not ask again: the mouse starts released, and Escape captures it to look around. The camera
// flies (WASD, Q and E). An object whose shape has a time Param is animated by it.

#include "Engine.h"

#include <imgui.h>

#include <windows.h>
#include <process.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

// The index in the library of the object named by an argument, or -1 when none names one.
static int FindObject(int argc, char** argv, int& argument) {
    const std::vector<Objects::LibraryEntry>& library = Objects::Library();
    for (int i = 1; i < argc; ++i)
        for (int j = 0; j < (int)library.size(); ++j)
            if (strcmp(argv[i], library[j].name) == 0) {
                argument = i;
                return j;
            }
    return -1;
}

enum { kPrompt = 100, kName = 101 };

static INT_PTR CALLBACK AskProc(HWND dialog, UINT message, WPARAM wParam, LPARAM) {
    const std::vector<Objects::LibraryEntry>& library = Objects::Library();
    if (message == WM_INITDIALOG) {
        for (const Objects::LibraryEntry& entry : library) SendDlgItemMessageA(dialog, kName, CB_ADDSTRING, 0, (LPARAM)entry.name);
        SetFocus(GetDlgItem(dialog, kName));
        return FALSE;  // the focus is set
    }
    if (message != WM_COMMAND) return FALSE;
    if (LOWORD(wParam) == IDCANCEL) {
        EndDialog(dialog, -1);
        return TRUE;
    }
    if (LOWORD(wParam) != IDOK) return FALSE;
    char name[256] = {};
    GetDlgItemTextA(dialog, kName, name, sizeof(name));
    for (int i = 0; i < (int)library.size(); ++i)
        if (strcmp(name, library[i].name) == 0) {
            EndDialog(dialog, i);
            return TRUE;
        }
    std::string prompt = std::string("No object named ") + name + ". Type or choose one:";
    SetDlgItemTextA(dialog, kPrompt, prompt.c_str());
    return TRUE;
}

// Asks for the name of the object to view, in a dialog built in memory: the library's index of it, or -1 on Cancel.
static int AskObject() {
    std::vector<WORD> words;
    auto text = [&](const wchar_t* s) { do words.push_back(*s); while (*s++); };
    auto dwords = [&](DWORD value) { words.push_back(LOWORD(value)); words.push_back(HIWORD(value)); };
    // The dialog: style, extended style, item count, x, y, width, height (in dialog units), no menu, the default
    // class, the title, then the font.
    dwords(DS_MODALFRAME | DS_CENTER | DS_SETFONT | WS_POPUP | WS_CAPTION | WS_SYSMENU);
    dwords(0);
    words.insert(words.end(), {4, 0, 0, 200, 62, 0, 0});
    text(L"Viewer");
    words.push_back(9);
    text(L"Segoe UI");
    // Each item starts on a DWORD: style, extended style, x, y, width, height, id, class atom, text, no creation data.
    auto item = [&](DWORD style, short x, short y, short width, short height, WORD id, WORD atom, const wchar_t* title) {
        if (words.size() % 2) words.push_back(0);
        dwords(style | WS_CHILD | WS_VISIBLE);
        dwords(0);
        words.insert(words.end(), {(WORD)x, (WORD)y, (WORD)width, (WORD)height, id, 0xFFFF, atom});
        text(title);
        words.push_back(0);
    };
    item(SS_LEFT, 7, 7, 186, 9, kPrompt, 0x0082, L"Name of the object to view:");
    item(CBS_DROPDOWN | CBS_SORT | WS_VSCROLL | WS_TABSTOP, 7, 18, 186, 120, kName, 0x0085, L"");
    item(BS_DEFPUSHBUTTON | WS_TABSTOP, 89, 40, 50, 14, IDOK, 0x0080, L"View");
    item(BS_PUSHBUTTON | WS_TABSTOP, 143, 40, 50, 14, IDCANCEL, 0x0080, L"Cancel");
    return (int)DialogBoxIndirectParamW(GetModuleHandleW(nullptr), (LPCDLGTEMPLATEW)words.data(), nullptr, AskProc, 0);
}

// Starts this program again with the same arguments, the object's name in place of the one shown.
static void Relaunch(int argc, char** argv, int argument, const char* name) {
    // _spawnv joins the arguments with spaces, so each is quoted.
    std::vector<std::string> quoted;
    for (int i = 0; i < argc; ++i)
        if (i != argument) quoted.push_back("\"" + std::string(i == 0 ? argv[0] : argv[i]) + "\"");
    quoted.insert(quoted.begin() + 1, "\"" + std::string(name) + "\"");
    std::vector<const char*> args;
    for (const std::string& arg : quoted) args.push_back(arg.c_str());
    args.push_back(nullptr);
    _spawnv(_P_NOWAIT, argv[0], args.data());
}

// A camera at position looking at target.
static Camera LookAt(float3 position, float3 target) {
    Camera camera;
    camera.position = position;
    float3 forward = Normalize(target - position);
    camera.yaw = std::atan2(-forward.x, -forward.z);
    camera.pitch = std::asin(forward.y);
    return camera;
}

int main(int argc, char** argv) {
    const std::vector<Objects::LibraryEntry>& library = Objects::Library();
    int argument = -1;
    int shown = FindObject(argc, argv, argument);
    if (shown < 0) {
        // An argument that is neither an option of RunApp nor an option's value names an object the library lacks.
        const char* withValue[] = {"--size", "--frames", "--view", "--skip", "--capture", "--upscaler", "--quality", "--normals", "--turn", "--camera"};
        bool unattended = false;
        for (int i = 1; i < argc; ++i) {
            if (argv[i][0] == '-') {
                if (strcmp(argv[i], "--frames") == 0 || strcmp(argv[i], "--capture") == 0) unattended = true;
                for (const char* option : withValue)
                    if (strcmp(argv[i], option) == 0) ++i;
                continue;
            }
            fprintf(stderr, "No object named %s. The library has:\n", argv[i]);
            for (const Objects::LibraryEntry& entry : library) fprintf(stderr, "  %s\n", entry.name);
            return 1;
        }
        // A run that stops by itself (a test, a capture) shows the first object rather than wait on the dialog.
        shown = unattended ? 0 : AskObject();
        if (shown < 0) return 0;
    }
    const Objects::LibraryEntry& entry = library[shown];

    Scene scene;
    // On black, with neither fog nor haze over it; the sky still lights it.
    scene.environment.background = float3{0, 0, 0};
    scene.environment.fogDensity = 0.0f;
    // An entry of several Objects places each where its builder put it, lifted; the first is the one animated.
    std::vector<Object> built = entry.buildAll ? entry.buildAll(scene) : std::vector<Object>{entry.build(scene).At({0, 0, 0})};
    uint32_t shownObject = 0;
    for (size_t i = 0; i < built.size(); ++i) {
        built[i].local.position.y += entry.lift;
        uint32_t index = scene.Add(built[i]);
        if (i == 0) shownObject = index;
    }
    // In front of the object at its viewing distance, 15 degrees above it.
    float pitch = Radians(15);
    scene.AddCamera({0, entry.look + entry.distance * std::sin(pitch), entry.distance * std::cos(pitch)}, {0, entry.look, 0});

    // The places to look at it from, each at its viewing distance: front, back, left and right 15 degrees above it
    // (its left is +X, as it faces +Z), and top straight down. --front, --back, --left, --right and --top pick the
    // shots a run starts at and a scripted one captures, in that order; the Viewer window jumps between them.
    float3 target = {0, entry.look, 0};
    float level = entry.distance * std::cos(pitch), rise = entry.distance * std::sin(pitch);
    std::vector<std::pair<std::string, Camera>> places = {
        {"front", LookAt({0, entry.look + rise, level}, target)},
        {"back", LookAt({0, entry.look + rise, -level}, target)},
        {"left", LookAt({level, entry.look + rise, 0}, target)},
        {"right", LookAt({-level, entry.look + rise, 0}, target)},
        // A hair toward the front, so that looking straight down still has a yaw.
        {"top", LookAt({0, entry.look + entry.distance, entry.distance * 1e-3f}, target)},
    };
    std::vector<std::pair<std::string, Camera>> shots;
    for (const auto& place : places)
        for (int i = 1; i < argc; ++i)
            if (argv[i] == "--" + place.first) shots.push_back(place);

    int next = shown;
    FreeFlyController fly;
    auto update = [&](Frame& frame) {
        fly.Update(frame.camera, frame.input, frame.dt);
        // An animated object (the slime) moves with a time Param.
        ShapeParams& params = frame.scene.objects[shownObject].params;
        if (auto time = params.find("time"); time != params.end()) time->second = frame.time;

        int chosen = shown;
        if (frame.KeyPressed(ScanCode::Right)) chosen = (chosen + 1) % (int)library.size();
        if (frame.KeyPressed(ScanCode::Left)) chosen = (chosen + (int)library.size() - 1) % (int)library.size();

        // At the top right, clear of the engine's Stats window at the top left.
        ImGui::SetNextWindowPos({ImGui::GetIO().DisplaySize.x - 10, 10}, ImGuiCond_Always, {1, 0});
        ImGui::Begin("Viewer", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        if (ImGui::BeginCombo("Object", entry.name)) {
            for (int i = 0; i < (int)library.size(); ++i)
                if (ImGui::Selectable(library[i].name, i == shown)) chosen = i;
            ImGui::EndCombo();
        }
        if (ImGui::BeginCombo("View", ViewName(frame.view))) {
            for (uint32_t i = 0; i < kViewCount; ++i)
                if (ImGui::Selectable(ViewName(i), i == frame.view)) frame.view = i;
            ImGui::EndCombo();
        }
        for (size_t i = 0; i < places.size(); ++i) {
            if (i) ImGui::SameLine();
            if (ImGui::Button(places[i].first.c_str())) frame.camera = places[i].second;
        }
        ImGui::TextDisabled("Escape: capture the mouse, Left/Right: object");
        ImGui::End();

        if (chosen != shown) {
            next = chosen;
            frame.close = true;
        }
    };

    // Rays reach past the object to its far side, however far away it is framed.
    float reach = std::max(100.0f, 2.0f * entry.distance);
    int result = RunApp(argc, argv, scene,
                        {.title = std::string("Viewer: ") + entry.name, .captureMouse = false, .maxDistance = reach, .haze = 0.0f,
                         .shots = shots},
                        update);
    if (next != shown) Relaunch(argc, argv, argument, library[next].name);
    return result;
}
