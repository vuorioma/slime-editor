#include "core/Physics.h"
#include "core/Primitives.h"
#include "objects/Objects.h"

#include <doctest/doctest.h>

#include <utility>

namespace {

// A scene with one Object, which is the floor.
Scene SceneWith(Object object) {
    Scene scene;
    scene.Add(std::move(object));
    return scene;
}

// An Object without a shape that collides as a 10 x 1 x 10 m box centered on it.
Object Floor(float3 center = {}) {
    Object floor;
    floor.name = "Floor";
    floor.colliders = {Collider::Box({10, 1, 10}, center)};
    return floor;
}

// Distance straight down from 5 m above the origin to the first collision surface.
std::optional<float> DropDistance(const Scene& scene) {
    PhysicsWorld world(scene);
    return world.Raycast({0, 5, 0}, {0, -1, 0}, 10);
}

}  // namespace

TEST_CASE("a box collider becomes a body, placed by its Object") {
    Object floor = Floor();
    floor.local.position = {0, -0.5f, 0};
    Scene scene = SceneWith(floor);

    PhysicsWorld world(scene);
    CHECK(world.BodyCount() == 1);
    std::optional<float> hit = world.Raycast({0, 5, 0}, {0, -1, 0}, 10);
    REQUIRE(hit);
    CHECK(*hit == doctest::Approx(5.0f));
}

TEST_CASE("a collider is placed by its own center and rotation inside its Object") {
    std::optional<float> hit = DropDistance(SceneWith(Floor({0, -0.5f, 0})));
    REQUIRE(hit);
    CHECK(*hit == doctest::Approx(5.0f));

    // A 4 x 1 x 1 m beam turned to stand on end reaches 2 m up.
    Object post;
    post.colliders = {Collider::Box({4, 1, 1}, {}, AxisAngle({0, 0, 1}, Radians(90)))};
    hit = DropDistance(SceneWith(post));
    REQUIRE(hit);
    CHECK(*hit == doctest::Approx(3.0f));
}

TEST_CASE("a scaled Object scales its colliders") {
    Object floor = Floor();
    floor.local.position = {0, -1, 0};
    floor.local.scale = 2;  // the top is at -1 + 2 * 0.5 = 0
    std::optional<float> hit = DropDistance(SceneWith(floor));
    REQUIRE(hit);
    CHECK(*hit == doctest::Approx(5.0f));
}

TEST_CASE("an Object's colliders are one body, and a thin one still stands") {
    Object steps;
    steps.colliders = {Collider::Box({10, 0.02f, 10}, {0, -0.01f, 0}), Collider::Box({1, 1, 1}, {3, 0.5f, 0})};
    Scene scene = SceneWith(steps);
    PhysicsWorld world(scene);
    CHECK(world.BodyCount() == 1);
    CHECK(world.Raycast({0, 5, 0}, {0, -1, 0}, 10).value_or(0) == doctest::Approx(5.0f));
    CHECK(world.Raycast({3, 5, 0}, {0, -1, 0}, 10).value_or(0) == doctest::Approx(4.0f));
}

TEST_CASE("an Object without colliders has no body, whatever its shape") {
    Scene scene;
    scene.AddMaterial({});
    scene.Add(Object("Box", Primitives::Box(10, 1, 10), {0}));
    PhysicsWorld world(scene);
    CHECK(world.BodyCount() == 0);
    CHECK_FALSE(world.Raycast({0, 5, 0}, {0, -1, 0}, 10));
}

TEST_CASE("a body follows its Object's colliders when it is built again") {
    Scene scene = SceneWith(Floor({0, -0.5f, 0}));
    PhysicsWorld world(scene);
    scene.objects[0].colliders = {Collider::Box({10, 3, 10}, {0, -0.5f, 0})};
    world.RebuildBody(scene, 0);
    CHECK(world.BodyCount() == 1);
    CHECK(world.Raycast({0, 5, 0}, {0, -1, 0}, 10).value_or(0) == doctest::Approx(4.0f));

    scene.objects[0].colliders.clear();
    world.RebuildBody(scene, 0);
    CHECK(world.BodyCount() == 0);
}

TEST_CASE("a movable Object with colliders fails validation") {
    Object floor = Floor();
    floor.movable = true;
    CHECK_FALSE(SceneWith(floor).Validate().empty());
}

TEST_CASE("the physics world steps without changing static floors") {
    Scene scene = SceneWith(Floor());
    PhysicsWorld world(scene);
    world.Step(1.0f / 60.0f);
    CHECK(world.BodyCount() == 1);
    CHECK(world.Raycast({0, 5, 0}, {0, -1, 0}, 10).has_value());
}

TEST_CASE("an upright capsule falls onto a floor, stands on it and walks sideways") {
    Scene scene = SceneWith(Floor({0, -0.5f, 0}));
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
    Scene scene = SceneWith(Floor({0, -0.5f, 0}));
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
