#pragma once

// The built-in nodes: every primitive, profile, curve and operation (slime/docs/SKILL.md, Parts 2 and 3), with its
// arguments, their types, limits and defaults, what it takes as children, and its documentation. The evaluator checks
// calls against it and writes output from it; the docs are generated from it. A call of one makes a shape, a profile
// or a curve, which the output holds as its node.

#include "slime/Value.h"

#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace slime {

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
    Bool,
    Point,        // a vec2 or a vec3: a curve's points, all of one
    Curve,        // a curve: a built-in's, or a function of a float, sampled
    FloatList,    // a float, or a list of them of any length, each an expression
    Material,     // a material: a dictionary, {:color [1 0 0]}
    Region,       // a shape that marks where, adding nothing: paint's :region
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
    // Given with no keyword, after the keywords, in order, before what the node works on; it has no default. Every
    // other argument has a keyword and is optional.
    bool required = false;
    // The value when it is left out, as Slime source: "0.5", "[1 1 1]", "\"default\"", "[[0 0] [1 0]]". Every optional
    // argument has one but paint's region, whose absence means everywhere.
    std::string defaultSource;
    std::string doc;
};

enum class Category { Primitive, Profile, Curve, Solid, Operation };

// What an operation does, which the language's rules name: the copies of one that folds space stay inside their
// cells.
enum class Kind {
    None,            // a primitive, a profile or a solid
    Combines,        // makes one of several: union, subtract, the blends, morph
    MovesSpace,      // moves, turns, copies or bends: translate, rotate, the repeats, twist
    ChangesSurface,  // inflate, shrink, skin, displace, noise
    Paints,          // materialize, paint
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

// What a material's key holds.
enum class MaterialValue {
    Rgb,        // a vec3 of linear RGB, each >= 0
    Fractions,  // a vec3, each 0 to 1
    Fraction,   // a float from 0 to 1
    Positive,   // a float > 0
    Meters,     // a float, any sign: a length
    Texture,    // a texture alone: its path, a string
};

// A key of a material, a dictionary, {:color [1 0 0] :orm [1 0.4 0]}, which the renderer and the export read. Each is
// optional; left out, it takes its default, so {} is plain white. Its value is a number or vector, or where the key
// takes one, a texture's path, a string, relative to the file; unless it is constant, it may also depend on the point
// being shaded (SurfaceFunctions) or on a parameter.
struct MaterialKeySpec {
    std::string name;  // without the colon
    MaterialValue value = MaterialValue::Fraction;
    std::string defaultSource;  // empty: none, or what another key gives
    std::string doc;
    bool texture = false;   // takes a texture's path as well as its value
    bool constant = false;  // the same all over the surface, and at every value of the parameters
};

const char* MaterialValueName(MaterialValue value);
const std::vector<MaterialKeySpec>& MaterialKeys();
const MaterialKeySpec* FindMaterialKey(std::string_view name);

// The built-ins whose values depend on the surface point a material is evaluated at, which only a material's values
// take: (texture "bricks.jpg"), (noise), (cavity), (edge), (height), (position), (normal); and mix and remap, which
// work on them and on constants alike. Their output is an expression whose head starts "surface-" (ReadsSurface).
struct SurfaceFunctionSpec {
    std::string name;
    std::string usage;  // as the docs write it: (texture path :scale 1)
    std::string doc;
};
const std::vector<SurfaceFunctionSpec>& SurfaceFunctions();
bool IsSurfaceFunction(std::string_view name);
// Whether an output expression depends on the surface point: holds a (surface-... ) form.
bool ReadsSurface(const Form& f);

// Every built-in, in the order the docs list them. A name can have two: an operation's form for shapes and its form
// for profiles (translate, rotate, scale, mirror).
const std::vector<NodeSpec>& Nodes();
// The built-ins of a name: none, one, or the shape form and then the profile form.
std::vector<const NodeSpec*> FindNodes(std::string_view name);

}  // namespace slime
