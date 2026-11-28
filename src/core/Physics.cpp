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
#include <Jolt/Physics/Collision/Shape/CylinderShape.h>
#include <Jolt/Physics/Collision/Shape/MeshShape.h>
#include <Jolt/Physics/Collision/Shape/PlaneShape.h>
#include <Jolt/Physics/Collision/Shape/SphereShape.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/RegisterTypes.h>

#include <algorithm>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <mutex>
#include <stdexcept>
#include <thread>
#include <unordered_map>
#include <variant>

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

// The Jolt shape of one collision Object, and the pose it sits at.
struct BodyShape {
    JPH::ShapeRefC shape;
    JPH::RVec3 position;
    JPH::Quat rotation;
};

// Finds the primitive at the bottom of a shape's chain of transforms, and the transform that places it in the
// shape. False for anything else: unions, other modifiers, and rounded boxes and cylinders.
bool FindPrimitive(const Shape& shape, Transform& placement, SdfNodeData& leaf) {
    const ShapeNode& node = shape.Node();
    if (auto transform = std::get_if<SdfNodes::Transform>(&node.data)) {
        if (node.children.size() != 1) return false;
        placement = placement * Transform{transform->position, transform->rotation, transform->scale};
        return FindPrimitive(node.children[0], placement, leaf);
    }
    if (auto box = std::get_if<SdfNodes::Box>(&node.data)) {
        if (box->rounding != 0) return false;
    } else if (auto cylinder = std::get_if<SdfNodes::Cylinder>(&node.data)) {
        if (cylinder->rounding != 0) return false;
    } else if (!std::holds_alternative<SdfNodes::Sphere>(node.data) && !std::holds_alternative<SdfNodes::Capsule>(node.data) &&
               !std::holds_alternative<SdfNodes::Plane>(node.data)) {
        return false;
    }
    leaf = node.data;
    return true;
}

// A sphere, box, capsule or cylinder, sized by scale, centered on the body's origin.
JPH::ShapeRefC PrimitiveShape(const SdfNodeData& leaf, float scale) {
    if (auto sphere = std::get_if<SdfNodes::Sphere>(&leaf)) return JPH::ShapeRefC(new JPH::SphereShape(sphere->radius * scale));
    if (auto box = std::get_if<SdfNodes::Box>(&leaf)) return JPH::ShapeRefC(new JPH::BoxShape(ToJolt(box->halfSize * scale)));
    if (auto capsule = std::get_if<SdfNodes::Capsule>(&leaf))
        return JPH::ShapeRefC(new JPH::CapsuleShape(capsule->halfLength * scale, capsule->radius * scale));
    auto cylinder = std::get<SdfNodes::Cylinder>(leaf);
    return JPH::ShapeRefC(new JPH::CylinderShape(cylinder.halfHeight * scale, cylinder.radius * scale));
}

// A plane, facing its normal in the world, as Jolt's PlaneShape.
BodyShape PlaneBody(const SdfNodes::Plane& plane, const Transform& world) {
    float3 normal = Rotate(world.rotation, plane.normal);
    float3 point = world.Apply(plane.normal * plane.height);
    JPH::Plane surface(ToJolt(normal), -Dot(normal, point));
    return {JPH::ShapeRefC(new JPH::PlaneShape(surface)), JPH::RVec3::sZero(), JPH::Quat::sIdentity()};
}

// A triangle mesh, with its vertices moved into the world, so the body itself sits at the origin.
JPH::ShapeRefC MeshShape(const TriangleMesh& mesh, const Transform& world) {
    JPH::VertexList vertices;
    for (float3 v : mesh.vertices) {
        float3 w = world.Apply(v);
        vertices.push_back(JPH::Float3(w.x, w.y, w.z));
    }
    JPH::IndexedTriangleList triangles;
    for (size_t t = 0; t < mesh.triangles.size(); t += 3)
        triangles.push_back(JPH::IndexedTriangle(mesh.triangles[t], mesh.triangles[t + 1], mesh.triangles[t + 2]));

    JPH::MeshShapeSettings settings(vertices, triangles);
    JPH::ShapeSettings::ShapeResult result = settings.Create();
    if (result.HasError()) throw std::runtime_error(result.GetError().c_str());
    return result.Get();
}

BodyShape ToBodyShape(const Shape& shape, const Transform& world, float meshCellSize) {
    Transform placement;
    SdfNodeData leaf;
    if (FindPrimitive(shape, placement, leaf)) {
        Transform at = world * placement;
        if (auto plane = std::get_if<SdfNodes::Plane>(&leaf)) return PlaneBody(*plane, at);
        return {PrimitiveShape(leaf, at.scale), ToJolt(at.position), ToJolt(at.rotation)};
    }
    return {MeshShape(BakeMesh(shape, meshCellSize), world), JPH::RVec3::sZero(), JPH::Quat::sIdentity()};
}

}  // namespace

// --- Triangle meshes --------------------------------------------------------------

namespace {

// Each cell is cut into six tetrahedra along its main diagonal, corner 0 to corner 6. Every cell is cut the same
// way, so the triangles of neighboring cells meet edge to edge.
constexpr int kCorners[8][3] = {{0, 0, 0}, {1, 0, 0}, {1, 1, 0}, {0, 1, 0}, {0, 0, 1}, {1, 0, 1}, {1, 1, 1}, {0, 1, 1}};
constexpr int kTetrahedra[6][4] = {{0, 5, 1, 6}, {0, 1, 2, 6}, {0, 2, 3, 6}, {0, 3, 7, 6}, {0, 7, 4, 6}, {0, 4, 5, 6}};

constexpr size_t kMaxSamples = size_t(1) << 26;

}  // namespace

TriangleMesh BakeMesh(const Shape& shape, float cellSize) {
    Aabb bounds = shape.Bounds();
    if (!bounds.IsFinite()) throw std::invalid_argument("a shape with infinite bounds has no triangle mesh");

    // One cell of padding on every side, so the whole surface lies inside the grid.
    float3 origin = bounds.min - float3{cellSize, cellSize, cellSize};
    float3 extent = bounds.max - bounds.min + float3{2 * cellSize, 2 * cellSize, 2 * cellSize};
    int nx = (int)std::ceil(extent.x / cellSize) + 1;
    int ny = (int)std::ceil(extent.y / cellSize) + 1;
    int nz = (int)std::ceil(extent.z / cellSize) + 1;
    size_t count = (size_t)nx * ny * nz;
    if (count > kMaxSamples) throw std::invalid_argument("the mesh needs too many samples: use a larger meshCellSize");

    auto index = [&](int i, int j, int k) { return (k * ny + j) * nx + i; };
    auto point = [&](int id) { return origin + float3{(id % nx) * cellSize, ((id / nx) % ny) * cellSize, (id / (nx * ny)) * cellSize}; };

    std::vector<float> distance(count);
    for (int k = 0; k < nz; ++k)
        for (int j = 0; j < ny; ++j)
            for (int i = 0; i < nx; ++i) distance[index(i, j, k)] = shape.Distance(point(index(i, j, k)));

    TriangleMesh mesh;

    // Vertices are shared by key, so neighboring triangles meet at the same index: one per grid edge where the
    // surface crosses it, or one per grid sample where the surface passes exactly through the sample.
    std::unordered_map<uint64_t, uint32_t> vertexByKey;
    auto vertexAt = [&](uint64_t key, float3 position) {
        auto [it, inserted] = vertexByKey.try_emplace(key, (uint32_t)mesh.vertices.size());
        if (inserted) mesh.vertices.push_back(position);
        return it->second;
    };
    // The vertex where the surface crosses the grid edge between samples a and b, which have opposite signs.
    auto vertexOn = [&](int a, int b) {
        constexpr uint64_t kSampleBit = uint64_t(1) << 63;
        for (int sample : {a, b})
            if (distance[sample] == 0) return vertexAt(kSampleBit | (uint64_t)sample, point(sample));
        uint64_t key = ((uint64_t)std::min(a, b) << 32) | (uint32_t)std::max(a, b);
        float da = distance[a], db = distance[b];
        float3 pa = point(a);
        return vertexAt(key, pa + (point(b) - pa) * (da / (da - db)));
    };

    auto addTriangle = [&](uint32_t a, uint32_t b, uint32_t c) {
        // Two corners on one vertex make a sliver with no area, which the surface does not need.
        if (a == b || b == c || c == a) return;
        float3 p = mesh.vertices[a], q = mesh.vertices[b], r = mesh.vertices[c];
        // Wind the triangle so it faces the way the distance grows, out of the shape.
        if (Dot(Cross(q - p, r - p), shape.Gradient((p + q + r) * (1.0f / 3.0f)).gradient) < 0) std::swap(b, c);
        mesh.triangles.insert(mesh.triangles.end(), {a, b, c});
    };

    for (int k = 0; k + 1 < nz; ++k)
        for (int j = 0; j + 1 < ny; ++j)
            for (int i = 0; i + 1 < nx; ++i) {
                int corner[8];
                for (int c = 0; c < 8; ++c) corner[c] = index(i + kCorners[c][0], j + kCorners[c][1], k + kCorners[c][2]);

                for (const auto& tetrahedron : kTetrahedra) {
                    int inside[4], outside[4];
                    int insideCount = 0, outsideCount = 0;
                    for (int v = 0; v < 4; ++v) {
                        int id = corner[tetrahedron[v]];
                        if (distance[id] < 0)
                            inside[insideCount++] = id;
                        else
                            outside[outsideCount++] = id;
                    }

                    if (insideCount == 1) {
                        addTriangle(vertexOn(inside[0], outside[0]), vertexOn(inside[0], outside[1]), vertexOn(inside[0], outside[2]));
                    } else if (insideCount == 3) {
                        addTriangle(vertexOn(outside[0], inside[0]), vertexOn(outside[0], inside[1]), vertexOn(outside[0], inside[2]));
                    } else if (insideCount == 2) {
                        // A quad across the four crossing edges, split into two triangles.
                        uint32_t e00 = vertexOn(inside[0], outside[0]), e01 = vertexOn(inside[0], outside[1]);
                        uint32_t e10 = vertexOn(inside[1], outside[0]), e11 = vertexOn(inside[1], outside[1]);
                        addTriangle(e00, e01, e11);
                        addTriangle(e00, e11, e10);
                    }
                }
            }
    return mesh;
}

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
    CollisionOptions options;

    JPH::BodyID AddStaticBody(const Shape& shape, const Transform& world) {
        BodyShape body = ToBodyShape(shape, world, options.meshCellSize);
        JPH::BodyCreationSettings settings(body.shape.GetPtr(), body.position, body.rotation, JPH::EMotionType::Static, Layers::NON_MOVING);
        JPH::BodyID id = physics.GetBodyInterface().CreateAndAddBody(settings, JPH::EActivation::DontActivate);
        if (id.IsInvalid()) throw std::runtime_error("the physics world is full");
        return id;
    }
};

PhysicsWorld::PhysicsWorld(const Scene& scene, CollisionOptions options) : m_impl(std::make_unique<Impl>()) {
    m_impl->options = options;
    m_impl->objectBodies.resize(scene.objects.size());
    std::vector<Transform> world = scene.WorldTransforms();
    for (size_t i = 0; i < scene.objects.size(); ++i) {
        const Object& object = scene.objects[i];
        if (object.collision && object.shape) m_impl->objectBodies[i] = m_impl->AddStaticBody(object.shape->shape, world[i]);
    }
    m_impl->physics.OptimizeBroadPhase();
}

void PhysicsWorld::RebuildBody(const Scene& scene, uint32_t object) {
    JPH::BodyID& id = m_impl->objectBodies.at(object);
    if (id.IsInvalid()) return;
    JPH::BodyInterface& bodies = m_impl->physics.GetBodyInterface();
    bodies.RemoveBody(id);
    bodies.DestroyBody(id);
    id = m_impl->AddStaticBody(scene.objects[object].shape->shape, scene.WorldTransforms()[object]);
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
