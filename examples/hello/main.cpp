// The smallest scene worth looking at: a few shapes on a floor, under the sky and a lamp.
// F1 to F3 choose how to move; Tab switches between walking and orbiting the shapes.

#include "Engine.h"

#include <cmath>

int main(int argc, char** argv) {
    Scene scene;

    // Materials: what surfaces look like. Shapes pick them when they are placed.
    uint32_t stone = scene.AddMaterial({.name = "Stone", .baseColor = {0.55f, 0.53f, 0.5f}, .roughness = 0.8f});
    uint32_t red = scene.AddMaterial({.name = "Red", .baseColor = {0.8f, 0.12f, 0.08f}, .roughness = 0.35f});
    uint32_t gold = scene.AddMaterial({.name = "Gold", .baseColor = {1.0f, 0.78f, 0.34f}, .metallic = 1, .roughness = 0.25f});
    uint32_t darkMetal = scene.AddMaterial({.name = "Dark metal", .baseColor = {0.1f, 0.1f, 0.11f}, .metallic = 1, .roughness = 0.5f});
    uint32_t bulb = scene.AddMaterial({.name = "Bulb", .baseColor = {1, 1, 1}, .emissive = {8, 6.5f, 4.5f}});

    // Objects: a shape with its materials. A shape is a .slang file; Shapes:: names the ones of the library in
    // content/shapes/ and gives their parameters values. Declare an Object, then add it to the scene where it
    // goes; add the same Object again to place it many times.
    Object floor("Floor", Shapes::Box({20, 1, 20}), {stone});
    floor.colliders = {Collider::Box({20, 1, 20})};
    scene.Add(floor.At({0, -0.5f, 0}));

    // A stone sphere melted into a red rounded box. Slot numbers pick from the materials list when it is placed.
    // Movable, as update changes its shape every frame (see below).
    Object blob("Blob", Shapes::Blob(0.6f, 0.2f), {red, stone});
    blob.movable = true;
    uint32_t blobObject = scene.Add(blob.At({-1.5f, 0, 0}));

    // A torus standing on its edge: an Object's transform turns it as well as places it.
    Object ring("Ring", Shapes::Torus(0.6f, 0.15f), {gold});
    ring.local = {{1.5f, 0.75f, 0}, AxisAngle({1, 0, 0}, Radians(90)), 1.0f};
    scene.Add(ring);

    Object column("Column", Shapes::FlutedColumn(0.3f, 3), {stone});
    Object lampPost("LampPost", Shapes::LampPost(), {darkMetal, bulb});
    scene.Add(column.At({0, 0, -2.5f}));
    scene.Add(lampPost.At({2.5f, 0, -2}));
    scene.AddPointLight({2.5f, Shapes::kLampPostBulbHeight, -2}, {2.2f, 1.6f, 1.0f}, 6, Shapes::kLampPostBulbRadius);

    // Edit and save content/shapes/table.slang while this runs, and the table changes.
    Object table("Table", Shapes::Table(), {red, darkMetal});
    scene.Add(table.At({-2.5f, 0, -2}, 20));

    scene.AddCamera({0, 1.6f, 6}, {0, 0.8f, 0});

    // The game loop: runs once per frame, before the frame is drawn.
    bool orbiting = false;
    float angle = 0;
    auto update = [&](Frame& frame) {
        if (frame.KeyPressed(ScanCode::Tab)) orbiting = !orbiting;
        if (orbiting) {
            angle += 0.4f * frame.dt;  // radians per second
            frame.camera.position = {6 * std::sin(angle), 2.0f, 6 * std::cos(angle)};
            frame.camera.yaw = angle;  // keeps the origin straight ahead
            frame.camera.pitch = Radians(-12);
        }
        // The ball breathes. The values of a shape's Params are read from a buffer, so this needs no compile.
        frame.scene.objects[blobObject].shape->params["radius"] = 0.6f + 0.15f * std::sin(2 * frame.time);
    };

    return RunApp(argc, argv, scene, {.title = "Hello"}, update);
}
