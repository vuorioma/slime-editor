#include "content/Hall.h"

#include "content/Materials.h"
#include "content/Shapes.h"

namespace {

Transform At(float3 position, float yawDegrees = 0) { return {position, AxisAngle({0, 1, 0}, Radians(yawDegrees)), 1.0f}; }

}  // namespace

Scene BuildHall() {
    Scene scene;
    MaterialIds m = AddMaterials(scene);

    scene.AddShape("Floor", scene.AddTree(Sdf::Box(24, 1, 24)), At({0, -0.5f, 0}), {m.floorTiles});

    // Outer walls, 3.25 m tall.
    uint32_t wallX = scene.AddTree(Sdf::Box(24.6f, 3.25f, 0.3f));
    uint32_t wallZ = scene.AddTree(Sdf::Box(0.3f, 3.25f, 24));
    scene.AddShape("Wall", wallX, At({0, 1.625f, -12.15f}), {m.plaster});
    scene.AddShape("Wall", wallX, At({0, 1.625f, 12.15f}), {m.plaster});
    scene.AddShape("Wall", wallZ, At({-12.15f, 1.625f, 0}), {m.plaster});
    scene.AddShape("Wall", wallZ, At({12.15f, 1.625f, 0}), {m.plaster});

    // The partition: one wall with a 3 m wide, 2.5 m tall doorway carved out at z = 0.
    scene.AddShape("Partition", scene.AddTree(Shapes::WallWithDoorway(24, 3.25f, 0.3f, 3, 2.5f)), At({}), {m.brick});

    // Roof beams resting on the walls.
    uint32_t beam = scene.AddTree(Sdf::Box(24, 0.25f, 0.24f, 0.01f));
    for (float z : {-6.0f, 0.0f, 6.0f}) scene.AddShape("Beam", beam, At({0, 3.125f, z}), {m.beamWood});

    // Platforms, each a jump higher than the last; from the top one the partition is in reach.
    scene.AddShape("Platform", scene.AddTree(Sdf::Box(2, 0.4f, 2, 0.05f)), At({9.5f, 0.2f, -4}), {m.metalOrange});
    scene.AddShape("Platform", scene.AddTree(Sdf::Box(2, 0.9f, 2, 0.05f)), At({10.5f, 0.45f, -6.5f}), {m.metalOrange});
    scene.AddShape("Platform", scene.AddTree(Sdf::Box(2.4f, 1.4f, 1.6f, 0.05f)), At({8, 0.7f, -7.8f}), {m.metalOrange});
    scene.AddShape("Platform", scene.AddTree(Sdf::Box(2, 0.3f, 1.6f, 0.05f)), At({5, 1.8f, -7.8f}), {m.metalBlue});
    scene.AddShape("Platform", scene.AddTree(Sdf::Box(1.6f, 0.24f, 1.6f, 0.05f)), At({2, 2.4f, -9.5f}), {m.metalBlue});

    // Statue on a pedestal; crates and barrels by the east wall.
    scene.AddShape("Pedestal", scene.AddTree(Sdf::Box(0.8f, 0.8f, 0.8f, 0.02f)), At({5.5f, 0.4f, 1.5f}), {m.concrete});
    scene.AddShape("Statue", scene.AddTree(Sdf::Sphere(0.45f)), At({5.5f, 1.25f, 1.5f}), {m.marble});
    uint32_t crate = scene.AddTree(Shapes::Crate());
    scene.AddShape("Crate", crate, At({11, 0.35f, 3}), {m.crate});
    scene.AddShape("Crate", crate, At({10.15f, 0.35f, 2.55f}, 20), {m.crateDark});
    scene.AddShape("Crate", crate, At({10.9f, 1.05f, 3.1f}, -8), {m.crate});
    uint32_t barrel = scene.AddTree(Shapes::Barrel());
    scene.AddShape("Barrel", barrel, At({11.2f, 0, 4.4f}), {m.crateDark, m.iron});
    scene.AddShape("Barrel", barrel, At({10.4f, 0, 5}), {m.crate, m.iron});

    // Fluted columns under the outer beams, east of the partition.
    uint32_t column = scene.AddTree(Shapes::FlutedColumn(0.3f, 3));
    for (float3 at : {float3{4, 0, -6}, float3{8, 0, -6}, float3{4, 0, 6}, float3{8, 0, 6}}) scene.AddShape("Column", column, At(at), {m.concrete});

    // West hall: two dining sets, each a table with a chair on every side and a lamp above.
    uint32_t table = scene.AddTree(Shapes::Table());
    uint32_t chair = scene.AddTree(Shapes::Chair());
    uint32_t ball = scene.AddTree(Sdf::Sphere(0.08f));
    uint32_t hangingLamp = scene.AddTree(Shapes::HangingLamp(0.75f));
    for (float z : {-6.0f, 6.0f}) {
        float3 center = {-5, 0, z};
        scene.AddShape("Table", table, At(center), {m.tableWood});
        scene.AddShape("Ball", ball, At(center + float3{0.3f, 0.86f, 0.1f}), {m.redPaint});
        const std::pair<float3, float> seats[] = {{{0, 0, 0.75f}, 0}, {{1.15f, 0, 0}, 90}, {{0, 0, -0.75f}, 180}, {{-1.15f, 0, 0}, 270}};
        for (auto [offset, yaw] : seats) scene.AddShape("Chair", chair, At(center + offset, yaw), {m.darkWood});
        float3 bulb = center + float3{0, 2.15f, 0};
        scene.AddShape("HangingLamp", hangingLamp, At(bulb), {m.cord, m.bulbWarm});
        scene.AddPointLight(bulb, {2.6f, 2.0f, 1.3f}, 6, Shapes::kHangingLampBulbRadius);
    }

    // Bookshelves against the west wall, with a wall light between them.
    std::vector<uint32_t> shelfMaterials = {m.shelfWood};
    shelfMaterials.insert(shelfMaterials.end(), m.bookCovers.begin(), m.bookCovers.end());
    scene.AddShape("Bookshelf", scene.AddTree(Shapes::Bookshelf(1)), At({-11.825f, 0, -1.2f}), shelfMaterials);
    scene.AddShape("Bookshelf", scene.AddTree(Shapes::Bookshelf(2)), At({-11.825f, 0, 1.2f}), shelfMaterials);
    scene.AddShape("WallLight", scene.AddTree(Shapes::WallLight()), At({-12, 2, 0}), {m.metalDark, m.bulbWarm});
    scene.AddPointLight({-12 + Shapes::kWallLightBulbOffset, 2, 0}, {2.0f, 1.6f, 1.1f}, 5, Shapes::kWallLightBulbRadius);

    // East hall lamp posts.
    uint32_t lampPost = scene.AddTree(Shapes::LampPost());
    struct Post {
        float x, z;
        float3 color;
        uint32_t bulb;
    };
    for (const Post& post : {Post{2, 10, {2.2f, 1.6f, 1.0f}, m.bulbWarm}, Post{11, 10, {2.2f, 1.6f, 1.0f}, m.bulbWarm},
                             Post{11.2f, -10.8f, {0.8f, 1.4f, 2.8f}, m.bulbCool}}) {
        scene.AddShape("LampPost", lampPost, At({post.x, 0, post.z}), {m.metalDark, post.bulb});
        scene.AddPointLight({post.x, Shapes::kLampPostBulbHeight, post.z}, post.color, 6, Shapes::kLampPostBulbRadius);
    }

    // Midday: blue sky with cumulus clouds. The sun comes from the sky image.
    scene.environment = Environment{};

    // The demo's spawn point at eye height, looking north (-Z) up the east hall.
    Object camera;
    camera.name = "Camera";
    camera.local.position = {6, 1.65f, 9};
    camera.camera = CameraComponent{};
    scene.AddObject(std::move(camera));
    return scene;
}
