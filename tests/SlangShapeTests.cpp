#include "ShaderCompiler.h"

#include <doctest/doctest.h>

#include <fstream>
#include <iterator>
#include <string>

namespace {

std::string ReadShape(const std::string& name) {
    std::ifstream in(std::string(ENGINE_ROOT_DIR) + "/content/shapes/" + name + ".slang", std::ios::binary);
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

// Calls a shape for its bounds and each kind of evaluation, so all of them are specialized and compiled to DXIL.
const char* kShapeTestShader = R"(
import sdf;
import table;
import blob;

RWStructuredBuffer<float4> g_output : register(u0);

float4 probe<S : IShape>(float3 p, S.Params prm) {
    Aabb box = S.bounds(prm);
    SdfSample s = S.eval<SdfSample>(p, prm);
    return float4(S.eval<float>(p, prm) + box.lo.x + box.hi.y, s.d + s.motion.x, float(s.m.ids.x), S.eval<SdfGrad>(p, prm).g.x);
}

[shader("compute")]
[numthreads(64, 1, 1)]
void csMain(uint3 id : SV_DispatchThreadID) {
    float3 p = float3(id) * 0.01;
    Table.Params none;
    Blob.Params blob;
    blob.radius = 0.6;
    blob.blend = 0.2 + p.x;
    g_output[id.x] = probe<Table>(p, none) + probe<Blob>(p, blob);
}
)";

}  // namespace

TEST_CASE("the ported shape files compile for their bounds and every evaluation") {
    ShaderCompiler compiler;
    compiler.Init(ENGINE_SHADER_DIR);
    compiler.AddSourceModule("table", ReadShape("table"));
    compiler.AddSourceModule("blob", ReadShape("blob"));
    compiler.AddSourceModule("shape_test", kShapeTestShader);
    std::vector<uint8_t> dxil;
    CHECK_NOTHROW(dxil = compiler.Compile("shape_test", "csMain"));
    CHECK(dxil.size() > 0);
}
