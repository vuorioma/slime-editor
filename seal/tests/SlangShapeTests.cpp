#include <doctest/doctest.h>

#include "seal/Docs.h"
#include "seal/Error.h"
#include "seal/Evaluator.h"
#include "seal/SlangShape.h"

#include <map>

using namespace seal;

namespace {

SlangShape Generate(const std::string& text, const std::string& path) {
    FileReader read = [&](const std::string& p) {
        if (p != path) throw Error(ErrorKind::File, {p}, "cannot read the file");
        return text;
    };
    return GenerateSlang(Evaluate(path, read), path);
}

std::map<std::string, std::string> DocsExamples() {
    std::map<std::string, std::string> examples;
    for (const auto& [name, text] : DocExamples(Documentation())) examples[name] = text;
    return examples;
}

bool Has(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }

}  // namespace

TEST_CASE("a shape is one struct, its slots named in the order the output names them") {
    SlangShape shape = Generate(R"((defshape two-tone [(size [1 1 1]) (open false)]
        (materialize "oak" (box size))
        (materialize "brass" (sphere 0.1))
        (materialize "oak" (sphere 0.2))))", "two_tone.seal");
    CHECK(shape.type == "SealTwoTone");
    CHECK(shape.materials == std::vector<std::string>{"oak", "brass"});
    CHECK(shape.parts == 0);
    CHECK(Has(shape.source, "public struct SealTwoTone : IShape {"));
    CHECK(Has(shape.source, "public float3 size;"));
    CHECK(Has(shape.source, "public uint open;"));
    // Full sizes become the library's half sizes; slot 1 is brass.
    CHECK(Has(shape.source, "sdfBox<R>(p, (prm.size) * 0.5, 0.0, 0u)"));
    CHECK(Has(shape.source, "sdfSphere<R>(p, 0.1, 1u)"));
}

TEST_CASE("a split makes parts, and a proxy a shadow shape") {
    std::map<std::string, std::string> examples = DocsExamples();
    SlangShape lamp = Generate(examples["desk_lamp.seal"], "desk_lamp.seal");
    // The base, the switch, the two arms blended into one, and the head.
    CHECK(lamp.parts == 4);
    CHECK(Has(lamp.source, "public struct SealDeskLamp : IShapeParts {"));
    CHECK(Has(lamp.source, "public Bone lower_arm;"));
    CHECK(lamp.materials == std::vector<std::string>{"cast-iron", "black-plastic", "switch-red", "aluminium", "green-enamel", "cream", "bulb"});
    SlangShape crate = Generate(examples["crate.seal"], "crate.seal");
    CHECK(Has(crate.source, "public struct SealCrate : IShape, IShadowShape {"));
    CHECK(Has(crate.source, "public static float shadow(float3 p, Params prm) {"));
}
