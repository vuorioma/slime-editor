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
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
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

// Two object layers: static collision (floors) and moving bodies (the player's capsule, dynamic Objects).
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

// How a simulated body (a kinematic Object's) slides and bounces.
constexpr float kFriction = 0.5f;
constexpr float kRestitution = 0.3f;

// --- Collision shapes -----------------------------------------------------------

// The Jolt shape of an Object's colliders, in the Object's space but sized by its scale in the world, so the body
// takes the rest of the Object's transform: its boxes and balls, each placed by its own center and rotation. A
// simulated body's boxes have Jolt's rounded edges, which its collisions are steadier with; any other's are sharp, so
// that boxes laid edge to edge make one flat surface that a capsule slides across without catching on the seams.
JPH::ShapeRefC BodyShape(const std::vector<Collider>& colliders, float scale, bool simulated) {
    JPH::StaticCompoundShapeSettings compound;
    for (const Collider& collider : colliders) {
        float3 half = collider.size * (0.5f * scale);
        if (collider.sphere) {
            compound.AddShape(ToJolt(collider.center * scale), JPH::Quat::sIdentity(), new JPH::SphereShape(half.x));
            continue;
        }
        if (collider.capsule) {
            // Jolt's capsule is the half height of its cylinder, between the two half balls.
            compound.AddShape(ToJolt(collider.center * scale), ToJolt(collider.rotation), new JPH::CapsuleShape(half.y - half.x, half.x));
            continue;
        }
        // Jolt rounds a box's edges by its convex radius, which has to fit inside the box.
        float convexRadius = simulated ? std::min(JPH::cDefaultConvexRadius, std::min(half.x, std::min(half.y, half.z))) : 0.0f;
        compound.AddShape(ToJolt(collider.center * scale), ToJolt(collider.rotation), new JPH::BoxShape(JPH::Vec3(half.x, half.y, half.z), convexRadius));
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
    std::vector<JPH::BodyID> objectBodies;  // per scene Object, its body (invalid for none)
    std::vector<float> bodyScales;          // and the scale its shape was built at
    std::vector<Transform> simulated;       // a kinematic Object's transform as ReadBodies left it

    // The body of an Object with colliders, placed where the Object is: static for a static Object, following a
    // dynamic one (a Jolt kinematic body), or simulated for a kinematic one (a Jolt dynamic body).
    void AddBody(uint32_t object, const Object& of, const Transform& world) {
        if (object >= objectBodies.size()) {
            objectBodies.resize(object + 1);
            bodyScales.resize(object + 1);
            simulated.resize(object + 1);
        }
        JPH::ShapeRefC shape = BodyShape(of.colliders, world.scale, of.kinematic);
        JPH::EMotionType motion = of.kinematic  ? JPH::EMotionType::Dynamic
                                  : of.dynamic ? JPH::EMotionType::Kinematic
                                               : JPH::EMotionType::Static;
        JPH::ObjectLayer layer = of.dynamic ? Layers::MOVING : Layers::NON_MOVING;
        JPH::BodyCreationSettings settings(shape.GetPtr(), ToJolt(world.position), ToJolt(world.rotation), motion, layer);
        if (of.kinematic) {
            settings.mFriction = kFriction;
            settings.mRestitution = kRestitution;
        }
        JPH::EActivation activation = of.dynamic ? JPH::EActivation::Activate : JPH::EActivation::DontActivate;
        JPH::BodyID id = physics.GetBodyInterface().CreateAndAddBody(settings, activation);
        if (id.IsInvalid()) throw std::runtime_error("the physics world is full");
        objectBodies[object] = id;
        bodyScales[object] = world.scale;
        simulated[object] = world;
    }

    void RemoveBody(uint32_t object) {
        JPH::BodyID& id = objectBodies[object];
        if (id.IsInvalid()) return;
        JPH::BodyInterface& bodies = physics.GetBodyInterface();
        bodies.RemoveBody(id);
        bodies.DestroyBody(id);
        id = JPH::BodyID();
    }
};

PhysicsWorld::PhysicsWorld(const Scene& scene) : m_impl(std::make_unique<Impl>()) {
    m_impl->objectBodies.resize(scene.objects.size());
    m_impl->bodyScales.resize(scene.objects.size());
    m_impl->simulated.resize(scene.objects.size());
    std::vector<Transform> world = scene.WorldTransforms();
    for (uint32_t i = 0; i < scene.objects.size(); ++i) {
        const Object& object = scene.objects[i];
        if (!object.colliders.empty()) m_impl->AddBody(i, object, world[i]);
    }
    m_impl->physics.OptimizeBroadPhase();
}

void PhysicsWorld::RebuildBody(const Scene& scene, uint32_t object) {
    const Object& of = scene.objects.at(object);
    if (object < m_impl->objectBodies.size()) m_impl->RemoveBody(object);  // else one the scene gained since (Frame::Spawn)
    if (!of.colliders.empty()) m_impl->AddBody(object, of, scene.WorldTransforms()[object]);
}

void PhysicsWorld::MoveBodies(const Scene& scene, float seconds) {
    std::vector<Transform> world = scene.WorldTransforms();
    JPH::BodyInterface& bodies = m_impl->physics.GetBodyInterface();
    for (uint32_t i = 0; i < m_impl->objectBodies.size(); ++i) {
        JPH::BodyID id = m_impl->objectBodies[i];
        if (id.IsInvalid() || !scene.objects[i].dynamic) continue;
        // The shape holds the scale, so a new scale is a new shape.
        if (world[i].scale != m_impl->bodyScales[i]) {
            RebuildBody(scene, i);
            continue;
        }
        if (scene.objects[i].kinematic) {
            Transform& simulated = m_impl->simulated[i];
            if (world[i].position == simulated.position && world[i].rotation == simulated.rotation) continue;
            bodies.SetPositionAndRotation(id, ToJolt(world[i].position), ToJolt(world[i].rotation), JPH::EActivation::Activate);
            bodies.SetLinearAndAngularVelocity(id, JPH::Vec3::sZero(), JPH::Vec3::sZero());
            simulated = world[i];
            continue;
        }
        // Moved over the step, with the velocity that takes it there, so it pushes what it meets.
        if (seconds > 0) bodies.MoveKinematic(id, ToJolt(world[i].position), ToJolt(world[i].rotation), seconds);
        else bodies.SetPositionAndRotation(id, ToJolt(world[i].position), ToJolt(world[i].rotation), JPH::EActivation::Activate);
    }
}

void PhysicsWorld::ReadBodies(Scene& scene) {
    const JPH::BodyInterface& bodies = m_impl->physics.GetBodyInterface();
    for (uint32_t i = 0; i < m_impl->objectBodies.size(); ++i) {
        JPH::BodyID id = m_impl->objectBodies[i];
        Object& object = scene.objects[i];
        if (id.IsInvalid() || !object.kinematic) continue;
        JPH::RVec3 position;
        JPH::Quat rotation;
        bodies.GetPositionAndRotation(id, position, rotation);
        object.local.position = {(float)position.GetX(), (float)position.GetY(), (float)position.GetZ()};
        object.local.rotation = {rotation.GetX(), rotation.GetY(), rotation.GetZ(), rotation.GetW()};
        m_impl->simulated[i] = object.local;
    }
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
    // Its controller brakes it on the ground itself: frictionless and undamped, it slides along whatever it meets (bodies' friction
    // combines as their geometric mean), as a surfer does along a ramp too steep to stand on.
    settings.mFriction = 0.0f;
    settings.mLinearDamping = 0.0f;  // and keeps its speed in the air: Jolt's default drag loses 5% a second
    // Not caught on the seams where the boxes of a collider meet in a surface, and not through a thin one at speed.
    settings.mEnhancedInternalEdgeRemoval = true;
    settings.mMotionQuality = JPH::EMotionQuality::LinearCast;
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
