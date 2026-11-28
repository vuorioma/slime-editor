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

    // Objects: a shape built from primitives, with its materials. Declare one, then add it to the
    // scene where it goes; add the same Object again to place it many times.
    Object floor("Floor", Sdf::Box(20, 1, 20), {stone});
    floor.collision = true;
    scene.Add(floor.At({0, -0.5f, 0}));

    // A stone sphere melted into a red rounded box: a shape written in Slang, with the values of its Params. Slot
    // numbers pick from the materials list when it is placed. Movable, as update changes its shape every frame
    // (see below).
    Object blob("Blob", SlangShape::Load(ENGINE_ROOT_DIR "/content/shapes/blob.slang"), {red, stone}, {{"radius", 0.6f}, {"blend", 0.2f}},
                Aabb{{-0.8f, 0, -0.8f}, {0.8f, 1.9f, 0.8f}});
    blob.movable = true;
    uint32_t blobObject = scene.Add(blob.At({-1.5f, 0, 0}));

    // A torus standing on its edge.
    Object ring("Ring", Sdf::Torus(0.6f, 0.15f).RotateX(90).Move(0, 0.75f, 0), {gold});
    scene.Add(ring.At({1.5f, 0, 0}));

    // Shapes from the library in content/shapes/Shapes.h.
    Object column("Column", Shapes::FlutedColumn(0.3f, 3), {stone});
    Object lampPost("LampPost", Shapes::LampPost(), {darkMetal, bulb});
    scene.Add(column.At({0, 0, -2.5f}));
    scene.Add(lampPost.At({2.5f, 0, -2}));
    scene.AddPointLight({2.5f, Shapes::kLampPostBulbHeight, -2}, {2.2f, 1.6f, 1.0f}, 6, Shapes::kLampPostBulbRadius);

    // Another shape written in Slang (core/SlangShape.h). Edit and save the file while this runs, and the table changes.
    Object table("Table", SlangShape::Load(ENGINE_ROOT_DIR "/content/shapes/table.slang"), {red, darkMetal}, {},
                 Aabb{{-0.6f, 0, -0.35f}, {0.6f, 0.75f, 0.35f}});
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
        // The ball breathes. radius is read from the params buffer, so this needs no compile.
        frame.scene.objects[blobObject].shape->params["radius"] = 0.6f + 0.15f * std::sin(2 * frame.time);
    };

    return RunApp(argc, argv, scene, {.title = "Hello"}, update);
}
