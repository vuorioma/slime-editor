#include "core/SceneModule.h"

#include <algorithm>
#include <format>

// The values of the Params in the order of the layout: one 32-bit value per component, floats as their bits.
std::string GenerateLoadParams(const ShapeLayout& layout, const std::string& paramsType, const std::string& name) {
    std::string source = std::format("{} {}() {{\n    {} prm = {{}};\n", paramsType, name, paramsType);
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
        } else if (field.type == ParamField::Type::Volume) {
            source += std::format("    prm.{0}.texture = {1};\n    prm.{0}.blocks = {2};\n", field.name, value(0), value(1));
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
    for (size_t i = 0; i < shapes.size(); ++i) source += "\n" + GenerateLoadParams(shapes[i], shapes[i].type + ".Params", std::format("loadParams{}", i));

    // What each function does with shape i: bind the Object's pose and values, then call the shape with them, and
    // with the part for a shape in parts (whole names the function of a shape that is one, partwise of one in parts).
    auto call = [&](size_t i, const char* whole, const char* partwise, const char* arguments) {
        if (shapes[i].parts == 0) return std::format("{}.{}({}loadParams{}())", shapes[i].type, whole, arguments, i);
        return std::format("{}.{}(part, {}loadParams{}())", shapes[i].type, partwise, arguments, i);
    };
    // shadowwise names the function that a shape with a shadow shape answers its shadow entry with (part kShadowPart
    // in slang/common/Shared.h), for the functions shadow entries are called with.
    auto cases = [&](const char* before, const char* whole, const char* partwise, const char* arguments, const char* after,
                     const char* shadowwise = nullptr) {
        std::string text;
        for (size_t i = 0; i < shapes.size(); ++i) {
            std::string shadow;
            if (shadowwise && shapes[i].shadow)
                shadow = std::format("if (part == 0xFFFFFFFEu) {}{}.{}({}loadParams{}()){} ", before, shapes[i].type, shadowwise, arguments, i, after);
            text += std::format("    case {}: bindPose(pose); {}{}{}{}\n", i, shadow, before, call(i, whole, partwise, arguments), after);
        }
        return text;
    };

    source += "\npublic float mapDist(uint shape, uint part, float3 p, Pose pose) {\n    switch (shape) {\n";
    source += cases("return ", "eval<float>", "evalPart<float>", "p, ", ";", "shadow");
    source += "    }\n    return kSdfFar;\n}\n";

    source +=
        "\npublic float mapMaterial(uint shape, uint part, float3 p, Pose pose, out MaterialSet m, out SurfaceUv uv, out float3 motion, out float displacement) {\n"
        "    SdfSample s = SdfSample.leaf(kSdfFar, 0);\n"
        "    switch (shape) {\n";
    source += cases("s = ", "eval<SdfSample>", "evalPart<SdfSample>", "p, ", "; break;");
    source += "    }\n    m = s.m;\n    uv = s.uv;\n    motion = s.motion;\n    displacement = s.displacement;\n    return s.d;\n}\n";

    // The gradient is the derivative of the distance with respect to p, by forward differentiation along one axis per
    // pass of a loop, so the shape code is compiled once. It measured as fast as one backward pass (bwd_diff), which
    // took twice as long to compile. The distance comes with it, as the differentiation's primal value.
    source +=
        "\npublic float4 mapGradient(uint shape, uint part, float3 p, Pose pose) {\n"
        "    float4 g = float4(0.0, 0.0, 0.0, kSdfFar);\n"
        "    [loop]\n"
        "    for (uint axis = 0; axis < 3; ++axis) {\n"
        "        DifferentialPair<float3> dp = diffPair(p, float3(axis == 0 ? 1.0 : 0.0, axis == 1 ? 1.0 : 0.0, axis == 2 ? 1.0 : 0.0));\n"
        "        DifferentialPair<float> d = diffPair(kSdfFar, 0.0);\n"
        "        switch (shape) {\n";
    for (size_t i = 0; i < shapes.size(); ++i) {
        std::string differentiated = std::format("fwd_diff({}.{})", shapes[i].type, shapes[i].parts == 0 ? "eval<float>" : "evalPart<float>");
        source += std::format("        case {}: bindPose(pose); d = {}({}dp, loadParams{}()); break;\n", i, differentiated,
                              shapes[i].parts == 0 ? "" : "part, ", i);
    }
    source += "        }\n        g[axis] = d.d;\n        g.w = d.p;\n    }\n    return g;\n}\n";

    source += "\npublic Aabb mapBounds(uint shape, uint part, Pose pose) {\n    switch (shape) {\n";
    source += cases("return ", "bounds", "partBounds", "", ";", "shadowBounds");
    source += "    }\n    return Aabb(float3(0.0), float3(0.0));\n}\n";
    return source;
}
