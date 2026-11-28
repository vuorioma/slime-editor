#include "core/Physics.h"

#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>
#include <map>
#include <utility>

namespace {

// A scene with one Object, which is the floor: its top is at y = 0 when it sits at the origin.
Scene SceneWith(Object object) {
    Scene scene;
    scene.AddMaterial({});
    scene.Add(std::move(object));
    return scene;
}

Object Floor(Shape shape) {
    Object floor("Floor", std::move(shape), {0});
    floor.collision = true;
    return floor;
}

// Distance straight down from 5 m above the origin to the first collision surface.
std::optional<float> DropDistance(const Scene& scene) {
    PhysicsWorld world(scene);
    return world.Raycast({0, 5, 0}, {0, -1, 0}, 10);
}

}  // namespace

TEST_CASE("a box floor becomes a box body, placed by its Object") {
    Object floor = Floor(Sdf::Box(10, 1, 10));
    floor.local.position = {0, -0.5f, 0};
    Scene scene = SceneWith(floor);

    PhysicsWorld world(scene);
    CHECK(world.BodyCount() == 1);
    std::optional<float> hit = world.Raycast({0, 5, 0}, {0, -1, 0}, 10);
    REQUIRE(hit);
    CHECK(*hit == doctest::Approx(5.0f));
}

TEST_CASE("a floor moved inside its shape is still a primitive body") {
    Scene scene = SceneWith(Floor(Sdf::Box(10, 1, 10).Move(0, -0.5f, 0)));
    std::optional<float> hit = DropDistance(scene);
    REQUIRE(hit);
    CHECK(*hit == doctest::Approx(5.0f));
}

TEST_CASE("a scaled Object scales its body") {
    Object floor = Floor(Sdf::Box(10, 1, 10));
    floor.local.position = {0, -1, 0};
    floor.local.scale = 2;  // the top is at -1 + 2 * 0.5 = 0
    std::optional<float> hit = DropDistance(SceneWith(floor));
    REQUIRE(hit);
    CHECK(*hit == doctest::Approx(5.0f));
}

TEST_CASE("a plane floor becomes a plane body") {
    std::optional<float> hit = DropDistance(SceneWith(Floor(Sdf::Plane({0, 1, 0}, 0))));
    REQUIRE(hit);
    CHECK(*hit == doctest::Approx(5.0f));
}

TEST_CASE("a rounded floor is baked into a mesh that still stands at the same height") {
    Scene scene = SceneWith(Floor(Sdf::Box(10, 1, 10, 0.2f).Move(0, -0.5f, 0)));
    PhysicsWorld world(scene);
    CHECK(world.BodyCount() == 1);
    std::optional<float> hit = world.Raycast({0, 5, 0}, {0, -1, 0}, 10);
    REQUIRE(hit);
    CHECK(*hit == doctest::Approx(5.0f).epsilon(0.02));
}

TEST_CASE("an Object without the collision flag has no body") {
    Object floor = Floor(Sdf::Box(10, 1, 10));
    floor.collision = false;
    Scene scene = SceneWith(floor);
    PhysicsWorld world(scene);
    CHECK(world.BodyCount() == 0);
    CHECK_FALSE(world.Raycast({0, 5, 0}, {0, -1, 0}, 10));
}

TEST_CASE("the baked sphere is closed, on its surface and faces out") {
    TriangleMesh mesh = BakeMesh(Sdf::Sphere(1), 0.1f);
    REQUIRE(!mesh.triangles.empty());

    float worstError = 0;
    for (float3 v : mesh.vertices) worstError = std::max(worstError, std::abs(Length(v) - 1.0f));
    CHECK(worstError < 0.02f);

    bool facesOut = true;
    std::map<std::pair<uint32_t, uint32_t>, int> edgeUses;
    for (size_t t = 0; t < mesh.triangles.size(); t += 3) {
        uint32_t a = mesh.triangles[t], b = mesh.triangles[t + 1], c = mesh.triangles[t + 2];
        float3 normal = Cross(mesh.vertices[b] - mesh.vertices[a], mesh.vertices[c] - mesh.vertices[a]);
        float3 centroid = (mesh.vertices[a] + mesh.vertices[b] + mesh.vertices[c]) * (1.0f / 3.0f);
        if (Dot(normal, centroid) <= 0) facesOut = false;
        for (auto [from, to] : {std::pair{a, b}, std::pair{b, c}, std::pair{c, a}}) edgeUses[{std::min(from, to), std::max(from, to)}]++;
    }
    CHECK(facesOut);
    for (const auto& [edge, uses] : edgeUses) CHECK(uses == 2);
}

TEST_CASE("a movable collider fails validation") {
    Object floor = Floor(Sdf::Box(10, 1, 10));
    floor.movable = true;
    CHECK_FALSE(SceneWith(floor).Validate().empty());
}

TEST_CASE("the physics world steps without changing static floors") {
    Scene scene = SceneWith(Floor(Sdf::Box(10, 1, 10)));
    PhysicsWorld world(scene);
    world.Step(1.0f / 60.0f);
    CHECK(world.BodyCount() == 1);
    CHECK(world.Raycast({0, 5, 0}, {0, -1, 0}, 10).has_value());
}

TEST_CASE("an upright capsule falls onto a floor, stands on it and walks sideways") {
    Scene scene = SceneWith(Floor(Sdf::Box(10, 1, 10).Move(0, -0.5f, 0)));
    PhysicsWorld world(scene);
    uint32_t player = world.AddUprightCapsule({0, 3, 0}, 0.3f, 0.6f);

    // Falls for three seconds: its center rests at the floor plus half height plus radius. Jolt lets bodies sink
    // into a floor by up to 2 cm (its penetration slop), so the height is checked to within 3 cm.
    for (int i = 0; i < 180; ++i) world.Step(1.0f / 60.0f);
    CHECK(world.Position(player).y == doctest::Approx(0.9f).epsilon(0.03));

    for (int i = 0; i < 60; ++i) {
        world.SetVelocity(player, {2, 0, 0});
        world.Step(1.0f / 60.0f);
    }
    float3 position = world.Position(player);
    CHECK(position.x == doctest::Approx(2.0f).epsilon(0.1));
    CHECK(position.y == doctest::Approx(0.9f).epsilon(0.03));
}

TEST_CASE("a raycast can pass through the capsule it starts from, and teleporting stops the capsule") {
    Scene scene = SceneWith(Floor(Sdf::Box(10, 1, 10).Move(0, -0.5f, 0)));
    PhysicsWorld world(scene);
    uint32_t player = world.AddUprightCapsule({0, 3, 0}, 0.3f, 0.6f);
    // Straight down from above the capsule: it is hit first unless it is ignored.
    CHECK(world.Raycast({0, 5, 0}, {0, -1, 0}, 10).value_or(0) == doctest::Approx(1.1f).epsilon(0.01));
    std::optional<float> below = world.Raycast({0, 5, 0}, {0, -1, 0}, 10, player);
    REQUIRE(below);
    CHECK(*below == doctest::Approx(5.0f));

    world.SetVelocity(player, {0, 3, 0});
    world.Teleport(player, {4, 2, 0});
    CHECK(world.Position(player).x == doctest::Approx(4.0f));
    CHECK(world.Velocity(player).y == doctest::Approx(0.0f).epsilon(0.01));
}
