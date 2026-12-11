#include "slime/Value.h"

namespace slime {

const char* TypeName(Type type) {
    switch (type) {
        case Type::Int: return "int";
        case Type::Float: return "float";
        case Type::Bool: return "bool";
        case Type::Vec2: return "vec2";
        case Type::Vec3: return "vec3";
        case Type::Vec4: return "vec4";
        case Type::String: return "string";
        case Type::Shape: return "shape";
        case Type::Profile: return "profile";
        case Type::Curve2: return "2D curve";
        case Type::Curve3: return "3D curve";
        case Type::Copies: return "copies";
        case Type::Function: return "function";
        case Type::Dictionary: return "dictionary";
        case Type::Slot: return "slot";
    }
    return "";
}

bool IsNumeric(Type type) { return type == Type::Int || type == Type::Float || IsVector(type); }
bool IsVector(Type type) { return type == Type::Vec2 || type == Type::Vec3 || type == Type::Vec4; }
bool IsGeometry(Type type) { return type == Type::Shape || type == Type::Profile || IsCurve(type); }
bool IsCurve(Type type) { return type == Type::Curve2 || type == Type::Curve3; }

uint32_t Components(Type type) {
    switch (type) {
        case Type::Vec2: return 2;
        case Type::Vec3: return 3;
        case Type::Vec4: return 4;
        default: return 1;
    }
}

Type VectorType(uint32_t components) {
    switch (components) {
        case 2: return Type::Vec2;
        case 3: return Type::Vec3;
        case 4: return Type::Vec4;
        default: return Type::Float;
    }
}

Value Value::Number(Type type, const double* components, Location at) {
    Value value;
    value.type = type;
    for (uint32_t i = 0; i < Components(type); ++i) value.v[i] = components[i];
    value.at = std::move(at);
    return value;
}

Value Value::Scalar(Type type, double x, Location at) { return Number(type, &x, std::move(at)); }

Value Value::Runtime(Type type, Form expression) {
    Value value;
    value.type = type;
    value.runtime = true;
    value.at = expression.at;
    value.node = std::move(expression);
    return value;
}

Value Value::Geometry(Type type, Form tree) {
    Value value;
    value.type = type;
    value.at = tree.at;
    value.node = std::move(tree);
    return value;
}

Form Value::ToForm() const {
    if (runtime || IsGeometry(type)) return node;
    switch (type) {
        case Type::String: return Form::String(text, at);
        case Type::Slot: return Form::Slot(text, at);
        case Type::Bool: return Form::Bool(v[0] != 0.0, at);
        case Type::Int: return Form::Int((int64_t)v[0], at);
        case Type::Float: return Form::Float(v[0], at);
        case Type::Vec2:
        case Type::Vec3:
        case Type::Vec4: {
            std::vector<Form> items;
            for (uint32_t i = 0; i < Components(type); ++i) items.push_back(Form::Float(v[i], at));
            return Form::Vector(std::move(items), at);
        }
        case Type::Dictionary: {
            std::vector<Form> items;
            for (const Entry& e : entries) {
                items.push_back(Form::Keyword(e.key, at));
                items.push_back(e.value.ToForm());
            }
            return Form::Map(std::move(items), at);
        }
        default: return node;
    }
}

const Value* Value::Find(std::string_view key) const {
    for (const Entry& e : entries)
        if (e.key == key) return &e.value;
    return nullptr;
}

}  // namespace slime
