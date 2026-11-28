#include "core/SceneModule.h"

#include <algorithm>
#include <format>

namespace {

// The function that reads an Object's values of a shape file's Params from its span of the params buffer, in the
// order of the layout: one 32-bit value per component, floats as their bits.
std::string LoadParams(const ShapeLayout& layout, size_t shape) {
    std::string source = std::format("{}.Params loadParams{}() {{\n    {}.Params prm = {{}};\n", layout.type, shape, layout.type);
    if (!layout.fields.empty())
        source += "    Pose pose = Pose.bound();\n"
                  "    StructuredBuffer<uint> values = ResourceDescriptorHeap[pose.params];\n"
                  "    uint at = pose.paramsOffset;\n";
    for (const ParamField& field : layout.fields) {
        auto value = [&](uint32_t component) {
            std::string raw = std::format("values[at + {}]", field.offset + component);
            return field.type == ParamField::Type::Float ? "asfloat(" + raw + ")" : field.type == ParamField::Type::Int ? "asint(" + raw + ")" : raw;
        };
        if (field.type == ParamField::Type::Bone) {
            source += std::format("    prm.{}.index = {};\n", field.name, value(0));
        } else if (field.components == 1) {
            source += std::format("    prm.{} = {};\n", field.name, value(0));
        } else {
            const char* scalar = field.type == ParamField::Type::Float ? "float" : field.type == ParamField::Type::Int ? "int" : "uint";
            std::string components;
            for (uint32_t i = 0; i < field.components; ++i) components += (i ? ", " : "") + value(i);
            source += std::format("    prm.{} = {}{}({});\n", field.name, scalar, field.components, components);
        }
    }
    return source + "    return prm;\n}\n";
}

}  // namespace

std::string GenerateSceneModule(const std::vector<ShapeLayout>& shapes) {
    std::string source =
        "// Generated from the scene's shape files by src/core/SceneModule.cpp.\n"
        "\n"
        "import sdf;\n";
    std::vector<std::string> imported;
    for (const ShapeLayout& shape : shapes) {
        if (std::find(imported.begin(), imported.end(), shape.module) != imported.end()) continue;
        imported.push_back(shape.module);
        source += std::format("import {};\n", shape.module);
    }
    for (size_t i = 0; i < shapes.size(); ++i) source += "\n" + LoadParams(shapes[i], i);

    // What each function does with shape i: bind the Object's pose and values, then call the shape with them.
    auto cases = [&](const char* before, const char* call, const char* after) {
        std::string text;
        for (size_t i = 0; i < shapes.size(); ++i)
            text += std::format("    case {}: bindPose(pose); {}{}.{}loadParams{}()){}\n", i, before, shapes[i].type, call, i, after);
        return text;
    };

    source += "\npublic float mapDist(uint shape, float3 p, Pose pose) {\n    switch (shape) {\n";
    source += cases("return ", "eval<float>(p, ", ";");
    source += "    }\n    return kSdfFar;\n}\n";

    source +=
        "\npublic float mapMaterial(uint shape, float3 p, Pose pose, out MaterialSet m, out SurfaceUv uv, out float3 motion) {\n"
        "    SdfSample s = SdfSample.leaf(kSdfFar, 0);\n"
        "    switch (shape) {\n";
    source += cases("s = ", "eval<SdfSample>(p, ", "; break;");
    source += "    }\n    m = s.m;\n    uv = s.uv;\n    motion = s.motion;\n    return s.d;\n}\n";

    source += "\npublic SdfGrad mapGradient(uint shape, float3 p, Pose pose) {\n    switch (shape) {\n";
    source += cases("return ", "eval<SdfGrad>(p, ", ";");
    source += "    }\n    return SdfGrad.leafGrad(kSdfFar, float3(0, 1, 0), 0, SurfaceUv.none());\n}\n";

    source += "\npublic Aabb mapBounds(uint shape, Pose pose) {\n    switch (shape) {\n";
    source += cases("return ", "bounds(", ";");
    source += "    }\n    return Aabb(float3(0.0), float3(0.0));\n}\n";
    return source;
}
