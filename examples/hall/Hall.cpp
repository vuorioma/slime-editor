#include "Hall.h"

#include "materials/Materials.h"
#include "shapes/Shapes.h"

Scene BuildHall() {
    Scene scene;
    MaterialIds m = AddMaterials(scene);

    Object floor("Floor", Sdf::Box(24, 1, 24), {m.floorTiles});
    scene.Add(floor.At({0, -0.5f, 0}));

    // Outer walls, 3.25 m tall.
    Object wallX("Wall", Sdf::Box(24.6f, 3.25f, 0.3f), {m.plaster});
    Object wallZ("Wall", Sdf::Box(0.3f, 3.25f, 24), {m.plaster});
    scene.Add(wallX.At({0, 1.625f, -12.15f}));
    scene.Add(wallX.At({0, 1.625f, 12.15f}));
    scene.Add(wallZ.At({-12.15f, 1.625f, 0}));
    scene.Add(wallZ.At({12.15f, 1.625f, 0}));

    // The partition: one wall with a 3 m wide, 2.5 m tall doorway carved out at z = 0.
    Object partition("Partition", Shapes::WallWithDoorway(24, 3.25f, 0.3f, 3, 2.5f), {m.brick});
    scene.Add(partition);

    // Roof beams resting on the walls.
    Object beam("Beam", Sdf::Box(24, 0.25f, 0.24f, 0.01f), {m.beamWood});
    for (float z : {-6.0f, 0.0f, 6.0f}) scene.Add(beam.At({0, 3.125f, z}));

    // Platforms, each a jump higher than the last; from the top one the partition is in reach.
    const std::pair<Object, float3> platforms[] = {
        {Object("Platform", Sdf::Box(2, 0.4f, 2, 0.05f), {m.metalOrange}), {9.5f, 0.2f, -4}},
        {Object("Platform", Sdf::Box(2, 0.9f, 2, 0.05f), {m.metalOrange}), {10.5f, 0.45f, -6.5f}},
        {Object("Platform", Sdf::Box(2.4f, 1.4f, 1.6f, 0.05f), {m.metalOrange}), {8, 0.7f, -7.8f}},
        {Object("Platform", Sdf::Box(2, 0.3f, 1.6f, 0.05f), {m.metalBlue}), {5, 1.8f, -7.8f}},
        {Object("Platform", Sdf::Box(1.6f, 0.24f, 1.6f, 0.05f), {m.metalBlue}), {2, 2.4f, -9.5f}},
    };
    for (const auto& [platform, pos] : platforms) scene.Add(platform.At(pos));

    // Statue on a pedestal; crates and barrels by the east wall.
    Object pedestal("Pedestal", Sdf::Box(0.8f, 0.8f, 0.8f, 0.02f), {m.concrete});
    Object statue("Statue", Sdf::Sphere(0.45f), {m.marble});
    scene.Add(pedestal.At({5.5f, 0.4f, 1.5f}));
    scene.Add(statue.At({5.5f, 1.25f, 1.5f}));
    Shape crateShape = Shapes::Crate();
    Object crate("Crate", crateShape, {m.crate});
    Object darkCrate("Crate", crateShape, {m.crateDark});
    scene.Add(crate.At({11, 0.35f, 3}));
    scene.Add(darkCrate.At({10.15f, 0.35f, 2.55f}, 20));
    scene.Add(crate.At({10.9f, 1.05f, 3.1f}, -8));
    Shape barrelShape = Shapes::Barrel();
    Object barrel("Barrel", barrelShape, {m.crate, m.iron});
    Object darkBarrel("Barrel", barrelShape, {m.crateDark, m.iron});
    scene.Add(darkBarrel.At({11.2f, 0, 4.4f}));
    scene.Add(barrel.At({10.4f, 0, 5}));

    // Fluted columns under the outer beams, east of the partition.
    Object column("Column", Shapes::FlutedColumn(0.3f, 3), {m.concrete});
    for (float3 pos : {float3{4, 0, -6}, float3{8, 0, -6}, float3{4, 0, 6}, float3{8, 0, 6}}) scene.Add(column.At(pos));

    // West hall: two dining sets, each a table with a chair on every side and a lamp above.
    Object table("Table", Shapes::Table(), {m.tableWood});
    Object chair("Chair", Shapes::Chair(), {m.darkWood});
    Object ball("Ball", Sdf::Sphere(0.08f), {m.redPaint});
    Object hangingLamp("HangingLamp", Shapes::HangingLamp(0.75f), {m.cord, m.bulbWarm});
    for (float z : {-6.0f, 6.0f}) {
        float3 center = {-5, 0, z};
        scene.Add(table.At(center));
        scene.Add(ball.At(center + float3{0.3f, 0.86f, 0.1f}));
        const std::pair<float3, float> seats[] = {{{0, 0, 0.75f}, 0}, {{1.15f, 0, 0}, 90}, {{0, 0, -0.75f}, 180}, {{-1.15f, 0, 0}, 270}};
        for (auto [offset, yaw] : seats) scene.Add(chair.At(center + offset, yaw));
        float3 bulb = center + float3{0, 2.15f, 0};
        scene.Add(hangingLamp.At(bulb));
        scene.AddPointLight(bulb, {2.6f, 2.0f, 1.3f}, 6, Shapes::kHangingLampBulbRadius);
    }

    // Bookshelves against the west wall, with a wall light between them.
    std::vector<uint32_t> shelfMaterials = {m.shelfWood};
    shelfMaterials.insert(shelfMaterials.end(), m.bookCovers.begin(), m.bookCovers.end());
    Object southShelf("Bookshelf", Shapes::Bookshelf(1), shelfMaterials);
    Object northShelf("Bookshelf", Shapes::Bookshelf(2), shelfMaterials);
    Object wallLight("WallLight", Shapes::WallLight(), {m.metalDark, m.bulbWarm});
    scene.Add(southShelf.At({-11.825f, 0, -1.2f}));
    scene.Add(northShelf.At({-11.825f, 0, 1.2f}));
    scene.Add(wallLight.At({-12, 2, 0}));
    scene.AddPointLight({-12 + Shapes::kWallLightBulbOffset, 2, 0}, {2.0f, 1.6f, 1.1f}, 5, Shapes::kWallLightBulbRadius);

    // East hall lamp posts.
    Shape lampPost = Shapes::LampPost();
    Object warmPost("LampPost", lampPost, {m.metalDark, m.bulbWarm});
    Object coolPost("LampPost", lampPost, {m.metalDark, m.bulbCool});
    struct Post {
        float x, z;
        float3 color;
        const Object& object;
    };
    for (const Post& post : {Post{2, 10, {2.2f, 1.6f, 1.0f}, warmPost}, Post{11, 10, {2.2f, 1.6f, 1.0f}, warmPost},
                             Post{11.2f, -10.8f, {0.8f, 1.4f, 2.8f}, coolPost}}) {
        scene.Add(post.object.At({post.x, 0, post.z}));
        scene.AddPointLight({post.x, Shapes::kLampPostBulbHeight, post.z}, post.color, 6, Shapes::kLampPostBulbRadius);
    }

    // Midday: blue sky with cumulus clouds. The sun comes from the sky image.
    scene.environment = Environment{};

    // The demo's spawn point at eye height, looking north (-Z) up the east hall.
    scene.AddCamera({6, 1.65f, 9}, {6, 1.65f, 8});
    return scene;
}
