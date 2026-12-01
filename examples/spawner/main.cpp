// Spawned Objects: random primitives, turned every which way, appear over a floor, a few a second, and after their
// lifetime they are gone. Each is spawned at run time (Frame::Spawn), kinematic, with one box collider around it, so
// Jolt drops it: it bounces and tumbles off the floor and the others, piles up, and pushes the player out of its way.
// F1 to F3 choose how to move.

#include "Engine.h"

#include <cmath>
#include <deque>
#include <random>

namespace {

constexpr float kFloorSize = 30.0f;
constexpr float kSpawnArea = 10.0f;     // the square the Objects fall into, centered on the floor
constexpr float kSpawnHeight = 10.0f;   // above the floor
constexpr float kSpawnInterval = 0.2f;  // seconds between two
constexpr float kLifetime = 20.0f;      // seconds from spawning to despawning

// A turn picked evenly among all turns: a random direction in four dimensions.
quat RandomRotation(std::mt19937& random) {
    std::normal_distribution<float> normal;
    float x = normal(random), y = normal(random), z = normal(random), w = normal(random);
    float length = std::sqrt(x * x + y * y + z * z + w * w);
    return {x / length, y / length, z / length, w / length};
}

constexpr int kKinds = 10;

// A primitive of a kind, its sizes random, and half the size of its box: each is centered on its origin
// (core/Primitives.h).
std::pair<ShapeWithParams, float3> Primitive(int kind, std::mt19937& random) {
    auto uniform = [&](float lo, float hi) { return std::uniform_real_distribution<float>(lo, hi)(random); };
    switch (kind) {
    case 0: {
        float3 size = {uniform(0.4f, 1.2f), uniform(0.3f, 1.0f), uniform(0.4f, 1.2f)};
        return {Primitives::Box(size, 0.03f), size * 0.5f};
    }
    case 1: {
        float r = uniform(0.25f, 0.6f);
        return {Primitives::Sphere(r), {r, r, r}};
    }
    case 2: {
        float r = uniform(0.15f, 0.35f), h = 2 * r + uniform(0.3f, 0.8f);
        return {Primitives::Capsule(r, h), {r, h * 0.5f, r}};
    }
    case 3: {
        float r = uniform(0.2f, 0.5f), h = uniform(0.3f, 1.2f);
        return {Primitives::Cylinder(r, h, 0.02f), {r, h * 0.5f, r}};
    }
    case 4: {
        float r = uniform(0.3f, 0.6f), h = uniform(0.5f, 1.2f);
        return {Primitives::Cone(h, r), {r, h * 0.5f, r}};
    }
    case 5: {
        float major = uniform(0.3f, 0.6f), minor = uniform(0.08f, 0.18f);
        return {Primitives::Torus(major, minor), {major + minor, minor, major + minor}};
    }
    case 6: {
        float r = uniform(0.3f, 0.6f);
        return {Primitives::Octahedron(r), {r, r, r}};
    }
    case 7: {
        float base = uniform(0.5f, 1.2f), h = uniform(0.4f, 1.0f);
        return {Primitives::Pyramid(base, h), {base * 0.5f, h * 0.5f, base * 0.5f}};
    }
    case 8: {
        // The radius reaches the middle of a side; the corners, on X, are further out.
        float r = uniform(0.2f, 0.45f), h = uniform(0.3f, 1.0f);
        return {Primitives::HexPrism(r, h), {r * 2 / std::sqrt(3.0f), h * 0.5f, r}};
    }
    default: {
        float3 radii = {uniform(0.25f, 0.6f), uniform(0.2f, 0.5f), uniform(0.25f, 0.6f)};
        return {Primitives::Ellipsoid(radii), radii};
    }
    }
}

}  // namespace

int main(int argc, char** argv) {
    Scene scene;
    uint32_t floorMaterial = scene.AddMaterial(Plain("Floor", {0.45f, 0.45f, 0.47f}, 0.85f));
    std::vector<uint32_t> materials = {
        scene.AddMaterial(Plain("Red", {0.8f, 0.12f, 0.1f}, 0.4f)),
        scene.AddMaterial(Plain("Orange", {0.95f, 0.45f, 0.08f}, 0.5f)),
        scene.AddMaterial(Plain("Yellow", {0.95f, 0.8f, 0.15f}, 0.35f)),
        scene.AddMaterial(Plain("Green", {0.2f, 0.6f, 0.2f}, 0.6f)),
        scene.AddMaterial(Plain("Teal", {0.1f, 0.55f, 0.6f}, 0.3f)),
        scene.AddMaterial(Plain("Blue", {0.15f, 0.3f, 0.85f}, 0.45f)),
        scene.AddMaterial(Plain("Violet", {0.5f, 0.2f, 0.75f}, 0.5f)),
        scene.AddMaterial(Plain("White", {0.9f, 0.9f, 0.88f}, 0.7f)),
        scene.AddMaterial(Plain("Steel", {0.75f, 0.75f, 0.78f}, 0.25f, 1.0f)),
        scene.AddMaterial(Plain("Copper", {0.95f, 0.6f, 0.45f}, 0.3f, 1.0f)),
    };

    Object floor("Floor", Primitives::Box({kFloorSize, 1, kFloorSize}), {floorMaterial});
    floor.colliders = {Collider::Box({kFloorSize, 1, kFloorSize})};
    scene.Add(floor.At({0, -0.5f, 0}));

    // No Object shows the other primitives at the start: they are compiled with the scene so that spawned ones can.
    std::mt19937 random(7);
    for (int kind = 0; kind < kKinds; ++kind) scene.AddShape(Primitive(kind, random).first.shape);

    scene.AddCamera({0, 4, 14}, {0, 1.5f, 0});

    // The spawned Objects, oldest first, with when each was spawned.
    std::deque<std::pair<uint32_t, float>> spawned;
    float nextSpawn = 0;
    PlayerController player(scene.Add(PlayerAvatar(scene)), Collider::Capsule(0.3f, 1.8f));
    auto update = [&](Frame& frame) {
        player.Update(frame);
        while (!spawned.empty() && frame.time - spawned.front().second >= kLifetime) {
            frame.Despawn(spawned.front().first);
            spawned.pop_front();
        }
        for (; nextSpawn <= frame.time; nextSpawn += kSpawnInterval) {
            auto [shape, half] = Primitive(std::uniform_int_distribution<int>(0, kKinds - 1)(random), random);
            std::uniform_real_distribution<float> across(-kSpawnArea * 0.5f, kSpawnArea * 0.5f);
            uint32_t material = materials[std::uniform_int_distribution<size_t>(0, materials.size() - 1)(random)];
            Object object("Spawned", shape, {material});
            object.dynamic = true;
            object.kinematic = true;
            object.colliders = {Collider::Box(half * 2.0f)};
            object.local = {{across(random), kSpawnHeight, across(random)}, RandomRotation(random), 1.0f};
            spawned.push_back({frame.Spawn(object), frame.time});
        }
    };

    return RunApp(argc, argv, scene, {.title = "Spawner"}, update);
}
