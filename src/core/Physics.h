#pragma once

// Collision: each Object with colliders (Object::colliders) becomes a body in a Jolt physics world, made of its
// boxes and balls. A static Object's is static. A dynamic Object's follows the Object as update moves it, pushing
// what it meets (a Jolt kinematic body). A kinematic Object's is simulated (a Jolt dynamic body), and the Object
// follows it (ReadBodies). The colliders are declared in C++ and have nothing to do with the Object's shape, which
// only the GPU evaluates.

#include "core/Scene.h"

#include <cstdint>
#include <memory>
#include <optional>
#include <vector>

// The bodies of a Scene's Objects with colliders.
class PhysicsWorld {
public:
    explicit PhysicsWorld(const Scene& scene);
    ~PhysicsWorld();
    PhysicsWorld(const PhysicsWorld&) = delete;
    PhysicsWorld& operator=(const PhysicsWorld&) = delete;

    uint32_t BodyCount() const;

    // Builds the body of an Object again from its colliders as they are now, after they changed, where the Object is.
    void RebuildBody(const Scene& scene, uint32_t object);

    // Sets the body of every dynamic Object that is not kinematic moving toward where its Object is now, to arrive
    // there at the end of the next Step of seconds; bodies it meets on the way are pushed. A kinematic Object that
    // update moved since ReadBodies has its body put there, at rest.
    void MoveBodies(const Scene& scene, float seconds);
    // Places every kinematic Object where its body is, after a Step.
    void ReadBodies(Scene& scene);

    // Distance along a ray to the first collision surface within maxDistance, or nothing when the ray
    // hits none. direction has unit length. The capsule ignoredBody, if given, is passed through.
    std::optional<float> Raycast(float3 origin, float3 direction, float maxDistance, std::optional<uint32_t> ignoredBody = {}) const;

    // Adds an upright capsule (along Y) centered at position. It falls under gravity and stops on the collision
    // floors. It moves only by translation, so it never tips or spins. It is frictionless and undamped: its controller
    // brakes it, and it slides along surfaces too steep to stand on without losing speed. Returns its handle.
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
