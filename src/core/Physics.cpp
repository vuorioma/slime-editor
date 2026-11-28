#include "core/Physics.h"

#include <Jolt/Jolt.h>

#include <Jolt/Core/Factory.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Body/BodyFilter.h>
#include <Jolt/Physics/Collision/CastResult.h>
#include <Jolt/Physics/Collision/RayCast.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Collision/Shape/CapsuleShape.h>
#include <Jolt/Physics/Collision/Shape/StaticCompoundShape.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/RegisterTypes.h>

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <mutex>
#include <stdexcept>
#include <thread>

// --- Jolt setup -------------------------------------------------------------------

namespace {

void TraceImpl(const char* format, ...) {
    va_list args;
    va_start(args, format);
    std::vfprintf(stderr, format, args);
    va_end(args);
    std::fputc('\n', stderr);
}

bool AssertFailedImpl(const char* expression, const char* message, const char* file, JPH::uint line) {
    std::fprintf(stderr, "Jolt assertion failed: %s (%s) at %s:%u\n", expression, message ? message : "", file, line);
    return true;  // break into the debugger
}

void InitJolt() {
    static std::once_flag once;
    std::call_once(once, [] {
        JPH::RegisterDefaultAllocator();
        JPH::Trace = TraceImpl;
        JPH_IF_ENABLE_ASSERTS(JPH::AssertFailed = AssertFailedImpl;)
        JPH::Factory::sInstance = new JPH::Factory();
        JPH::RegisterTypes();
    });
}

// Two object layers: static collision (floors) and moving bodies, which nothing creates yet.
namespace Layers {
constexpr JPH::ObjectLayer NON_MOVING = 0;
constexpr JPH::ObjectLayer MOVING = 1;
}  // namespace Layers

namespace BroadPhaseLayers {
const JPH::BroadPhaseLayer NON_MOVING(0);
const JPH::BroadPhaseLayer MOVING(1);
constexpr JPH::uint NUM_LAYERS = 2;
}  // namespace BroadPhaseLayers

class BroadPhaseLayerMap final : public JPH::BroadPhaseLayerInterface {
public:
    JPH::uint GetNumBroadPhaseLayers() const override { return BroadPhaseLayers::NUM_LAYERS; }
    JPH::BroadPhaseLayer GetBroadPhaseLayer(JPH::ObjectLayer layer) const override {
        return layer == Layers::NON_MOVING ? BroadPhaseLayers::NON_MOVING : BroadPhaseLayers::MOVING;
    }
};

class ObjectToBroadPhaseFilter final : public JPH::ObjectVsBroadPhaseLayerFilter {
public:
    bool ShouldCollide(JPH::ObjectLayer layer, JPH::BroadPhaseLayer broadPhase) const override {
        return layer == Layers::MOVING || broadPhase == BroadPhaseLayers::MOVING;
    }
};

class ObjectLayerPairs final : public JPH::ObjectLayerPairFilter {
public:
    // Static bodies never collide with each other.
    bool ShouldCollide(JPH::ObjectLayer a, JPH::ObjectLayer b) const override { return a == Layers::MOVING || b == Layers::MOVING; }
};

constexpr uint32_t kMaxBodies = 4096;
constexpr uint32_t kMaxBodyPairs = 4096;
constexpr uint32_t kMaxContacts = 4096;
constexpr uint32_t kTempAllocatorBytes = 10 * 1024 * 1024;

JPH::RVec3 ToJolt(float3 v) { return JPH::RVec3(v.x, v.y, v.z); }
JPH::Quat ToJolt(quat q) { return JPH::Quat(q.x, q.y, q.z, q.w); }

// --- Collision shapes -----------------------------------------------------------

// The Jolt shape of an Object's colliders in the world, so the body itself sits at the origin: its boxes, each
// placed by the Object and then by its own center and rotation, and sized by the Object's scale.
JPH::ShapeRefC BodyShape(const std::vector<Collider>& colliders, const Transform& world) {
    JPH::StaticCompoundShapeSettings compound;
    for (const Collider& collider : colliders) {
        Transform at = world * Transform{collider.center, collider.rotation, 1.0f};
        float3 half = collider.size * (0.5f * world.scale);
        // Jolt rounds a box's edges by its convex radius, which has to fit inside the box.
        float convexRadius = std::min(JPH::cDefaultConvexRadius, std::min(half.x, std::min(half.y, half.z)));
        compound.AddShape(ToJolt(at.position), ToJolt(at.rotation), new JPH::BoxShape(JPH::Vec3(half.x, half.y, half.z), convexRadius));
    }
    JPH::ShapeSettings::ShapeResult result = compound.Create();
    if (result.HasError()) throw std::runtime_error(result.GetError().c_str());
    return result.Get();
}

}  // namespace

// --- Physics world ----------------------------------------------------------------

// Jolt must be set up before any of its objects are made. This is a base of Impl, so it runs before Impl's members.
struct JoltSetup {
    JoltSetup() { InitJolt(); }
};

struct PhysicsWorld::Impl : JoltSetup {
    Impl() {
        physics.Init(kMaxBodies, 0, kMaxBodyPairs, kMaxContacts, broadPhaseLayers, objectToBroadPhase, objectLayerPairs);
    }

    JPH::TempAllocatorImpl tempAllocator{kTempAllocatorBytes};
    JPH::JobSystemThreadPool jobs{JPH::cMaxPhysicsJobs, JPH::cMaxPhysicsBarriers, (int)std::thread::hardware_concurrency() - 1};
    BroadPhaseLayerMap broadPhaseLayers;
    ObjectToBroadPhaseFilter objectToBroadPhase;
    ObjectLayerPairs objectLayerPairs;
    JPH::PhysicsSystem physics;  // declared last, so it is destroyed before the filters it refers to
    std::vector<JPH::BodyID> capsules;  // the upright capsules, by handle
    std::vector<JPH::BodyID> objectBodies;  // per scene Object, its static body (invalid for none)

    JPH::BodyID AddStaticBody(const std::vector<Collider>& colliders, const Transform& world) {
        JPH::ShapeRefC shape = BodyShape(colliders, world);
        JPH::BodyCreationSettings settings(shape.GetPtr(), JPH::RVec3::sZero(), JPH::Quat::sIdentity(), JPH::EMotionType::Static, Layers::NON_MOVING);
        JPH::BodyID id = physics.GetBodyInterface().CreateAndAddBody(settings, JPH::EActivation::DontActivate);
        if (id.IsInvalid()) throw std::runtime_error("the physics world is full");
        return id;
    }
};

PhysicsWorld::PhysicsWorld(const Scene& scene) : m_impl(std::make_unique<Impl>()) {
    m_impl->objectBodies.resize(scene.objects.size());
    std::vector<Transform> world = scene.WorldTransforms();
    for (size_t i = 0; i < scene.objects.size(); ++i) {
        const Object& object = scene.objects[i];
        if (!object.colliders.empty()) m_impl->objectBodies[i] = m_impl->AddStaticBody(object.colliders, world[i]);
    }
    m_impl->physics.OptimizeBroadPhase();
}

void PhysicsWorld::RebuildBody(const Scene& scene, uint32_t object) {
    JPH::BodyID& id = m_impl->objectBodies.at(object);
    JPH::BodyInterface& bodies = m_impl->physics.GetBodyInterface();
    if (!id.IsInvalid()) {
        bodies.RemoveBody(id);
        bodies.DestroyBody(id);
        id = JPH::BodyID();
    }
    const std::vector<Collider>& colliders = scene.objects[object].colliders;
    if (!colliders.empty()) id = m_impl->AddStaticBody(colliders, scene.WorldTransforms()[object]);
}

PhysicsWorld::~PhysicsWorld() = default;

uint32_t PhysicsWorld::BodyCount() const { return m_impl->physics.GetNumBodies(); }

std::optional<float> PhysicsWorld::Raycast(float3 origin, float3 direction, float maxDistance, std::optional<uint32_t> ignoredBody) const {
    JPH::RayCastResult hit;
    JPH::RRayCast ray(ToJolt(origin), ToJolt(direction * maxDistance));
    JPH::IgnoreSingleBodyFilter filter(ignoredBody ? m_impl->capsules[*ignoredBody] : JPH::BodyID());
    if (!m_impl->physics.GetNarrowPhaseQuery().CastRay(ray, hit, {}, {}, filter)) return std::nullopt;
    return hit.mFraction * maxDistance;
}

uint32_t PhysicsWorld::AddUprightCapsule(float3 position, float radius, float halfHeight) {
    JPH::ShapeRefC shape = JPH::ShapeRefC(new JPH::CapsuleShape(halfHeight, radius));
    JPH::BodyCreationSettings settings(shape.GetPtr(), ToJolt(position), JPH::Quat::sIdentity(), JPH::EMotionType::Dynamic, Layers::MOVING);
    settings.mAllowedDOFs = JPH::EAllowedDOFs::TranslationX | JPH::EAllowedDOFs::TranslationY | JPH::EAllowedDOFs::TranslationZ;
    settings.mAllowSleeping = false;  // it is steered every frame, so it must never fall asleep
    JPH::BodyID body = m_impl->physics.GetBodyInterface().CreateAndAddBody(settings, JPH::EActivation::Activate);
    if (body.IsInvalid()) throw std::runtime_error("the physics world is full");
    m_impl->capsules.push_back(body);
    return (uint32_t)m_impl->capsules.size() - 1;
}

float3 PhysicsWorld::Position(uint32_t body) const {
    JPH::RVec3 position = m_impl->physics.GetBodyInterface().GetPosition(m_impl->capsules[body]);
    return {position.GetX(), position.GetY(), position.GetZ()};
}

float3 PhysicsWorld::Velocity(uint32_t body) const {
    JPH::Vec3 velocity = m_impl->physics.GetBodyInterface().GetLinearVelocity(m_impl->capsules[body]);
    return {velocity.GetX(), velocity.GetY(), velocity.GetZ()};
}

void PhysicsWorld::SetVelocity(uint32_t body, float3 velocity) {
    m_impl->physics.GetBodyInterface().SetLinearVelocity(m_impl->capsules[body], ToJolt(velocity));
}

void PhysicsWorld::Teleport(uint32_t body, float3 position) {
    JPH::BodyInterface& bodies = m_impl->physics.GetBodyInterface();
    JPH::BodyID id = m_impl->capsules[body];
    bodies.SetPosition(id, ToJolt(position), JPH::EActivation::Activate);
    bodies.SetLinearVelocity(id, JPH::Vec3::sZero());
}

void PhysicsWorld::Step(float seconds) {
    // Substeps keep a fast body from passing through a thin floor in one step.
    int steps = std::max(1, (int)std::ceil(seconds * 120.0f));
    m_impl->physics.Update(seconds, steps, &m_impl->tempAllocator, &m_impl->jobs);
}
