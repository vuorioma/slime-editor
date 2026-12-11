#pragma once

// Values: what evaluating a form gives (slime/docs/SKILL.md, Data types). A number, bool or vector is a constant, held
// as numbers, or depends on something known only as the shape runs, held as the output expression that computes it: a
// run-time parameter. Copies are what a for gives: its body once per value, which an operation takes as separate
// arguments. A function is what fn and defn make, which a call applies. A built-in's shape, profile or curve is held
// as its output tree; a built-in curve is a function of a float too, which a call evaluates at a constant t. A dictionary is what {:color [1 0 0] ...} makes: its keys, in
// order, and their values; what a material function returns. A slot is @wood: the name of a material slot, which paint
// paints with.

#include "slime/Form.h"

#include <cstdint>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

namespace slime {

enum class Type { Int, Float, Bool, Vec2, Vec3, Vec4, String, Shape, Profile, Curve2, Curve3, Copies, Function, Dictionary, Slot };

struct Closure;  // the evaluator's: a function's parameters, body and the names it closes over

const char* TypeName(Type type);
bool IsNumeric(Type type);  // int, float or a vector
bool IsVector(Type type);
bool IsGeometry(Type type);  // shape, profile or curve
bool IsCurve(Type type);     // a 2D or a 3D curve
// Components of a number, bool or vector: 1 for a scalar, 2 to 4 for a vector.
uint32_t Components(Type type);
Type VectorType(uint32_t components);  // Float for 1

struct Value {
    struct Entry;

    Type type = Type::Float;
    bool runtime = false;      // a number, bool or vector that depends on a run-time parameter or on a point
    double v[4] = {};          // a constant's components
    std::string text;          // a string's contents, a slot's name; a function's name, from the def that holds it, or empty
    Form node;                 // a shape's, profile's or curve's tree, a run-time value's expression
    std::vector<Value> copies; // the copies of a for
    std::shared_ptr<const Closure> function;  // a function's
    std::vector<Entry> entries;  // a dictionary's keys and values, in order
    Location at;               // where the form that made it starts

    static Value Number(Type type, const double* components, Location at = {});
    static Value Scalar(Type type, double value, Location at = {});
    static Value Runtime(Type type, Form expression);
    static Value Geometry(Type type, Form tree);

    bool IsConstant() const { return !runtime && (IsNumeric(type) || type == Type::Bool); }
    // The value as output writes it: a number, a vector of floats, a bool, a string, {:key value ...}, or its
    // expression or tree.
    Form ToForm() const;
    // A dictionary's value for key, or null.
    const Value* Find(std::string_view key) const;
};

struct Value::Entry {
    std::string key;  // without the colon
    Value value;
};

}  // namespace slime
