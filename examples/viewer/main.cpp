// One object of the library (content/objects) at a time, on a checkered floor of 1 m cells, with the camera orbiting
// it. The dropdown at the top right picks the object: the mouse starts released for it, and Escape captures it to
// look around. Left and Right step through the objects. Tab switches between orbiting and moving freely (F1 to F3
// choose how).

#include "Engine.h"

#include <imgui.h>

#include <cmath>
#include <vector>

int main(int argc, char** argv) {
    Scene scene;
    // The checker texture holds 2 x 2 cells, so one repeat every 2 m makes them 1 m.
    uint32_t checker = scene.AddMaterial(Textured("Checker", "Checker", 2.0f, 0.9f));
    Object floor("Floor", Primitives::Box({30, 1, 30}), {checker});
    floor.colliders = {Collider::Box({30, 1, 30})};
    scene.Add(floor.At({0, -0.5f, 0}));

    // Each object with where its origin stands (lift: some are built around their center) and how far away the
    // camera orbits it, looking at a point look meters up.
    struct Entry {
        const char* name;
        Object object;
        float lift;
        float distance;
        float look;
    };
    std::vector<Entry> entries = {
        {"Blob", Objects::Blob(scene), 0, 3.5f, 0.6f},
        {"Table", Objects::Table(scene), 0, 3, 0.4f},
        {"Dining table", Objects::DiningTable(scene), 0, 3.5f, 0.4f},
        {"Chair", Objects::Chair(scene), 0, 2.5f, 0.5f},
        {"Bookshelf", Objects::Bookshelf(scene, 1), 0, 4, 1},
        {"Fluted column", Objects::FlutedColumn(scene, 0.3f, 3), 0, 5, 1.5f},
        {"Wall with doorway", Objects::WallWithDoorway(scene, 6, 3.25f, 0.3f, 1.2f, 2.2f), 0, 7, 1.6f},
        {"Wall with arched doorway", Objects::WallWithDoorway(scene, 6, 3.25f, 0.3f, 1.2f, 2.2f, true), 0, 7, 1.6f},
        {"Crate", Objects::Crate(scene), 0.35f, 2.5f, 0.35f},
        {"Barrel", Objects::Barrel(scene), 0, 2.5f, 0.45f},
        {"Hanging lamp", Objects::HangingLamp(scene, 0.75f), 1.2f, 2.5f, 1.4f},
        {"Lamp post", Objects::LampPost(scene), 0, 4.5f, 1.3f},
        {"Wall light", Objects::WallLight(scene), 1.5f, 1.5f, 1.5f},
        {"Urn", Objects::Urn(scene), 0, 3, 0.6f},
    };

    // Every object is in the scene from the start, movable, and all but the one shown wait far below the floor.
    const float3 away = {0, -1000, 0};
    std::vector<uint32_t> indices;
    for (Entry& entry : entries) {
        entry.object.movable = true;
        indices.push_back(scene.Add(entry.object.At(away)));
    }
    int shown = 0;
    scene.objects[indices[shown]].local.position = {0, entries[shown].lift, 0};
    scene.AddCamera({0, 1.6f, 4}, {0, 0.5f, 0});

    bool orbiting = true;
    float angle = 0;
    auto update = [&](Frame& frame) {
        int chosen = shown;
        if (frame.KeyPressed(ScanCode::Right)) chosen = (chosen + 1) % (int)entries.size();
        if (frame.KeyPressed(ScanCode::Left)) chosen = (chosen + (int)entries.size() - 1) % (int)entries.size();
        bool wasOrbiting = orbiting;
        if (frame.KeyPressed(ScanCode::Tab)) orbiting = !orbiting;

        // At the top right, clear of the engine's Stats window at the top left.
        ImGui::SetNextWindowPos({ImGui::GetIO().DisplaySize.x - 10, 10}, ImGuiCond_Always, {1, 0});
        ImGui::Begin("Viewer", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
        if (ImGui::BeginCombo("Object", entries[chosen].name)) {
            for (int i = 0; i < (int)entries.size(); ++i)
                if (ImGui::Selectable(entries[i].name, i == chosen)) chosen = i;
            ImGui::EndCombo();
        }
        ImGui::Checkbox("Orbit", &orbiting);
        ImGui::TextDisabled("Escape: capture the mouse, Left/Right: object, Tab: orbit");
        ImGui::End();

        if (chosen != shown) {
            frame.scene.objects[indices[shown]].local.position = away;
            shown = chosen;
            frame.scene.objects[indices[shown]].local.position = {0, entries[shown].lift, 0};
        }

        const Entry& entry = entries[shown];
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

    return RunApp(argc, argv, scene, {.title = "Viewer", .captureMouse = false}, update);
}
