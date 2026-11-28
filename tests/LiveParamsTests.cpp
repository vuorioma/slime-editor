#include "core/LiveParams.h"

#include <doctest/doctest.h>

namespace {

LiveLayout Analyze(const std::string& text, const ShapeParams& values) { return AnalyzeParams(ShapeFile::Parse(text), values); }

// Every live number, worked out from the layout at other values, matches the shape built there.
void CheckPredicts(const std::string& text, const ShapeParams& at, const ShapeParams& other) {
    ShapeFile file = ShapeFile::Parse(text);
    LiveLayout layout = AnalyzeParams(file, at);
    ShapeParams values = at;
    for (const std::string& param : layout.params) values[param] = other.at(param);
    std::vector<SdfNode> built = file.Build(values).Nodes();
    for (const LiveField& field : layout.fields) {
        float predicted = field.constant;
        for (const LiveField::Term& term : field.terms) predicted += term.scale * values.at(layout.params[term.param]);
        CHECK(predicted == doctest::Approx(NodeFloats(built[field.node].data)[field.field]).epsilon(1e-4));
    }
}

}  // namespace

TEST_CASE("sizes, offsets and blend radii are live") {
    const std::string text = "(smooth-union $blend (box $w 1 $w 0.1) (move 0 $lift 0 (sphere $radius)))";
    LiveLayout layout = Analyze(text, {{"blend", 0.2f}, {"w", 1.0f}, {"lift", 0.6f}, {"radius", 0.4f}});
    CHECK(layout.params == std::vector<std::string>{"blend", "w", "lift", "radius"});
    CHECK(layout.baked.empty());
    CheckPredicts(text, {{"blend", 0.2f}, {"w", 1.0f}, {"lift", 0.6f}, {"radius", 0.4f}},
                  {{"blend", 0.5f}, {"w", 3.0f}, {"lift", -1.0f}, {"radius", 1.5f}});
    CHECK(layout.nodeLive.back());
}

TEST_CASE("a box's full size is twice its half size, and the slope says so") {
    LiveLayout layout = Analyze("(box $size 1 1)", {{"size", 2.0f}});
    REQUIRE(layout.fields.size() == 1);
    CHECK(layout.fields[0].field == 0);
    CHECK(layout.fields[0].terms[0].scale == doctest::Approx(0.5f));
    CHECK(layout.fields[0].constant == doctest::Approx(0.0f));
}

TEST_CASE("angles, counts, slots and warps are compiled in") {
    CHECK(Analyze("(rotate-y $angle (box 1 1 1))", {{"angle", 30.0f}}).baked == std::vector<std::string>{"angle"});
    CHECK(Analyze("(repeat-polar $n (move 1 0 0 (sphere 0.2)))", {{"n", 6.0f}}).baked == std::vector<std::string>{"n"});
    CHECK(Analyze("(slot $s (sphere 1))", {{"s", 0.0f}}).baked == std::vector<std::string>{"s"});
    CHECK(Analyze("(twist 30 (box $w 1 1))", {{"w", 1.0f}}).baked == std::vector<std::string>{"w"});
    // A smoothness of 0 makes the hard union, so it cannot be live from there.
    CHECK(Analyze("(smooth-union $k (sphere 1) (box 1 1 1))", {{"k", 0.0f}}).baked == std::vector<std::string>{"k"});
}

TEST_CASE("parameters that multiply each other are compiled in, and the others stay live") {
    const std::string text = "(union (scale $s (move $x 0 0 (sphere 1))) (sphere $r))";
    LiveLayout layout = Analyze(text, {{"s", 1.0f}, {"x", 2.0f}, {"r", 0.5f}});
    CHECK(layout.params == std::vector<std::string>{"r"});
    CHECK(layout.baked == std::vector<std::string>{"s", "x"});
}

TEST_CASE("a shape without parameters has no live layout") {
    LiveLayout layout = Analyze("(sphere 1)", {});
    CHECK(layout.Empty());
    CHECK(layout.fields.empty());
}
