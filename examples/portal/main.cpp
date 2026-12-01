// Scene switching: two worlds, a sunny plaza and a hall at night, each with a portal, a stone arch around a glowing
// pane. Walking through the pane loads the other world (Frame::SwitchScene), and the player comes out facing its
// portal. Tab switches too. The trips counter lives in the program, so it carries over from one world to the other.
// F1 to F3 choose how to move.

#include "Engine.h"

#include <imgui.h>

#include <cmath>

namespace {

constexpr float kPaneWidth = 2.2f;
constexpr float kPaneHeight = 2.6f;

// An arch of three stone blocks around a glowing pane, facing along Z, standing on the floor at position. The pane has
// no collider, so the player walks into it.
void AddPortal(Scene& scene, float3 position, float3 glow) {
    uint32_t stone = scene.AddMaterial(Plain("Portal stone", {0.5f, 0.48f, 0.45f}, 0.8f));
    uint32_t pane = scene.AddMaterial({.name = "Portal pane", .baseColor = {0, 0, 0}, .roughness = 1.0f, .emissive = glow});
    float3 postSize = {0.4f, kPaneHeight + 0.4f, 0.4f};
    Object post("Portal post", Primitives::Box(postSize, 0.02f), {stone});
    post.colliders = {Collider::Box(postSize)};
    float side = (kPaneWidth + postSize.x) * 0.5f;
    scene.Add(post.At(position + float3{-side, postSize.y * 0.5f, 0}));
    scene.Add(post.At(position + float3{side, postSize.y * 0.5f, 0}));
    float3 lintelSize = {kPaneWidth + 2 * postSize.x, 0.4f, 0.4f};
    Object lintel("Portal lintel", Primitives::Box(lintelSize, 0.02f), {stone});
    lintel.colliders = {Collider::Box(lintelSize)};
    scene.Add(lintel.At(position + float3{0, postSize.y + lintelSize.y * 0.5f, 0}));
    scene.Add(Object("Portal pane", Primitives::Box({kPaneWidth, kPaneHeight, 0.05f}), {pane}).At(position + float3{0, kPaneHeight * 0.5f, 0}));
}

// Whether a point is inside the pane of the portal standing at position.
bool InPane(float3 point, float3 position) {
    float3 d = point - position;
    return std::abs(d.x) < kPaneWidth * 0.5f && d.y > 0 && d.y < kPaneHeight && std::abs(d.z) < 0.3f;
}

Object Floor(Scene& scene, float3 color) {
    uint32_t material = scene.AddMaterial(Plain("Floor", color, 0.85f));
    Object floor("Floor", Primitives::Box({30, 1, 30}), {material});
    floor.colliders = {Collider::Box({30, 1, 30})};
    return floor.At({0, -0.5f, 0});
}

// Its portal at the far end, with fluted columns and bright shapes in the sun.
constexpr float3 kPlazaPortal = {0, 0, -6};
Scene Plaza() {
    Scene scene;
    scene.Add(Floor(scene, {0.75f, 0.68f, 0.55f}));
    AddPortal(scene, kPlazaPortal, {0.8f, 2.0f, 3.0f});
    for (float x : {-5.0f, 5.0f})
        for (float z : {-4.0f, 2.0f}) scene.Add(Objects::FlutedColumn(scene, 0.3f, 3).At({x, 0, z}));
    uint32_t red = scene.AddMaterial(Plain("Red", {0.8f, 0.12f, 0.1f}, 0.4f));
    uint32_t blue = scene.AddMaterial(Plain("Blue", {0.15f, 0.3f, 0.85f}, 0.45f));
    Object ball("Ball", Primitives::Sphere(0.5f), {red});
    ball.colliders = {Collider::Sphere(0.5f)};
    scene.Add(ball.At({-2.5f, 0.5f, -1}));
    Object drum("Drum", Primitives::Cylinder(0.5f, 1.0f, 0.03f), {blue});
    drum.colliders = {Collider::Box({1, 1, 1})};
    scene.Add(drum.At({2.5f, 0.5f, -1}));
    scene.AddCamera({0, 1.6f, 5}, {0, 1.2f, -6});
    return scene;
}

// Dim sky, lamp posts, gold shapes; its portal glows orange.
constexpr float3 kHallPortal = {0, 0, 6};
Scene Hall() {
    Scene scene;
    scene.environment.sky = "sky.exr";
    scene.environment.skyIntensity = 0.15f;
    scene.Add(Floor(scene, {0.2f, 0.2f, 0.25f}));
    AddPortal(scene, kHallPortal, {3.0f, 1.2f, 0.3f});
    for (float x : {-3.5f, 3.5f}) {
        scene.Add(Objects::LampPost(scene).At({x, 0, 3}));
        scene.AddPointLight({x, Objects::kLampPostBulbHeight, 3}, {8.8f, 6.4f, 4.0f}, 12, Objects::kLampPostBulbRadius);
    }
    uint32_t gold = scene.AddMaterial({.name = "Gold", .baseColor = {1.0f, 0.78f, 0.34f}, .metallic = 1, .roughness = 0.2f});
    Object ring("Ring", Primitives::Torus(0.6f, 0.15f), {gold});
    ring.local = {{-1.5f, 0.75f, 1}, AxisAngle({1, 0, 0}, Radians(90)), 1.0f};
    scene.Add(ring);
    scene.Add(Object("Gem", Primitives::Octahedron(0.5f), {gold}).At({1.5f, 0.5f, 1}));
    scene.AddCamera({0, 1.6f, -4}, {0, 1.2f, 6});
    return scene;
}

}  // namespace

int main(int argc, char** argv) {
    std::vector<Scene> scenes = {Plaza(), Hall()};
    // Each world has the player's avatar, at an index of its own.
    uint32_t avatars[] = {scenes[0].Add(PlayerAvatar(scenes[0])), scenes[1].Add(PlayerAvatar(scenes[1]))};
    PlayerController player(avatars[0], Collider::Capsule(0.3f, 1.8f));
    const float3 portals[] = {kPlazaPortal, kHallPortal};
    const char* names[] = {"Plaza", "Hall at night"};

    uint32_t trips = 0;
    auto update = [&](Frame& frame) {
        player.avatarObject = avatars[frame.sceneIndex];
        player.Update(frame);
        // At the top right, clear of the engine's Stats window at the top left.
        ImGui::SetNextWindowPos({ImGui::GetIO().DisplaySize.x - 10, 10}, ImGuiCond_Always, {1, 0});
        ImGui::Begin("Portal", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoInputs);
        ImGui::Text("%s, trips: %u", names[frame.sceneIndex], trips);
        ImGui::Text("Walk through the portal, or press Tab");
        ImGui::End();
        // The player's body, which the avatar is placed at: the camera trails it in third person, and flies off in free fly.
        float3 body = frame.scene.objects[player.avatarObject].local.position;
        if (InPane(body, portals[frame.sceneIndex]) || frame.KeyPressed(ScanCode::Tab)) {
            ++trips;
            frame.SwitchScene(1 - frame.sceneIndex);
        }
    };

    return RunApp(argc, argv, scenes, {.title = "Portal"}, update);
}
