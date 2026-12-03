// Baked light at night: a glowing panel and a glowing ball light the scene as area lights, a lamp and the moon are
// baked lights (Light::baked), and a live directional light from the side shades as lights did before. No sky, so no sun.
// F1 to F3 choose how to move; Tab switches between walking and orbiting.

#include "Engine.h"

#include <cmath>

int main(int argc, char** argv) {
    Scene scene;
    scene.environment.sky = "";
    scene.environment.ambient = {0.01f, 0.01f, 0.015f};

    uint32_t stone = scene.AddMaterial({.name = "Stone", .baseColor = {0.55f, 0.53f, 0.5f}, .roughness = 0.8f});
    uint32_t plaster = scene.AddMaterial({.name = "Plaster", .baseColor = {0.8f, 0.78f, 0.74f}, .roughness = 0.9f});
    uint32_t red = scene.AddMaterial({.name = "Red", .baseColor = {0.7f, 0.12f, 0.1f}, .roughness = 0.4f});
    uint32_t gold = scene.AddMaterial({.name = "Gold", .baseColor = {1.0f, 0.78f, 0.34f}, .metallic = 1, .roughness = 0.25f});

    Object floor("Floor", Primitives::Box({14, 1, 14}), {stone});
    floor.colliders = {Collider::Box({14, 1, 14})};
    scene.Add(floor.At({0, -0.5f, 0}));
    scene.Add(Object("Back wall", Primitives::Box({14, 4, 0.3f}), {plaster}).At({0, 2, -4}));
    scene.Add(Object("Side wall", Primitives::Box({0.3f, 4, 8}), {plaster}).At({-5, 2, 0}));

    // The area lights: a warm panel on the back wall, and a cool ball on a column. Emissive materials on static
    // Objects light the bake; they need no Light of their own.
    uint32_t warm = scene.AddMaterial(Glowing("Warm panel", {6.0f, 3.6f, 1.6f}));
    uint32_t cool = scene.AddMaterial(Glowing("Cool ball", {1.0f, 3.0f, 6.0f}));
    scene.Add(Object("Panel", Primitives::Box({2.4f, 0.8f, 0.05f}), {warm}).At({-1.5f, 1.6f, -3.82f}));
    scene.Add(Objects::FlutedColumn(scene, 0.25f, 1.2f).At({2.5f, 0, -1.5f}));
    scene.Add(Object("Ball", Primitives::Sphere(0.25f), {cool}).At({2.5f, 1.45f, -1.5f}));

    // Things for them to light and shadow.
    scene.Add(Object("Block", Primitives::Box({0.8f, 0.8f, 0.8f}), {red}).At({-1.5f, 0.4f, -2.2f}, 25));
    Object ring("Ring", Primitives::Torus(0.5f, 0.12f), {gold});
    ring.local = {{0.6f, 0.62f, -1.0f}, AxisAngle({1, 0, 0}, Radians(90)), 1.0f};
    scene.Add(ring);

    // A baked lamp, and the moon as a baked directional light: no cost a frame, and only static Objects shadow them.
    scene.Add(Objects::LampPost(scene).At({-3.5f, 0, 1.5f}));
    uint32_t lamp = scene.AddPointLight({-3.5f, Objects::kLampPostBulbHeight, 1.5f}, {2.2f, 1.6f, 1.0f}, 7, Objects::kLampPostBulbRadius);
    scene.lights[lamp].baked = true;
    uint32_t moon = scene.AddDirectionalLight({0.4f, -1.0f, -0.5f}, {0.08f, 0.1f, 0.16f});
    scene.lights[moon].baked = true;
    // And a live directional light, low from the right, shaded every frame with live shadows.
    scene.AddDirectionalLight({-1.0f, -0.35f, -0.2f}, {0.12f, 0.06f, 0.04f});

    scene.AddCamera({1.5f, 1.7f, 4.5f}, {-0.3f, 0.9f, -2.0f});

    bool orbiting = false;
    float angle = 0;
    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
    auto update = [&](Frame& frame) {
        player.Update(frame);
        if (frame.KeyPressed(ScanCode::Tab)) orbiting = !orbiting;
        if (orbiting) {
            angle += 0.3f * frame.dt;
            frame.camera.position = {5 * std::sin(angle), 2.0f, -1 + 5 * std::cos(angle)};
            frame.camera.yaw = angle;
            frame.camera.pitch = Radians(-12);
        }
    };

    return RunApp(argc, argv, scene, {.title = "Area light"}, update);
}
