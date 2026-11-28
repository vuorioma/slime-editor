#pragma once

// The scene module, `scene`: the glue between the march and the scene's shape files. For each file it holds an
// import and a function that reads the Params from the Object's span of the params buffer, and for all of them
//   float mapDist(uint shape, float3 p, Pose pose);
//   float mapMaterial(uint shape, float3 p, Pose pose, out MaterialSet m, out SurfaceUv uv, out float3 motion);  // m holds material slots
//   float3 mapGradient(uint shape, float3 p, Pose pose);  // the gradient of the distance: fwd_diff of eval<float>
//   Aabb mapBounds(uint shape, Pose pose);  // the shape's box in its own space, from its bounds function
// which pick the shape with a switch and call it. pose holds the Object's bones and the values of its Params (Pose
// in shaders/sdf/core.slang), and motion is where the surface was last frame, relative to p. Objects of one file
// share its case, whatever their values.

#include "core/Shape.h"

#include <string>
#include <vector>

// shapes holds what reflection found in each shape file (ShaderCompiler::ReflectShape), in the order of Scene::shapes.
std::string GenerateSceneModule(const std::vector<ShapeLayout>& shapes);
