#pragma once

// The scene module, `scene`: the glue between the march and the scene's shape files. For each file it holds an
// import and a function that reads the Params from the Object's span of the params buffer, and for all of them
//   float mapDist(uint shape, uint part, float3 p, Pose pose);
//   float mapMaterial(uint shape, uint part, float3 p, Pose pose, out MaterialSet m, out SurfaceUv uv, out float3 motion, out float displacement);  // m holds material slots
//   float4 mapGradient(uint shape, uint part, float3 p, Pose pose);  // the distance's gradient (xyz) by fwd_diff of eval<float>, and the distance (w)
//   Aabb mapBounds(uint shape, uint part, Pose pose);  // the part's box in the shape's space, from its bounds function
// which pick the shape with a switch and call it: a shape in parts (IShapeParts in slang/sdf/core.slang) with the
// part, a shape that is one ignoring it. pose holds the Object's bones and the values of its Params (Pose in
// slang/sdf/core.slang), and motion is where the surface was last frame, relative to p. Objects of one file share
// its case, whatever their values. mapGradient is there whichever normals the march is compiled for: no kernel calls it
// with tetrahedral normals, but Slang still checks that every shape is [Differentiable] when it loads the module.

#include "core/Shape.h"

#include <string>
#include <vector>

// shapes holds what reflection found in each shape file (ShaderCompiler::ReflectShape), in the order of Scene::shapes.
std::string GenerateSceneModule(const std::vector<ShapeLayout>& shapes);

// A function `paramsType name()` that reads the Params of layout from the bound pose's span of the params buffer (the
// Object's), for code that calls the shape: the scene module, and the shape callables (src/ShapeCalls.cpp).
std::string GenerateLoadParams(const ShapeLayout& layout, const std::string& paramsType, const std::string& name);
