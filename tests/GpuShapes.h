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
    float3 gradient;               // of the distance
    uint32_t slot = 0;             // the material slot with the most weight
    float slotWeight = 0;
    float3 motion;                 // where the surface was last frame, relative to the point
    bool hasUv = false;
    float displacement = 0;        // how much of its amplitude the shape's displace moved the surface (SdfSample's)
};

class GpuShapes {
public:
    // The Objects whose shapes to ask about, each with the values of its Params and its bone bindings. skeleton is the
    // rig their Bones are bound in.
    explicit GpuShapes(std::vector<Object> objects, const Skeleton* skeleton = nullptr);
    ~GpuShapes();

    // Shape index's value at each point, in the shape's own space: of a shape in parts, its nearest part's. pose
    // places its bones, and previous is where they were last frame (both at rest when empty).
    std::vector<ShapeValue> Eval(uint32_t index, const std::vector<float3>& points, Pose pose = {}, Pose previous = {});
    ShapeValue Eval(uint32_t index, float3 point, Pose pose = {}, Pose previous = {}) { return Eval(index, std::vector<float3>{point}, pose, previous)[0]; }
    // One part's value (part 0 of a shape that is one).
    std::vector<ShapeValue> EvalPart(uint32_t index, uint32_t part, const std::vector<float3>& points, Pose pose = {}, Pose previous = {});
    // What the shape's bounds function gives; of a shape in parts, the box around its parts' boxes.
    Aabb Bounds(uint32_t index, Pose pose = {});
    Aabb PartBounds(uint32_t index, uint32_t part, Pose pose = {});
    uint32_t PartCount(uint32_t index) const;  // 1 for a shape that is one

    // The values of a shape's Params change: they are packed again for the next Eval or Bounds.
    void SetParams(uint32_t index, ShapeParams params);

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};
