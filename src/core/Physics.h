#pragma once

// Collision: each Object with colliders (Object::colliders) becomes a static body in a Jolt physics world, made of
// its boxes. The colliders are declared in C++ and have nothing to do with the Object's shape, which only the GPU
// evaluates.

#include "core/Scene.h"

#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

// The static bodies of a Scene's Objects with colliders.
class PhysicsWorld {
public:
    explicit PhysicsWorld(const Scene& scene);
    ~PhysicsWorld();
    PhysicsWorld(const PhysicsWorld&) = delete;
    PhysicsWorld& operator=(const PhysicsWorld&) = delete;

    uint32_t BodyCount() const;

    // Builds the static body of an Object again from its colliders as they are now, after they changed.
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
