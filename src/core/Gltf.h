#pragma once

// A glTF 2.0 binary file (.glb) of meshes, their PBR materials and the nodes that place them: what the editor
// exports. Every attribute is float, every index a uint32. Textures are image files, PNG or JPEG, written into the
// file as they are.

#include "core/Math.h"

#include <cstdint>
#include <string>
#include <vector>

struct GltfMaterial {
    std::string name;
    float4 baseColor = {1, 1, 1, 1};
    float metallic = 0.0f;
    float roughness = 0.6f;
    float3 emissive;  // written clamped to 1, as glTF's emissiveFactor is
    // Image files, by path; empty for none. Each multiplies its factors, read at TEXCOORD_0, repeating. The ORM image
    // is both the occlusion texture (red) and the metallic-roughness one (green roughness, blue metalness); the normal
    // map is tangent-space, OpenGL convention, as glTF's is.
    std::string baseColorTexture;
    std::string ormTexture;
    std::string normalTexture;
    std::string emissiveTexture;
};

// Triangles of one material, indices into their mesh's vertices.
struct GltfPrimitive {
    uint32_t material = 0;
    std::vector<uint32_t> indices;
};

// Vertices, each with every attribute the mesh has (an attribute left empty is not written), and their primitives.
// A custom attribute is written by its name (glTF's own start with an underscore), four floats a vertex.
struct GltfMesh {
    std::string name;
    std::vector<float3> positions;
    std::vector<float3> normals;
    std::vector<float2> uvs;      // TEXCOORD_0
    std::vector<float4> colors;   // COLOR_0
    struct Custom {
        std::string name;  // such as _SLOT_WEIGHTS0
        std::vector<float4> values;
    };
    std::vector<Custom> custom;
    std::vector<GltfPrimitive> primitives;
};

struct GltfNode {
    std::string name;
    uint32_t mesh = 0;
    float3 translation;
    quat rotation;
    float scale = 1.0f;
};

// Writes the file; false with error saying why when it cannot.
bool WriteGlb(const std::string& path, const std::vector<GltfMesh>& meshes, const std::vector<GltfMaterial>& materials,
              const std::vector<GltfNode>& nodes, std::string& error);
