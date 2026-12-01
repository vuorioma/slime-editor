#include "core/Physics.h"
#include "core/Primitives.h"
#include "objects/Objects.h"

#include <doctest/doctest.h>

#include <cmath>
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

TEST_CASE("a kinematic Object is dynamic, has colliders and no parent; a dynamic one may have colliders") {
    Object floor = Floor();
    floor.dynamic = true;
    CHECK(SceneWith(floor).Validate().empty());
    floor.kinematic = true;
    CHECK(SceneWith(floor).Validate().empty());
    floor.dynamic = false;
    CHECK(SceneWith(floor).Validate().size() == 1);
    floor.dynamic = true;
    floor.colliders.clear();
    CHECK(SceneWith(floor).Validate().size() == 1);

    Scene scene = SceneWith(Floor());
    Object child = Floor();
    child.dynamic = child.kinematic = true;
    child.parent = 0;
    scene.Add(child);
    CHECK(scene.Validate().size() == 1);
}

TEST_CASE("a dynamic Object's body follows the Object over a step and pushes a capsule") {
    Scene scene = SceneWith(Floor({0, -0.5f, 0}));
    Object wall;
    wall.name = "Wall";
    wall.dynamic = true;
    wall.colliders = {Collider::Box({1, 2, 4}, {0, 1, 0})};
    wall.local.position = {-2, 0, 0};
    scene.Add(wall);
    PhysicsWorld world(scene);
    CHECK(world.BodyCount() == 2);
    uint32_t player = world.AddUprightCapsule({0, 0.95f, 0}, 0.3f, 0.6f);
    for (int i = 0; i < 30; ++i) world.Step(1.0f / 60.0f);  // the capsule settles on the floor

    // The wall slides 3 m along +X in a second, through where the capsule stands.
    for (int i = 1; i <= 60; ++i) {
        scene.objects[1].local.position.x = -2 + 3 * (float)i / 60;
        world.MoveBodies(scene, 1.0f / 60.0f);
        world.Step(1.0f / 60.0f);
    }
    // The wall's face is at x = 1.5: a ray along -X from x = 4 at knee height reaches it, and the capsule was pushed
    // ahead of it.
    CHECK(world.Raycast({4, 0.5f, 1.5f}, {-1, 0, 0}, 10).value_or(0) == doctest::Approx(2.5f).epsilon(0.01));
    CHECK(world.Position(player).x > 1.5f);
}

// A kinematic 1 m cube, its center at position.
Object Crate(float3 position) {
    Object crate;
    crate.name = "Crate";
    crate.dynamic = crate.kinematic = true;
    crate.colliders = {Collider::Box({1, 1, 1})};
    crate.local.position = position;
    return crate;
}

// Steps the world for seconds, with the kinematic Objects following their bodies.
void Simulate(PhysicsWorld& world, Scene& scene, float seconds) {
    for (int i = 0; i < (int)(seconds * 60); ++i) {
        world.MoveBodies(scene, 1.0f / 60.0f);
        world.Step(1.0f / 60.0f);
        world.ReadBodies(scene);
    }
}

TEST_CASE("a kinematic Object falls onto the floor, and another lands on it") {
    Scene scene = SceneWith(Floor({0, -0.5f, 0}));
    scene.Add(Crate({0, 3, 0}));
    scene.Add(Crate({0, 6, 0}));
    PhysicsWorld world(scene);
    Simulate(world, scene, 4);
    CHECK(scene.objects[1].local.position.y == doctest::Approx(0.5f).epsilon(0.02));
    CHECK(scene.objects[2].local.position.y == doctest::Approx(1.5f).epsilon(0.02));
    CHECK(std::abs(scene.objects[2].local.position.x) < 0.05f);
}

TEST_CASE("a kinematic Object that update moves has its body put there, at rest") {
    Scene scene = SceneWith(Floor({0, -0.5f, 0}));
    scene.Add(Crate({0, 3, 0}));
    PhysicsWorld world(scene);
    Simulate(world, scene, 0.5f);
    CHECK(scene.objects[1].local.position.y < 2.5f);  // falling

    scene.objects[1].local.position = {2, 5, 0};
    Simulate(world, scene, 1.0f / 60.0f);
    // From rest, one step of gravity moves it a few millimeters at most.
    CHECK(scene.objects[1].local.position.x == doctest::Approx(2.0f));
    CHECK(scene.objects[1].local.position.y == doctest::Approx(5.0f).epsilon(0.002));
}

TEST_CASE("a ball collider is round") {
    Object ball;
    ball.colliders = {Collider::Sphere(1, {0, 1, 0})};
    Scene scene = SceneWith(ball);
    PhysicsWorld world(scene);
    CHECK(world.Raycast({0, 5, 0}, {0, -1, 0}, 10).value_or(0) == doctest::Approx(3.0f));
    // Past the ball's edge where a box around it would still be hit.
    CHECK_FALSE(world.Raycast({0.8f, 5, 0.8f}, {0, -1, 0}, 10));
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


TEST_CASE("an upright capsule surfs a steep ramp of several boxes without losing speed along it") {
    // A 55 degree ramp along Z, rising toward -X, as five 4 m boxes end to end (a curved surf ramp's pieces), their
    // tops on a plane through the origin.
    const float slope = Radians(55);
    const float3 normal = {std::sin(slope), std::cos(slope), 0};
    quat tilt = AxisAngle({0, 0, 1}, -slope);
    Object ramp;
    for (int i = 0; i < 5; ++i) ramp.colliders.push_back(Collider::Box({8, 0.6f, 4}, normal * -0.3f + float3{0, 0, 2.0f + 4.0f * i}, tilt));
    Scene scene = SceneWith(ramp);
    PhysicsWorld world(scene);

    // Touching the ramp near the start of the second box, sliding along it at 20 m/s; each frame pushed into it, as
    // strafing into a ramp does. Too steep to stand on, it slides down while it keeps its speed along the ramp.
    uint32_t player = world.AddUprightCapsule(normal * 0.31f + float3{0, 0.6f, 5}, 0.3f, 0.6f);
    world.SetVelocity(player, {0, 0, 20});
    for (int i = 0; i < 36; ++i) {
        world.SetVelocity(player, world.Velocity(player) - normal * 0.5f);
        world.Step(1.0f / 60.0f);
    }
    CHECK(world.Velocity(player).z > 19.8f);
    CHECK(world.Position(player).z > 16.5f);
}
