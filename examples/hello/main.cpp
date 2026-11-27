// The smallest scene worth looking at: a few shapes on a floor, under the sky and a lamp.
// Space switches between flying (right mouse button and WASD) and orbiting the shapes.

#include "Engine.h"

#include <imgui.h>

#include <cmath>

int main(int argc, char** argv) {
    Scene scene;

    // Materials: what surfaces look like. Shapes pick them when they are placed.
    uint32_t stone = scene.AddMaterial({.name = "Stone", .baseColor = {0.55f, 0.53f, 0.5f}, .roughness = 0.8f});
    uint32_t red = scene.AddMaterial({.name = "Red", .baseColor = {0.8f, 0.12f, 0.08f}, .roughness = 0.35f});
    uint32_t gold = scene.AddMaterial({.name = "Gold", .baseColor = {1.0f, 0.78f, 0.34f}, .metallic = 1, .roughness = 0.25f});
    uint32_t darkMetal = scene.AddMaterial({.name = "Dark metal", .baseColor = {0.1f, 0.1f, 0.11f}, .metallic = 1, .roughness = 0.5f});
    uint32_t bulb = scene.AddMaterial({.name = "Bulb", .baseColor = {1, 1, 1}, .emissive = {8, 6.5f, 4.5f}});

    // Shapes are built from primitives, then placed. Keep one in a variable to place it many times.
    scene.AddShape("Floor", Sdf::Box(20, 1, 20), {.position = {0, -0.5f, 0}}, {stone});

    // A stone sphere melted into a red rounded box. Slot numbers pick from the materials list when it is placed.
    SdfShape blob = Sdf::Box(1, 1, 1, 0.1f).SmoothUnion(Sdf::Sphere(0.6f).Move(0, 0.6f, 0).Slot(1), 0.2f).Move(0, 0.5f, 0);
    scene.AddShape("Blob", blob, {.position = {-1.5f, 0, 0}}, {red, stone});

    // A torus standing on its edge.
    scene.AddShape("Ring", Sdf::Torus(0.6f, 0.15f).RotateX(90).Move(0, 0.75f, 0), {.position = {1.5f, 0, 0}}, {gold});

    // Shapes from the library in src/shapes/Shapes.h.
    scene.AddShape("Column", Shapes::FlutedColumn(0.3f, 3), {.position = {0, 0, -2.5f}}, {stone});
    scene.AddShape("LampPost", Shapes::LampPost(), {.position = {2.5f, 0, -2}}, {darkMetal, bulb});
    scene.AddPointLight({2.5f, Shapes::kLampPostBulbHeight, -2}, {2.2f, 1.6f, 1.0f}, 6, Shapes::kLampPostBulbRadius);

    scene.AddCamera({0, 1.6f, 6}, {0, 0.8f, 0});

    
    // The game loop: runs once per frame, before the frame is drawn.
    bool orbiting = false;
    float angle = 0;
    auto update = [&](Frame& frame) {
        if (frame.KeyPressed(ScanCode::Space)) orbiting = !orbiting;
        if (orbiting) {
            angle += 0.4f * frame.dt;  // radians per second
            frame.camera.position = {6 * std::sin(angle), 2.0f, 6 * std::cos(angle)};
            frame.camera.yaw = angle;  // keeps the origin straight ahead
            frame.camera.pitch = Radians(-12);
        }

        ImGui::Begin("Hello");
        ImGui::Text("Space: %s", orbiting ? "stop orbiting" : "orbit");
        ImGui::End();
    };

    return RunApp(argc, argv, scene, {.title = "Hello"}, update);
}
