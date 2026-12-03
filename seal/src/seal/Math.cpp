#include "seal/Math.h"

#include <algorithm>
#include <cmath>
#include <format>
#include <functional>
#include <map>
#include <numbers>

namespace seal {

namespace {

enum class Shape {
    Arithmetic,  // + - * /: any number, broadcast
    Compare,     // two scalars to a bool
    Logic,       // bools to a bool
    Unary,       // one number, per component
    Broadcast,   // a fixed number of numbers, per component, scalars broadcast
    Construct,   // vec2, vec3, vec4
    Component,   // x, y, z, w
    Geometric,   // length, distance, dot, cross, normalize
    Rest,        // rest
};

struct Function {
    Shape shape;
    size_t minArgs;
    size_t maxArgs;      // SIZE_MAX: no limit
    bool keepsInt;       // an int argument gives an int (abs, floor, min ...); otherwise the result is a float
    std::function<double(const double*)> apply;  // one component, from one component of each argument
};

constexpr size_t kAny = SIZE_MAX;

double Sign(double x) { return x < 0.0 ? -1.0 : (x > 0.0 ? 1.0 : 0.0); }
double Clamp(double x, double lo, double hi) { return std::min(std::max(x, lo), hi); }
double Smoothstep(double e0, double e1, double x) {
    double t = Clamp((x - e0) / (e1 - e0), 0.0, 1.0);
    return t * t * (3.0 - 2.0 * t);
}

const std::map<std::string, Function, std::less<>>& Functions() {
    static const std::map<std::string, Function, std::less<>> functions = {
        {"+", {Shape::Arithmetic, 1, kAny, true, nullptr}},
        {"-", {Shape::Arithmetic, 1, kAny, true, nullptr}},
        {"*", {Shape::Arithmetic, 1, kAny, true, nullptr}},
        {"/", {Shape::Arithmetic, 2, kAny, true, nullptr}},
        {"mod", {Shape::Broadcast, 2, 2, true, [](const double* a) { return a[0] - a[1] * std::floor(a[0] / a[1]); }}},
        {"<", {Shape::Compare, 2, 2, false, [](const double* a) { return double(a[0] < a[1]); }}},
        {"<=", {Shape::Compare, 2, 2, false, [](const double* a) { return double(a[0] <= a[1]); }}},
        {">", {Shape::Compare, 2, 2, false, [](const double* a) { return double(a[0] > a[1]); }}},
        {">=", {Shape::Compare, 2, 2, false, [](const double* a) { return double(a[0] >= a[1]); }}},
        {"=", {Shape::Compare, 2, 2, false, [](const double* a) { return double(a[0] == a[1]); }}},
        {"!=", {Shape::Compare, 2, 2, false, [](const double* a) { return double(a[0] != a[1]); }}},
        {"and", {Shape::Logic, 1, kAny, false, nullptr}},
        {"or", {Shape::Logic, 1, kAny, false, nullptr}},
        {"not", {Shape::Logic, 1, 1, false, nullptr}},
        {"abs", {Shape::Unary, 1, 1, true, [](const double* a) { return std::abs(a[0]); }}},
        {"sign", {Shape::Unary, 1, 1, true, [](const double* a) { return Sign(a[0]); }}},
        {"floor", {Shape::Unary, 1, 1, true, [](const double* a) { return std::floor(a[0]); }}},
        {"ceil", {Shape::Unary, 1, 1, true, [](const double* a) { return std::ceil(a[0]); }}},
        {"fract", {Shape::Unary, 1, 1, false, [](const double* a) { return a[0] - std::floor(a[0]); }}},
        {"saturate", {Shape::Unary, 1, 1, false, [](const double* a) { return Clamp(a[0], 0.0, 1.0); }}},
        {"sqrt", {Shape::Unary, 1, 1, false, [](const double* a) { return std::sqrt(a[0]); }}},
        {"exp", {Shape::Unary, 1, 1, false, [](const double* a) { return std::exp(a[0]); }}},
        {"log", {Shape::Unary, 1, 1, false, [](const double* a) { return std::log(a[0]); }}},
        {"sin", {Shape::Unary, 1, 1, false, [](const double* a) { return std::sin(a[0]); }}},
        {"cos", {Shape::Unary, 1, 1, false, [](const double* a) { return std::cos(a[0]); }}},
        {"tan", {Shape::Unary, 1, 1, false, [](const double* a) { return std::tan(a[0]); }}},
        {"asin", {Shape::Unary, 1, 1, false, [](const double* a) { return std::asin(a[0]); }}},
        {"acos", {Shape::Unary, 1, 1, false, [](const double* a) { return std::acos(a[0]); }}},
        {"atan", {Shape::Unary, 1, 1, false, [](const double* a) { return std::atan(a[0]); }}},
        {"radians", {Shape::Unary, 1, 1, false, [](const double* a) { return a[0] * std::numbers::pi / 180.0; }}},
        {"degrees", {Shape::Unary, 1, 1, false, [](const double* a) { return a[0] * 180.0 / std::numbers::pi; }}},
        {"min", {Shape::Broadcast, 2, kAny, true, nullptr}},
        {"max", {Shape::Broadcast, 2, kAny, true, nullptr}},
        {"pow", {Shape::Broadcast, 2, 2, false, [](const double* a) { return std::pow(a[0], a[1]); }}},
        {"atan2", {Shape::Broadcast, 2, 2, false, [](const double* a) { return std::atan2(a[0], a[1]); }}},
        {"clamp", {Shape::Broadcast, 3, 3, true, [](const double* a) { return Clamp(a[0], a[1], a[2]); }}},
        {"lerp", {Shape::Broadcast, 3, 3, false, [](const double* a) { return a[0] + (a[1] - a[0]) * a[2]; }}},
        {"step", {Shape::Broadcast, 2, 2, false, [](const double* a) { return a[1] >= a[0] ? 1.0 : 0.0; }}},
        {"smoothstep", {Shape::Broadcast, 3, 3, false, [](const double* a) { return Smoothstep(a[0], a[1], a[2]); }}},
        {"vec2", {Shape::Construct, 1, 2, false, nullptr}},
        {"vec3", {Shape::Construct, 1, 3, false, nullptr}},
        {"vec4", {Shape::Construct, 1, 4, false, nullptr}},
        {"x", {Shape::Component, 1, 1, false, nullptr}},
        {"y", {Shape::Component, 1, 1, false, nullptr}},
        {"z", {Shape::Component, 1, 1, false, nullptr}},
        {"w", {Shape::Component, 1, 1, false, nullptr}},
        {"length", {Shape::Geometric, 1, 1, false, nullptr}},
        {"distance", {Shape::Geometric, 2, 2, false, nullptr}},
        {"dot", {Shape::Geometric, 2, 2, false, nullptr}},
        {"cross", {Shape::Geometric, 2, 2, false, nullptr}},
        {"normalize", {Shape::Geometric, 1, 1, false, nullptr}},
        {"rest", {Shape::Rest, 1, 1, false, nullptr}},
    };
    return functions;
}

[[noreturn]] void Fail(ErrorKind kind, std::string message) { throw Failure{kind, std::move(message)}; }

// The expression of a run-time result: (name args...).
Value Expression(const std::string& name, const std::vector<Value>& args, Type type, const Location& at) {
    std::vector<Form> items = {Form::Symbol(name, at)};
    for (const Value& a : args) items.push_back(a.ToForm());
    return Value::Runtime(type, Form::List(std::move(items), at));
}

bool AnyRuntime(const std::vector<Value>& args) {
    return std::any_of(args.begin(), args.end(), [](const Value& a) { return a.runtime; });
}

void RequireNumbers(const std::string& name, const std::vector<Value>& args) {
    for (const Value& a : args)
        if (!IsNumeric(a.type)) Fail(ErrorKind::Type, std::format("{} takes numbers or vectors, got {}", name, TypeName(a.type)));
}

// The type numbers of these types combine to: the vector size they share, scalars broadcast; an int if all are ints
// and keepsInt.
Type BroadcastType(const std::string& name, const std::vector<Value>& args, bool keepsInt) {
    uint32_t n = 1;
    bool allInt = true;
    for (const Value& a : args) {
        uint32_t c = Components(a.type);
        if (c > 1) {
            if (n > 1 && c != n) Fail(ErrorKind::Type, std::format("{} on a vec{} and a vec{}", name, n, c));
            n = c;
        }
        if (a.type != Type::Int) allInt = false;
    }
    if (n > 1) return VectorType(n);
    return keepsInt && allInt ? Type::Int : Type::Float;
}

double Component(const Value& v, uint32_t i) { return Components(v.type) == 1 ? v.v[0] : v.v[i]; }

// The constant result of applying per component.
Value Componentwise(Type type, const std::vector<Value>& args, const std::function<double(const double*)>& apply, const Location& at) {
    double out[4] = {};
    std::vector<double> in(args.size());
    for (uint32_t i = 0; i < Components(type); ++i) {
        for (size_t j = 0; j < args.size(); ++j) in[j] = Component(args[j], i);
        out[i] = apply(in.data());
    }
    return Value::Number(type, out, at);
}

double Arithmetic(char op, double a, double b, bool integer) {
    switch (op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        default:
            if (integer) {
                if (b == 0.0) Fail(ErrorKind::Limit, "an int divided by zero");
                return std::trunc(a / b);
            }
            return a / b;
    }
}

// Folds left: a op b op c ...
Value FoldArithmetic(char op, const std::vector<Value>& args, const Location& at) {
    Type type = BroadcastType(std::string(1, op), args, true);
    bool integer = type == Type::Int;
    Value result = args[0];
    for (size_t j = 1; j < args.size(); ++j) {
        double out[4] = {};
        for (uint32_t i = 0; i < Components(type); ++i)
            out[i] = Arithmetic(op, Component(result, i), Component(args[j], i), integer);
        result = Value::Number(type, out, at);
    }
    return Value::Number(type, result.v, at);
}

Value ApplyArithmetic(const std::string& name, const std::vector<Value>& args, const Location& at) {
    RequireNumbers(name, args);
    char op = name[0];
    Type type = BroadcastType(name, args, true);
    if (args.size() == 1) {
        if (op == '-') {
            if (args[0].runtime) return Expression(name, args, type, at);
            double zero = 0.0;
            return FoldArithmetic('-', {Value::Scalar(args[0].type == Type::Int ? Type::Int : Type::Float, zero, at), args[0]}, at);
        }
        return args[0];  // (+ x), (* x)
    }
    if (!AnyRuntime(args)) return FoldArithmetic(op, args, at);
    if (op == '-' || op == '/') return Expression(name, args, type, at);
    // + and * commute: the constants fold into one, where the first of them was; an identity of the scalar kind is
    // left out, and a product with a zero is zero.
    std::vector<Value> constants;
    for (const Value& a : args)
        if (!a.runtime) constants.push_back(a);
    std::vector<Value> folded;
    bool placed = false;
    for (const Value& a : args) {
        if (a.runtime) {
            folded.push_back(a);
            continue;
        }
        if (placed) continue;
        placed = true;
        Value c = constants.size() == 1 ? constants[0] : FoldArithmetic(op, constants, at);
        bool scalar = Components(c.type) == 1;
        if (op == '*' && scalar && c.v[0] == 0.0) {
            double zero[4] = {};
            return Value::Number(type, zero, at);
        }
        if (!(scalar && c.v[0] == (op == '+' ? 0.0 : 1.0))) folded.push_back(c);
    }
    if (folded.size() == 1 && Components(folded[0].type) == Components(type)) {
        Value only = folded[0];
        if (type == Type::Float && only.type == Type::Int) only.type = Type::Float;
        return only;
    }
    return Expression(name, folded, type, at);
}

Value ApplyLogic(const std::string& name, const std::vector<Value>& args, const Location& at) {
    for (const Value& a : args)
        if (a.type != Type::Bool) Fail(ErrorKind::Type, std::format("{} takes bools, got {}", name, TypeName(a.type)));
    if (AnyRuntime(args)) return Expression(name, args, Type::Bool, at);
    bool result = name == "and";
    for (const Value& a : args) {
        bool b = a.v[0] != 0.0;
        if (name == "and") result = result && b;
        else if (name == "or") result = result || b;
        else result = !b;
    }
    return Value::Scalar(Type::Bool, result ? 1.0 : 0.0, at);
}

Value ApplyConstruct(const std::string& name, const std::vector<Value>& args, const Location& at) {
    RequireNumbers(name, args);
    uint32_t n = (uint32_t)(name[3] - '0');
    Type type = VectorType(n);
    uint32_t total = 0;
    for (const Value& a : args) total += Components(a.type);
    bool fill = args.size() == 1 && Components(args[0].type) == 1;
    if (!fill && total != n)
        Fail(ErrorKind::Argument, std::format("{} takes {} components, or one number for all of them; got {}", name, n, total));
    if (AnyRuntime(args)) return Expression(name, args, type, at);
    double out[4] = {};
    uint32_t i = 0;
    if (fill) {
        for (; i < n; ++i) out[i] = args[0].v[0];
    } else {
        for (const Value& a : args)
            for (uint32_t c = 0; c < Components(a.type); ++c) out[i++] = a.v[c];
    }
    return Value::Number(type, out, at);
}

Value ApplyComponent(const std::string& name, const std::vector<Value>& args, const Location& at) {
    const Value& v = args[0];
    uint32_t index = name == "x" ? 0 : name == "y" ? 1 : name == "z" ? 2 : 3;
    if (!IsVector(v.type)) Fail(ErrorKind::Type, std::format("({} v) takes a vector, got {}", name, TypeName(v.type)));
    if (index >= Components(v.type)) Fail(ErrorKind::Type, std::format("a {} has no {}", TypeName(v.type), name));
    if (v.runtime) return Expression(name, args, Type::Float, at);
    return Value::Scalar(Type::Float, v.v[index], at);
}

Value ApplyGeometric(const std::string& name, const std::vector<Value>& args, const Location& at) {
    for (const Value& a : args)
        if (!IsVector(a.type)) Fail(ErrorKind::Type, std::format("{} takes vectors, got {}", name, TypeName(a.type)));
    Type vector = BroadcastType(name, args, false);
    if (name == "cross" && vector != Type::Vec3) Fail(ErrorKind::Type, "cross takes two vec3");
    Type type = (name == "cross" || name == "normalize") ? vector : Type::Float;
    if (AnyRuntime(args)) return Expression(name, args, type, at);
    uint32_t n = Components(vector);
    auto dot = [n](const Value& a, const Value& b) {
        double sum = 0.0;
        for (uint32_t i = 0; i < n; ++i) sum += a.v[i] * b.v[i];
        return sum;
    };
    if (name == "length") return Value::Scalar(Type::Float, std::sqrt(dot(args[0], args[0])), at);
    if (name == "dot") return Value::Scalar(Type::Float, dot(args[0], args[1]), at);
    if (name == "distance") {
        double d[4] = {};
        for (uint32_t i = 0; i < n; ++i) d[i] = args[0].v[i] - args[1].v[i];
        Value diff = Value::Number(vector, d, at);
        return Value::Scalar(Type::Float, std::sqrt(dot(diff, diff)), at);
    }
    if (name == "cross") {
        const double* a = args[0].v;
        const double* b = args[1].v;
        double c[3] = {a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]};
        return Value::Number(Type::Vec3, c, at);
    }
    double length = std::sqrt(dot(args[0], args[0]));
    if (length == 0.0) Fail(ErrorKind::Limit, "normalize of a zero vector");
    double out[4] = {};
    for (uint32_t i = 0; i < n; ++i) out[i] = args[0].v[i] / length;
    return Value::Number(vector, out, at);
}

Value ApplyMinMax(const std::string& name, const std::vector<Value>& args, const Location& at) {
    Type type = BroadcastType(name, args, true);
    if (AnyRuntime(args)) return Expression(name, args, type, at);
    bool isMin = name == "min";
    return Componentwise(type, args,
                         [&](const double* a) {
                             double r = a[0];
                             for (size_t j = 1; j < args.size(); ++j) r = isMin ? std::min(r, a[j]) : std::max(r, a[j]);
                             return r;
                         },
                         at);
}

}  // namespace

bool IsMathFunction(std::string_view name) { return Functions().contains(name); }

const std::vector<std::string>& MathFunctionNames() {
    static const std::vector<std::string> names = [] {
        std::vector<std::string> all;
        for (const auto& [name, f] : Functions()) all.push_back(name);
        return all;
    }();
    return names;
}

const std::vector<MathGroup>& MathGroups() {
    static const std::vector<MathGroup> groups = {
        {"Arithmetic", {"+", "-", "*", "/", "mod"}, "`+ - * /` take any number of arguments, left to right; `(- x)` negates"},
        {"Comparison", {"<", "<=", ">", ">=", "=", "!="}, "two numbers, to a bool"},
        {"Logic", {"and", "or", "not"}, "bools"},
        {"Basic", {"abs", "sign", "min", "max", "clamp", "saturate", "floor", "ceil", "fract"}, "`min` and `max` take two or more"},
        {"Powers", {"sqrt", "pow", "exp", "log"}, ""},
        {"Trigonometry", {"sin", "cos", "tan", "asin", "acos", "atan", "atan2", "radians", "degrees"},
         "in radians, except `radians` takes degrees; `pi` is a constant"},
        {"Interpolation", {"lerp", "step", "smoothstep"}, ""},
        {"Vectors", {"vec2", "vec3", "vec4", "x", "y", "z", "w", "length", "distance", "dot", "cross", "normalize"},
         "`(vec3 x y z)` from numbers or shorter vectors, `(vec3 a)` fills every component; `(y v)` reads a component"},
        {"Bones", {"rest"}, "`(rest b)`: where bone `b`'s joint is at rest, a vec3"},
    };
    return groups;
}

Value ApplyMath(const std::string& name, const std::vector<Value>& args, const Location& at) {
    const Function& f = Functions().find(name)->second;
    if (args.size() < f.minArgs || args.size() > f.maxArgs) {
        std::string expected = f.minArgs == f.maxArgs   ? std::format("{}", f.minArgs)
                               : f.maxArgs == kAny      ? std::format("at least {}", f.minArgs)
                                                        : std::format("{} to {}", f.minArgs, f.maxArgs);
        Fail(ErrorKind::Argument, std::format("{} takes {} arguments, got {}", name, expected, args.size()));
    }
    switch (f.shape) {
        case Shape::Arithmetic: return ApplyArithmetic(name, args, at);
        case Shape::Logic: return ApplyLogic(name, args, at);
        case Shape::Construct: return ApplyConstruct(name, args, at);
        case Shape::Component: return ApplyComponent(name, args, at);
        case Shape::Geometric: return ApplyGeometric(name, args, at);
        case Shape::Rest:
            if (args[0].type != Type::Bone) Fail(ErrorKind::Type, std::format("rest takes a bone, got {}", TypeName(args[0].type)));
            return Expression(name, args, Type::Vec3, at);
        case Shape::Compare:
            for (const Value& a : args)
                if (a.type != Type::Int && a.type != Type::Float)
                    Fail(ErrorKind::Type, std::format("{} compares numbers, got {}", name, TypeName(a.type)));
            if (AnyRuntime(args)) return Expression(name, args, Type::Bool, at);
            return Value::Scalar(Type::Bool, f.apply(std::vector<double>{args[0].v[0], args[1].v[0]}.data()), at);
        case Shape::Unary:
        case Shape::Broadcast: {
            RequireNumbers(name, args);
            if (name == "min" || name == "max") return ApplyMinMax(name, args, at);
            Type type = BroadcastType(name, args, f.keepsInt);
            if (AnyRuntime(args)) return Expression(name, args, type, at);
            if (name == "mod" && type == Type::Int && args[1].v[0] == 0.0) Fail(ErrorKind::Limit, "an int mod zero");
            return Componentwise(type, args, f.apply, at);
        }
    }
    return {};
}

}  // namespace seal
