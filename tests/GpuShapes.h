#pragma once

// Evaluates shapes on the GPU for the tests, the way the renderer does: the shape files become modules, reflection
// lays out their Params, the generated scene module calls them, and a compute pass runs it at the points asked for
// and reads the values back. Nothing evaluates a shape on the CPU, so this is how a test knows what a shape is.

#include "core/Aabb.h"
#include "core/Rig.h"
#include "core/Scene.h"

#include <memory>
#include <vector>

// What a shape is at a point.
struct ShapeValue {
    float distance = 0;
    float3 gradient;               // of the distance; meaningless where gradientUnknown
    bool gradientUnknown = false;  // the shape gave none there (sdfRaw): normals come from finite differences
    uint32_t slot = 0;             // the material slot with the most weight
    float slotWeight = 0;
    float3 motion;                 // where the surface was last frame, relative to the point
    bool hasUv = false;
};

class GpuShapes {
public:
    // The shapes to ask about, each with the values of its Params. skeleton is the rig their Bones are bound in.
    explicit GpuShapes(std::vector<ShapeComponent> shapes, const Skeleton* skeleton = nullptr);
    ~GpuShapes();

    // Shape index's value at each point, in the shape's own space. pose places its bones, and previous is where they
    // were last frame (both at rest when empty).
    std::vector<ShapeValue> Eval(uint32_t index, const std::vector<float3>& points, Pose pose = {}, Pose previous = {});
    ShapeValue Eval(uint32_t index, float3 point, Pose pose = {}, Pose previous = {}) { return Eval(index, std::vector<float3>{point}, pose, previous)[0]; }
    // What the shape's bounds function gives.
    Aabb Bounds(uint32_t index, Pose pose = {});

    // The values of a shape's Params change: they are packed again for the next Eval or Bounds.
    void SetParams(uint32_t index, ShapeParams params);

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};
