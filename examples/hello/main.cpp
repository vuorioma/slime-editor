// The smallest scene worth looking at: a few shapes on a floor, under the sky and a lamp.
// F1 to F3 choose how to move; Tab switches between walking and orbiting the shapes.

#include "Engine.h"

#include <cmath>

int main(int argc, char** argv) {
    Scene scene;

    // Materials: what surfaces look like. Shapes pick them when they are placed.
    uint32_t stone = scene.AddMaterial({.name = "Stone", .baseColor = {0.55f, 0.53f, 0.5f}, .roughness = 0.8f});
    uint32_t gold = scene.AddMaterial({.name = "Gold", .baseColor = {1.0f, 0.78f, 0.34f}, .metallic = 1, .roughness = 0.0f});

    // Objects: a shape with its materials. A primitive is built into the engine (Primitives::); any other shape is
    // a .slang file. Declare an Object, then add it to the scene where it goes; add the same Object again to place
    // it many times.
    Object floor("Floor", Primitives::Box({20, 1, 20}), {stone});
    floor.colliders = {Collider::Box({20, 1, 20})};
    scene.Add(floor.At({0, -0.5f, 0}));

    // A torus standing on its edge: an Object's transform turns it as well as places it.
    Object ring("Ring", Primitives::Torus(0.6f, 0.15f), {gold});
    ring.local = {{1.5f, 0.75f, 0}, AxisAngle({1, 0, 0}, Radians(90)), 1.0f};
    scene.Add(ring);

    // A ball of glass, faintly blue where it is thick: what is behind it shows through, and its shadow is tinted.
    uint32_t glass = scene.AddMaterial(Glass("Glass", {0.55f, 0.8f, 1.0f}, 0.4f));
    scene.Add(Object("Glass ball", Primitives::Sphere(0.45f), {glass}).At({0.2f, 0.45f, 1.2f}));

    // Ready-made Objects from the library in content/objects, which bring their shapes and materials.
    // The blob is a stone sphere melted into a red rounded box. Dynamic, as update changes its shape every frame
    // (see below).
    Object blob = Objects::Blob(scene, 0.6f, 0.2f);
    blob.dynamic = true;
    uint32_t blobObject = scene.Add(blob.At({-1.5f, 0, 0}));

    scene.Add(Objects::FlutedColumn(scene, 0.3f, 3).At({0, 0, -2.5f}));
    scene.Add(Objects::LampPost(scene).At({2.5f, 0, -2}));
    scene.AddPointLight({2.5f, Objects::kLampPostBulbHeight, -2}, {2.2f, 1.6f, 1.0f}, 6, Objects::kLampPostBulbRadius);

    // Edit and save content/objects/table/shapes/table.slang while this runs, and the table changes.
    scene.Add(Objects::Table(scene).At({-2.5f, 0, -2}, 20));

    scene.AddCamera({0, 1.6f, 6}, {0, 0.8f, 0});

    // The game loop: runs once per frame, before the frame is drawn.
    bool orbiting = false;
    float angle = 0;
    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
    auto update = [&](Frame& frame) {
        player.Update(frame);
        if (frame.KeyPressed(ScanCode::Tab)) orbiting = !orbiting;
        if (orbiting) {
            angle += 0.4f * frame.dt;  // radians per second
            frame.camera.position = {6 * std::sin(angle), 2.0f, 6 * std::cos(angle)};
            frame.camera.yaw = angle;  // keeps the origin straight ahead
            frame.camera.pitch = Radians(-12);
        }
        // The ball breathes. The values of a shape's Params are read from a buffer, so this needs no compile.
        frame.scene.objects[blobObject].params["radius"] = 0.6f + 0.15f * std::sin(2 * frame.time);
    };

    return RunApp(argc, argv, scene, {.title = "Hello"}, update);
}
