// The hall example (examples/hall) with every shape written in SEAL: the library's objects, whose shapes are .seal
// files, and the hall's own boxes and balls from shapes/block.seal and shapes/ball.seal, in place of Primitives::.
// The same scene, the same materials, the same places.
// F1 to F3 choose how to move; Escape frees the mouse.

#include "Engine.h"

namespace {

// The SEAL shape of a file of this example.
Shape ExampleShape(const std::string& name) { return Shape::Load(ContentPath("examples/hall2/shapes/" + name + ".seal")); }

// A box size big, rounded by rounding, and a ball: as Primitives::Box and Primitives::Sphere. Their one slot is the
// fallback, slot 0.
Object Block(const char* name, float3 size, float rounding, uint32_t material) {
    return Object(name, ExampleShape("block"), {{"size", size}, {"rounding", rounding}}, std::vector<uint32_t>{material});
}
Object Ball(const char* name, float radius, uint32_t material) {
    return Object(name, ExampleShape("ball"), {{"radius", radius}}, std::vector<uint32_t>{material});
}

// examples/hall/Hall.cpp's BuildHall, with the shapes above for Primitives::.
Scene BuildHall2() {
    Scene scene;
    // The hall's own surfaces; the furniture and lamps bring theirs.
    uint32_t floorTiles = scene.AddMaterial(Textured("FloorTiles", "FloorTiles", 3, 0.9f));
    uint32_t plaster = scene.AddMaterial(Tinted("Plaster", {1, 0.96f, 0.9f}, "Plaster", 2, 0.85f));
    uint32_t beamWood = scene.AddMaterial(Textured("BeamWood", "BeamWood", 2, 0.7f, 0.85f));
    uint32_t concrete = scene.AddMaterial(Textured("Concrete", "Concrete", 2, 0.85f));
    uint32_t marble = scene.AddMaterial(Textured("Marble", "Marble", 1, 0.25f));
    uint32_t metalOrange = scene.AddMaterial(Tinted("MetalOrange", {1, 0.6f, 0.3f}, "MetalPlates", 1.5f, 0.45f));
    uint32_t metalBlue = scene.AddMaterial(Tinted("MetalBlue", {0.5f, 0.75f, 1}, "MetalPlates", 1.5f, 0.45f));
    uint32_t redPaint = scene.AddMaterial(Plain("RedPaint", {0.8f, 0.1f, 0.1f}, 0.35f));

    Object floor = Block("Floor", {24, 1, 24}, 0, floorTiles);
    floor.colliders = {Collider::Box({24, 1, 24})};
    scene.Add(floor.At({0, -0.5f, 0}));

    // Outer walls, 3.25 m tall.
    Object wallX = Block("Wall", {24.6f, 3.25f, 0.3f}, 0, plaster);
    Object wallZ = Block("Wall", {0.3f, 3.25f, 24}, 0, plaster);
    wallX.colliders = {Collider::Box({24.6f, 3.25f, 0.3f})};
    wallZ.colliders = {Collider::Box({0.3f, 3.25f, 24})};
    scene.Add(wallX.At({0, 1.625f, -12.15f}));
    scene.Add(wallX.At({0, 1.625f, 12.15f}));
    scene.Add(wallZ.At({-12.15f, 1.625f, 0}));
    scene.Add(wallZ.At({12.15f, 1.625f, 0}));

    // The partition: one wall with a 3 m wide, 2.5 m tall doorway carved out at z = 0. It collides as the wall on
    // either side of the doorway and the lintel above it.
    Object partition = Objects::WallWithDoorway(scene, 24, 3.25f, 0.3f, 3, 2.5f);
    partition.colliders = {Collider::Box({0.3f, 3.25f, 10.5f}, {0, 1.625f, -6.75f}), Collider::Box({0.3f, 3.25f, 10.5f}, {0, 1.625f, 6.75f}),
                           Collider::Box({0.3f, 0.75f, 3}, {0, 2.875f, 0})};
    scene.Add(partition);

    // Roof beams resting on the walls.
    Object beam = Block("Beam", {24, 0.25f, 0.24f}, 0.01f, beamWood);
    for (float z : {-6.0f, 0.0f, 6.0f}) scene.Add(beam.At({0, 3.125f, z}));

    // Platforms, each a jump higher than the last; from the top one the partition is in reach.
    const std::pair<Object, float3> platforms[] = {
        {Block("Platform", {2, 0.4f, 2}, 0.05f, metalOrange), {9.5f, 0.2f, -4}},
        {Block("Platform", {2, 0.9f, 2}, 0.05f, metalOrange), {10.5f, 0.45f, -6.5f}},
        {Block("Platform", {2.4f, 1.4f, 1.6f}, 0.05f, metalOrange), {8, 0.7f, -7.8f}},
        {Block("Platform", {2, 0.3f, 1.6f}, 0.05f, metalBlue), {5, 1.8f, -7.8f}},
        {Block("Platform", {1.6f, 0.24f, 1.6f}, 0.05f, metalBlue), {2, 2.4f, -9.5f}},
    };
    for (const auto& [platform, pos] : platforms) scene.Add(platform.At(pos));

    // The loose things (crates, barrels, the balls on the tables) are kinematic: Jolt simulates them, so the player
    // can knock them about.
    auto loose = [](Object object, std::vector<Collider> colliders) {
        object.dynamic = true;
        object.kinematic = true;
        object.colliders = std::move(colliders);
        return object;
    };

    // Statue on a pedestal; crates and barrels by the east wall, some of darker wood.
    scene.Add(Block("Pedestal", {0.8f, 0.8f, 0.8f}, 0.02f, concrete).At({5.5f, 0.4f, 1.5f}));
    scene.Add(Ball("Statue", 0.45f, marble).At({5.5f, 1.25f, 1.5f}));
    Object crate = loose(Objects::Crate(scene), {Collider::Box({0.7f, 0.7f, 0.7f})});
    Object darkCrate = loose(Objects::Crate(scene, 0.7f, 0.88f), {Collider::Box({0.7f, 0.7f, 0.7f})});
    std::vector<Collider> barrelColliders = {Collider::Box({0.78f, 0.9f, 0.78f}, {0, 0.45f, 0})};
    scene.Add(crate.At({11, 0.35f, 3}));
    scene.Add(darkCrate.At({10.15f, 0.35f, 2.55f}, 20));
    scene.Add(crate.At({10.9f, 1.05f, 3.1f}, -8));
    scene.Add(loose(Objects::Barrel(scene, 0.88f), barrelColliders).At({11.2f, 0, 4.4f}));
    scene.Add(loose(Objects::Barrel(scene), barrelColliders).At({10.4f, 0, 5}));

    // Fluted columns under the outer beams, east of the partition.
    Object column = Objects::FlutedColumn(scene, 0.3f, 3);
    for (float3 pos : {float3{4, 0, -6}, float3{8, 0, -6}, float3{4, 0, 6}, float3{8, 0, 6}}) scene.Add(column.At(pos));

    // West hall: two dining sets, each a table with a chair on every side and a lamp above.
    Object table = Objects::DiningTable(scene);
    table.colliders = {Collider::Box({1.6f, 0.08f, 1.0f}, {0, 0.74f, 0})};  // its top, which the balls rest on
    Object chair = Objects::Chair(scene);
    Object ball = loose(Ball("Ball", 0.08f, redPaint), {Collider::Sphere(0.08f)});
    Object hangingLamp = Objects::HangingLamp(scene, 0.75f);
    for (float z : {-6.0f, 6.0f}) {
        float3 center = {-5, 0, z};
        scene.Add(table.At(center));
        scene.Add(ball.At(center + float3{0.3f, 0.86f, 0.1f}));
        const std::pair<float3, float> seats[] = {{{0, 0, 0.75f}, 0}, {{1.15f, 0, 0}, 90}, {{0, 0, -0.75f}, 180}, {{-1.15f, 0, 0}, 270}};
        for (auto [offset, yaw] : seats) scene.Add(chair.At(center + offset, yaw));
        float3 bulb = center + float3{0, 2.15f, 0};
        scene.Add(hangingLamp.At(bulb));
        scene.AddPointLight(bulb, {2.6f, 2.0f, 1.3f}, 6, Objects::kHangingLampBulbRadius);
    }

    // Bookshelves against the west wall, with a wall light between them.
    scene.Add(Objects::Bookshelf(scene, 1).At({-11.825f, 0, -1.2f}));
    scene.Add(Objects::Bookshelf(scene, 2).At({-11.825f, 0, 1.2f}));
    scene.Add(Objects::WallLight(scene).At({-12, 2, 0}));
    scene.AddPointLight({-12 + Objects::kWallLightBulbOffset, 2, 0}, {2.0f, 1.6f, 1.1f}, 5, Objects::kWallLightBulbRadius);

    // East hall lamp posts: two warm, one cool.
    Object warmPost = Objects::LampPost(scene);
    Object coolPost = Objects::LampPost(scene, Objects::kCoolBulb);
    struct Post {
        float x, z;
        float3 color;
        const Object& object;
    };
    for (const Post& post : {Post{2, 10, {2.2f, 1.6f, 1.0f}, warmPost}, Post{11, 10, {2.2f, 1.6f, 1.0f}, warmPost},
                             Post{11.2f, -10.8f, {0.8f, 1.4f, 2.8f}, coolPost}}) {
        scene.Add(post.object.At({post.x, 0, post.z}));
        scene.AddPointLight({post.x, Objects::kLampPostBulbHeight, post.z}, post.color, 6, Objects::kLampPostBulbRadius);
    }

    // Midday: blue sky with cumulus clouds. The sun comes from the sky image.
    scene.environment = Environment{};

    // The demo's spawn point at eye height, looking north (-Z) up the east hall.
    scene.AddCamera({6, 1.65f, 9}, {6, 1.65f, 8});
    return scene;
}

}  // namespace

int main(int argc, char** argv) {
    Scene scene = BuildHall2();
    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
    return RunApp(argc, argv, scene, {.title = "Hall (SEAL)"}, [&](Frame& frame) { player.Update(frame); });
}
