// One object of the library (content/objects) on a checkered floor of 1 m cells, with the camera orbiting it. The
// object is named on the command line (viewer yellow_sports_car), the first of the library if none is, and only its
// shape is compiled. The dropdown at the top right, or Left and Right, start the viewer again with another object:
// the mouse starts released for it, and Escape captures it to look around. Tab switches between orbiting and moving
// freely (F1 to F3 choose how). An object whose shape has a time Param is animated by it.

#include "Engine.h"

#include <imgui.h>

#include <process.h>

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

int main(int argc, char** argv) {
    const std::vector<Objects::LibraryEntry>& library = Objects::Library();
    int argument = -1;
    int shown = FindObject(argc, argv, argument);
    if (shown < 0) {
        // An argument that is neither an option of RunApp nor an option's value names an object the library lacks.
        const char* withValue[] = {"--size", "--frames", "--view", "--skip", "--capture", "--upscaler", "--quality", "--normals", "--turn", "--camera"};
        for (int i = 1; i < argc; ++i) {
            if (argv[i][0] == '-') {
                for (const char* option : withValue)
                    if (strcmp(argv[i], option) == 0) ++i;
                continue;
            }
            fprintf(stderr, "No object named %s. The library has:\n", argv[i]);
            for (const Objects::LibraryEntry& entry : library) fprintf(stderr, "  %s\n", entry.name);
            return 1;
        }
        shown = 0;
    }
    const Objects::LibraryEntry& entry = library[shown];

    Scene scene;
    // The checker texture holds 2 x 2 cells, so one repeat every 2 m makes them 1 m.
    uint32_t checker = scene.AddMaterial(Textured("Checker", "Checker", 2.0f, 0.9f));
    Object floor("Floor", Primitives::Box({30, 1, 30}), {checker});
    floor.colliders = {Collider::Box({30, 1, 30})};
    scene.Add(floor.At({0, -0.5f, 0}));
    uint32_t shownObject = scene.Add(entry.build(scene).At({0, entry.lift, 0}));
    scene.AddCamera({0, 1.6f, 4}, {0, 0.5f, 0});

    int next = shown;
    // A camera given on the command line stays where it is put.
    bool orbiting = true;
    for (int i = 1; i < argc; ++i)
        if (strcmp(argv[i], "--camera") == 0) orbiting = false;
    float angle = 0;
    auto update = [&](Frame& frame) {
        // An animated object (the slime) moves with a time Param.
        ShapeParams& params = frame.scene.objects[shownObject].params;
        if (auto time = params.find("time"); time != params.end()) time->second = frame.time;

        int chosen = shown;
        if (frame.KeyPressed(ScanCode::Right)) chosen = (chosen + 1) % (int)library.size();
        if (frame.KeyPressed(ScanCode::Left)) chosen = (chosen + (int)library.size() - 1) % (int)library.size();
        bool wasOrbiting = orbiting;
        if (frame.KeyPressed(ScanCode::Tab)) orbiting = !orbiting;

        // At the top right, clear of the engine's Stats window at the top left.
        ImGui::SetNextWindowPos({ImGui::GetIO().DisplaySize.x - 10, 10}, ImGuiCond_Always, {1, 0});
        ImGui::Begin("Viewer", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        if (ImGui::BeginCombo("Object", entry.name)) {
            for (int i = 0; i < (int)library.size(); ++i)
                if (ImGui::Selectable(library[i].name, i == shown)) chosen = i;
            ImGui::EndCombo();
        }
        ImGui::Checkbox("Orbit", &orbiting);
        ImGui::TextDisabled("Escape: capture the mouse, Left/Right: object, Tab: orbit");
        ImGui::End();

        if (chosen != shown) {
            next = chosen;
            frame.close = true;
        }

        if (wasOrbiting && !orbiting) {
            // The player takes the camera back where it stands, still turned the way the orbit left it: face the object.
            float3 toObject = float3{0, entry.look, 0} - frame.camera.position;
            frame.camera.yaw = std::atan2(-toObject.x, -toObject.z);
            frame.camera.pitch = std::asin(toObject.y / Length(toObject));
        }
        if (orbiting) {
            angle += 0.4f * frame.dt;  // radians per second
            float pitch = Radians(-15);
            float horizontal = entry.distance * std::cos(pitch);
            frame.camera.position = {horizontal * std::sin(angle), entry.look - entry.distance * std::sin(pitch), horizontal * std::cos(angle)};
            frame.camera.yaw = angle;  // keeps the object straight ahead
            frame.camera.pitch = pitch;
        }
    };

    int result = RunApp(argc, argv, scene, {.title = std::string("Viewer: ") + entry.name, .captureMouse = false}, update);
    if (next != shown) Relaunch(argc, argv, argument, library[next].name);
    return result;
}
