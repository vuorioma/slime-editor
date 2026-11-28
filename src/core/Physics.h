#pragma once

// Collision: each Object with Object::collision becomes a static body in a Jolt physics world. A shape
// that is a box, sphere, capsule, cylinder or plane (with no rounding) becomes the matching Jolt
// primitive; any other shape is baked into a triangle mesh first (BakeMesh).

#include "core/Scene.h"

#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

struct CollisionOptions {
    float meshCellSize = 0.25f;  // grid spacing when a shape is baked into a mesh, in meters
};

// A triangle mesh of a shape's surface, in the shape's own space, with each triangle facing out.
struct TriangleMesh {
    std::vector<float3> vertices;
    std::vector<uint32_t> triangles;  // three vertex indices per triangle
};

// Bakes the surface of a bounded shape into a triangle mesh by sampling its distance on a grid of
// cellSize and marching tetrahedra through the samples. Throws for a shape with infinite bounds.
TriangleMesh BakeMesh(const Shape& shape, float cellSize);

// The static bodies of a Scene's collision Objects.
class PhysicsWorld {
public:
    explicit PhysicsWorld(const Scene& scene, CollisionOptions options = {});
    ~PhysicsWorld();
    PhysicsWorld(const PhysicsWorld&) = delete;
    PhysicsWorld& operator=(const PhysicsWorld&) = delete;

    uint32_t BodyCount() const;

    // Builds the static body of a collision Object again from its shape, after the shape changed (Scene::Reloaded).
    void RebuildBody(const Scene& scene, uint32_t object);

    // Distance along a ray to the first collision surface within maxDistance, or nothing when the ray
    // hits none. direction has unit length. The capsule ignoredBody, if given, is passed through.
    std::optional<float> Raycast(float3 origin, float3 direction, float maxDistance, std::optional<uint32_t> ignoredBody = {}) const;

    // Adds an upright capsule (along Y) centered at position. It falls under gravity and stops on the collision
    // floors. It moves only by translation, so it never tips or spins. Returns its handle.
    uint32_t AddUprightCapsule(float3 position, float radius, float halfHeight);
    float3 Position(uint32_t body) const;  // a capsule's center
    float3 Velocity(uint32_t body) const;
    void SetVelocity(uint32_t body, float3 velocity);
    void Teleport(uint32_t body, float3 position);  // moves a capsule there and stops it

    // Advances the simulation by seconds, in substeps of at most 1/120 s.
    void Step(float seconds);

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};
