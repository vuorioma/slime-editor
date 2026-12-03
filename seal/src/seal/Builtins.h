#pragma once

// The built-in nodes: every primitive, profile and operation (seal/docs/seal.txt, Part 2), with its arguments, their
// types, limits and defaults, what it takes as children, and its documentation. The evaluator checks calls against
// it and writes output from it; the docs are generated from it.

#include "seal/Value.h"

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace seal {

enum class ArgType {
    Float,
    Int,          // a whole number
    Vec2,
    Vec3,
    FloatOrVec2,  // a float, or a vec2 per axis
    FloatOrVec3,
    Direction2,   // a vec2, normalized; not zero
    Direction3,
    Counts3,      // a vec3 of whole numbers
    String,
    Bone,
    Bool,
    Point,        // a vec2 or a vec3: a curve's points, all of one
    Curve,        // a 2D or a 3D curve
    FloatList,    // a float, or a list of them of any length, each an expression
};

enum class Limit {
    Any,
    Positive,     // > 0
    NonNegative,  // >= 0
};

struct ArgSpec {
    std::string name;
    ArgType type = ArgType::Float;
    Limit limit = Limit::Any;
    bool constant = false;              // must not depend on a run-time parameter
    // The value when it is left out, as SEAL source: "0.5", "[1 1 1]", "\"default\"", "[[0 0] [1 0]]". Every argument
    // has one but a bone, whose absence means none.
    std::string defaultSource;
    std::string doc;
};

enum class Category { Primitive, Profile, Curve, Solid, Operation };

// What an operation does, which the language's rules name: nothing that moves space goes around on-bone, and the
// copies of one that folds space stay inside their cells.
enum class Kind {
    None,            // a primitive, a profile or a solid
    Combines,        // makes one of several: union, subtract, the blends, morph, split
    MovesSpace,      // moves, turns, copies or bends: translate, rotate, the repeats, twist
    ChangesSurface,  // inflate, shrink, skin, displace, noise
    Paints,          // materialize, paint
    FollowsBone,     // on-bone
};

// What a node takes after its arguments.
enum class Children { None, Shapes, Profiles, Geometry, OneProfile, Curves };

struct NodeSpec {
    std::string name;
    Category category = Category::Primitive;
    // Every argument is written by keyword. The output writes args by position, in order, and options by keyword.
    std::vector<ArgSpec> args;
    std::vector<ArgSpec> options;
    bool variadic = false;         // the last arg takes a point or a list of points, at least minVariadic
    uint32_t minVariadic = 1;
    bool fromTo = false;           // :from and :to may replace the last positional argument (the height)
    // :axis, in the source only: the direction to turn the node's own axis, its default, to. A primitive or a solid
    // is turned onto it, an operation that takes one thing works about it, a profile is turned in its plane. The output has a rotate.
    std::optional<ArgSpec> axis;
    // :up, in the source only, with :axis: the direction a bend curls toward, its default Y. The output turns the
    // node's own frame, X along and Y up, onto :axis and :up.
    std::optional<ArgSpec> up;
    // :align, in the source only: the point of the node's box put at the origin, each component -1 (the low side) to
    // 1 (the high side), 0 its middle. The output wraps the node in an align.
    std::optional<ArgSpec> align;
    bool internal = false;         // in the output only, never written in a file: align
    Children children = Children::None;
    Kind kind = Kind::None;
    bool single = false;           // an operation that takes one thing: given several, it takes their union
    bool curves = false;           // takes curves too, a 2D one by its profile form: translate, rotate, scale
    Type makes = Type::Shape;      // a conversion's result: a shape, or a profile for fill and stroke
    Type curveKind = Type::Curve3; // the curves it takes: Curve2 for 2D only, Curve3 for either (a 2D one lifted)
    uint32_t minChildren = 0;
    uint32_t maxChildren = 0;      // 0: no limit
    std::string usage;             // how it is written, for the docs: (cone bottom top height)
    std::string doc;

    // What a call makes: a shape for a primitive or solid, a profile for a profile, and what its children are for
    // an operation.
    bool MakesProfile(bool childrenAreProfiles) const;
};

// Names, as errors and the docs write them: "float or vec3", "> 0", "shapes", "operation".
const char* ArgTypeName(ArgType type);
const char* LimitName(Limit limit);
const char* ChildrenName(Children children);
const char* CategoryName(Category category);
const char* KindName(Kind kind);

// Every built-in, in the order the docs list them. A name can have two: an operation's form for shapes and its form
// for profiles (translate, rotate, scale, mirror).
const std::vector<NodeSpec>& Nodes();
// The built-ins of a name: none, one, or the shape form and then the profile form.
std::vector<const NodeSpec*> FindNodes(std::string_view name);

}  // namespace seal
