#pragma once

// Export (the editor's Export button, main.cpp): Objects' shapes meshed by marching cubes on distances the GPU gives
// (ShapeProbe), each vertex given the shape's normal, material slots and UV there, and written to a glTF binary file.

#include "Engine.h"
#include "core/Mesher.h"

#include <map>
#include <string>
#include <vector>

// One Object to export: its shape and values, where it is, and the colour of each of its file's material slots that
// the file does not define a material for.
struct ExportItem {
    std::string name;
    Shape shape;
    ShapeParams params;
    Transform transform;
    std::map<std::string, float3> colors;  // by slot name
};

// What an export made: each mesh in its shape's space, and each item's mesh and transform, for drawing; the
// triangles written; or why it failed.
struct ExportResult {
    std::string error;
    size_t triangles = 0;  // written, after any simplification
    std::vector<TriangleMesh> meshes;
    std::vector<size_t> meshOfItem;
    std::vector<Transform> transforms;
};

// Simplification: each mesh is simplified (meshoptimizer) toward triangles of them (0: no limit), or keep of them where
// that is fewer, moving no surface farther than error (a share of the mesh's size); a slot's border and a UV seam stay
// where they are, so it may keep more.
struct ExportOptions {
    uint32_t triangles = 10000;
    float keep = 1.0f;
    float error = 0.002f;
};

// Meshes the items and, with path set, writes them to a .glb: a node per item with its transform, and a mesh per
// shape and values (items alike share one); a primitive per material slot, each its own material: the one the file
// defines (its factors and its textures' images), or the slot's colour; POSITION, NORMAL, TEXCOORD_0 (the shape's own
// UV where its part has one, else a projection on the plane the triangle faces most, in repeats of the material's
// textures: the shape's meters over its :scale), COLOR_0 (the slots' colours, blended by their weights) and the
// slots' weights, four a custom attribute (_SLOT_WEIGHTS0 for slots 0 to 3, ...), simplified as options say. Without
// a path, only meshes.
ExportResult Export(const std::vector<ExportItem>& items, const MeshSettings& settings, const std::string& path, const MeshProgress& progress = {},
                    const ExportOptions& options = {});
