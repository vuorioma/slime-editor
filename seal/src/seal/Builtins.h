#pragma once

// The built-in nodes: every primitive, profile, operation and modifier (SEAL.md, Part 2), with its arguments, their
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
    std::optional<double> defaultValue; // keyword arguments: the value when left out
    std::string doc;
};

enum class Category { Primitive, Profile, Solid, Operation, Modifier };

// What a node takes after its arguments.
enum class Children { None, Shapes, Profiles, Geometry, OneProfile };

struct NodeSpec {
    std::string name;
    Category category = Category::Primitive;
    std::vector<ArgSpec> args;     // positional, in order
    std::vector<ArgSpec> options;  // by keyword
    bool variadic = false;         // the last positional argument repeats, at least once
    uint32_t minVariadic = 1;
    bool fromTo = false;           // :from and :to may replace the last positional argument (the height)
    Children children = Children::None;
    uint32_t minChildren = 0;
    uint32_t maxChildren = 0;      // 0: no limit
    std::string usage;             // how it is written, for the docs: (cone bottom top height)
    std::string doc;

    // What a call makes: a shape for a primitive or solid, a profile for a profile, and what its children are for
    // an operation or modifier.
    bool MakesProfile(bool childrenAreProfiles) const;
};

// Names, as errors and the docs write them: "float or vec3", "> 0", "shapes", "modifier".
const char* ArgTypeName(ArgType type);
const char* LimitName(Limit limit);
const char* ChildrenName(Children children);
const char* CategoryName(Category category);

// Every built-in, in the order the docs list them. A name can have two: a modifier's form for shapes and its form
// for profiles (translate, rotate, scale, mirror).
const std::vector<NodeSpec>& Nodes();
// The built-ins of a name: none, one, or the shape form and then the profile form.
std::vector<const NodeSpec*> FindNodes(std::string_view name);

// The built-ins and the math functions' names as JSON, for the docs (seal/docs/gen_docs.py):
// {"nodes": [{"name", "category", "usage", "doc", "args": [{"name", "type", "limit", "constant", "doc"}],
//   "options": [{... "default"}], "variadic", "fromTo", "children", "minChildren", "maxChildren"}], "math": [names]}
std::string RegistryJson();

}  // namespace seal
