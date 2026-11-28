#include "core/ShapeFile.h"

#include <doctest/doctest.h>

#include <string>

namespace {

Shape Parsed(const std::string& text, const ShapeParams& params = {}) { return ShapeFile::Parse(text).Build(params); }

// The two shapes have the same distance at points on a grid around the origin.
void CheckSame(const Shape& a, const Shape& b) {
    for (float x = -2.1f; x <= 2.1f; x += 0.37f)
        for (float y = -2.1f; y <= 2.1f; y += 0.41f)
            for (float z = -2.1f; z <= 2.1f; z += 0.43f) REQUIRE(a.Distance({x, y, z}) == doctest::Approx(b.Distance({x, y, z})));
}

// The message of the error that parsing text throws, with its position.
std::string ErrorOf(const std::string& text) {
    try {
        ShapeFile::Parse(text, "test.sdf");
    } catch (const ShapeFileError& error) {
        return error.what();
    }
    return "no error";
}

}  // namespace

TEST_CASE("each primitive form builds the shape its factory does") {
    CheckSame(Parsed("(sphere 0.5)"), Sdf::Sphere(0.5f));
    CheckSame(Parsed("(box 1 2 3)"), Sdf::Box(1, 2, 3));
    CheckSame(Parsed("(box 1 2 3 0.1)"), Sdf::Box(1, 2, 3, 0.1f));
    CheckSame(Parsed("(capsule 0.3 1.8)"), Sdf::Capsule(0.3f, 1.8f));
    CheckSame(Parsed("(cylinder 0.5 1 0.05)"), Sdf::Cylinder(0.5f, 1, 0.05f));
    CheckSame(Parsed("(torus 1 0.2)"), Sdf::Torus(1, 0.2f));
    CheckSame(Parsed("(cone 1 0.5 0.2)"), Sdf::Cone(1, 0.5f, 0.2f));
    CheckSame(Parsed("(ellipsoid 1 0.5 0.7)"), Sdf::Ellipsoid(1, 0.5f, 0.7f));
    CheckSame(Parsed("(plane 0 1 0 -0.5)"), Sdf::Plane({0, 1, 0}, -0.5f));
}

TEST_CASE("profiles become solids through extrude and revolve") {
    CheckSame(Parsed("(extrude 0.4 (rectangle 1 0.5 0.1))"), Sdf::Extrude(Sdf2D::Rectangle({1, 0.5f}, 0.1f), 0.4f));
    CheckSame(Parsed("(revolve 0.8 (circle 0.2))"), Sdf::Revolve(Sdf2D::Circle(0.2f), 0.8f));
    CheckSame(Parsed("(revolve (move 0.5 0 (rotate 30 (segment 0 0 0.3 0.4))))"),
              Sdf::Revolve(Sdf2D::Segment({0, 0}, {0.3f, 0.4f}).Rotate(30).Move(0.5f, 0)));
    CheckSame(Parsed("(extrude 0.2 (smooth-union 0.1 (circle 0.3) (triangle 0 0 1 0 0 1)))"),
              Sdf::Extrude(Sdf2D::Circle(0.3f).SmoothUnion(Sdf2D::Triangle({0, 0}, {1, 0}, {0, 1}), 0.1f), 0.2f));
    CheckSame(Parsed("(extrude 0.2 (round 0.05 (arc 1 120 0.1)))"), Sdf::Extrude(Sdf2D::Arc(1, 120, 0.1f).Round(0.05f), 0.2f));
}

TEST_CASE("modifiers take their numbers first and the shape last") {
    Shape box = Sdf::Box(1, 0.5f, 0.3f);
    const std::string b = "(box 1 0.5 0.3)";
    CheckSame(Parsed("(move 0.1 0.2 0.3 " + b + ")"), box.Move(0.1f, 0.2f, 0.3f));
    CheckSame(Parsed("(rotate 1 1 0 40 " + b + ")"), box.Rotate(Normalize(float3{1, 1, 0}), 40));
    CheckSame(Parsed("(rotate-x 30 (rotate-y 20 (rotate-z 10 " + b + ")))"), box.RotateZ(10).RotateY(20).RotateX(30));
    CheckSame(Parsed("(scale 2 " + b + ")"), box.Scale(2));
    CheckSame(Parsed("(place 1 0 2 45 " + b + ")"), box.Place({1, 0, 2}, 45));
    CheckSame(Parsed("(repeat 2 0 0 3 0 0 " + b + ")"), box.Repeat({2, 0, 0}, {3, 0, 0}));
    CheckSame(Parsed("(repeat-polar 6 (move 1 0 0 " + b + "))"), box.Move(1, 0, 0).RepeatPolar(6));
    CheckSame(Parsed("(mirror 1 0 1 (move 1 0 1 " + b + "))"), box.Move(1, 0, 1).Mirror(true, false, true));
    CheckSame(Parsed("(twist 30 " + b + ")"), box.Twist(30));
    CheckSame(Parsed("(bend 20 " + b + ")"), box.Bend(20));
    CheckSame(Parsed("(displace 0.02 10 " + b + ")"), box.Displace(0.02f, 10));
    CheckSame(Parsed("(noise 0.05 2 3 " + b + ")"), box.Noise(0.05f, 2, 3));
    CheckSame(Parsed("(round 0.1 (onion 0.05 " + b + "))"), box.Onion(0.05f).Round(0.1f));
}

TEST_CASE("operations take any number of children") {
    Shape a = Sdf::Sphere(0.6f), b = Sdf::Box(1, 1, 1).Move(0.5f, 0, 0), c = Sdf::Cylinder(0.2f, 3);
    const std::string sa = "(sphere 0.6)", sb = "(move 0.5 0 0 (box 1 1 1))", sc = "(cylinder 0.2 3)";
    CheckSame(Parsed("(union " + sa + " " + sb + " " + sc + ")"), Sdf::Union({a, b, c}));
    CheckSame(Parsed("(smooth-union 0.2 " + sa + " " + sb + ")"), a.SmoothUnion(b, 0.2f));
    CheckSame(Parsed("(subtract " + sb + " " + sa + " " + sc + ")"), b.Subtract(a).Subtract(c));
    CheckSame(Parsed("(smooth-subtract 0.1 " + sb + " " + sa + ")"), b.Subtract(a, 0.1f));
    CheckSame(Parsed("(intersect " + sa + " " + sb + ")"), a.Intersect(b));
    CheckSame(Parsed("(smooth-intersect 0.1 " + sa + " " + sb + ")"), a.Intersect(b, 0.1f));
}

TEST_CASE("slots and bones carry through") {
    Shape shape = Parsed("(union (slot 0 (sphere 1)) (slot 2 (move 2 0 0 (sphere 1))))");
    CHECK(shape.Slots() == std::vector<uint32_t>{0, 2});
    CHECK(Parsed("(union (bone 3 (sphere 0.1)) (bone 7 (sphere 0.1)))").Bones() == std::vector<uint32_t>{3, 7});
}

TEST_CASE("a def is one shared node, and comments are skipped") {
    Shape shape = Parsed(R"(
        ; a table
        (def leg (cylinder 0.04 0.72))  ; one leg
        (def half 0.5)
        (union
          (slot 0 (move 0 0.74 0 (box 1.2 0.04 0.8 0.01)))
          (move half 0 0 leg)
          (move -0.5 0 0 leg))
    )");
    size_t cylinders = 0;
    for (const SdfNode& node : shape.Nodes()) cylinders += std::holds_alternative<SdfNodes::Cylinder>(node.data);
    CHECK(cylinders == 1);
}

TEST_CASE("parameters take their values when the shape is built") {
    ShapeFile file = ShapeFile::Parse("(smooth-union $blend (box 1 1 1 0.1) (move 0 0.6 0 (sphere $radius)))");
    CHECK(file.Params() == std::vector<std::string>{"blend", "radius"});
    Shape built = file.Build({{"blend", 0.2f}, {"radius", 0.4f}});
    CheckSame(built, Sdf::Box(1, 1, 1, 0.1f).SmoothUnion(Sdf::Sphere(0.4f).Move(0, 0.6f, 0), 0.2f));
    CHECK_THROWS_WITH_AS(file.Build({{"blend", 0.2f}}), "<text>:1:60: $radius has no value", ShapeFileError);
    CHECK_THROWS_WITH_AS(file.Build({{"blend", 0.2f}, {"radius", 0.4f}, {"raduis", 1.0f}}), "<text>: there is no $raduis in the file",
                         ShapeFileError);
}

TEST_CASE("errors say where they are") {
    CHECK(ErrorOf("(sphere 1") == "test.sdf:1:1: this ( is never closed");
    CHECK(ErrorOf("(sphere 1))") == "test.sdf:1:11: unexpected )");
    CHECK(ErrorOf("(union\n  (sphere 1)\n  (sphear 2))") == "test.sdf:3:4: 'sphear' is not a form");
    CHECK(ErrorOf("(box 1 2)") == "test.sdf:1:1: usage: (box x y z [rounding])");
    CHECK(ErrorOf("(move 1 2 3 4)") == "test.sdf:1:1: usage: (move x y z S)");
    CHECK(ErrorOf("(slot 1.5 (sphere 1))") == "test.sdf:1:7: slot takes a whole number of 0 or more here, not 1.5");
    CHECK(ErrorOf("(union (sphere 1) (circle 1))") == "test.sdf:1:19: union takes a shape here, not a profile");
    CHECK(ErrorOf("(sphere 1x)") == "test.sdf:1:9: '1x' is not a number");
    CHECK(ErrorOf("(move 0 1 0 leg)") == "test.sdf:1:13: 'leg' is not defined");
    CHECK(ErrorOf("(sphere 1) (sphere 2)") == "test.sdf:1:12: a file holds one shape; join them with (union ...)");
    CHECK(ErrorOf("(sphere 1) (def r 2)") == "test.sdf:1:12: defs come before the shape");
    CHECK(ErrorOf("(def box 1) (sphere 1)") == "test.sdf:1:6: 'box' is a form; a def needs another name");
    CHECK(ErrorOf("(circle 1)") == "test.sdf:1:1: the file's shape is a profile, not a shape");
    CHECK(ErrorOf("; nothing") == "test.sdf: the file has no shape");
    CHECK_THROWS_WITH_AS(ShapeFile::Load("no/such/file.sdf"), "no/such/file.sdf: cannot read the file", ShapeFileError);
}
