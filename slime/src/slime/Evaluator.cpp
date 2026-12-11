#include "slime/Evaluator.h"

#include "slime/Builtins.h"
#include "slime/Error.h"
#include "slime/Math.h"
#include "slime/Printer.h"
#include "slime/Reader.h"
#include "slime/Value.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <filesystem>
#include <format>
#include <fstream>
#include <functional>
#include <iterator>
#include <limits>
#include <map>
#include <numbers>
#include <optional>

namespace slime {

std::string ReadFile(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw Error(ErrorKind::File, {path}, "cannot read the file");
    return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

namespace {

struct Param {
    std::string name;
    std::optional<Form> defaultValue;
    Location at;
};

// A def, evaluated the first time it is used, in no scope but the file's; or a defn, a function from the start.
struct ValueDef {
    Form form;
    Location at;
    std::optional<Value> value;
    bool evaluating = false;
};

// The names a form sees: let and for bindings and a function's parameters, innermost first. A function's scope does
// not see its caller's, only the names around the fn that made it.
struct Scope {
    std::map<std::string, Value, std::less<>> names;
    const Scope* parent = nullptr;

    const Value* Find(std::string_view name) const {
        for (const Scope* s = this; s; s = s->parent) {
            auto it = s->names.find(name);
            if (it != s->names.end()) return &it->second;
        }
        return nullptr;
    }
};

}  // namespace

// What fn and defn make: parameters, each with its default (but a main shape's bones), a body, and the names that were
// in scope where it was made, which its body sees.
struct Closure {
    std::string name;  // a defn's, or empty for a fn
    std::vector<Param> params;
    std::vector<Form> body;
    Scope closure;
    Location at;
};

namespace {

bool IsNodeName(std::string_view name) { return !FindNodes(name).empty(); }
bool IsSpecialForm(std::string_view name) {
    return name == "def" || name == "defn" || name == "fn" || name == "let" || name == "for" || name == "if" ||
           name == "pick" || name == "range" || name == "->" || name == "->>" || name == "get" || name == "merge";
}

// --- Built-in curves at a point: their segments, with constant points, in 3D

struct CurveSegment {
    enum class Kind { Line, Quadratic, Arc } kind = Kind::Line;
    double a[3] = {}, control[3] = {}, b[3] = {};  // an arc's center in a
    double r = 0.0, from = 0.0, to = 0.0;           // an arc's radius, and where it starts and ends in degrees from +X

    void Point(double t, double out[3]) const {
        if (kind == Kind::Arc) {
            double angle = (from + (to - from) * t) * std::numbers::pi / 180.0;
            out[0] = a[0] + r * std::cos(angle);
            out[1] = a[1] + r * std::sin(angle);
            out[2] = a[2];
            return;
        }
        for (int k = 0; k < 3; ++k)
            out[k] = kind == Kind::Line ? a[k] + (b[k] - a[k]) * t
                                        : (1 - t) * (1 - t) * a[k] + 2 * (1 - t) * t * control[k] + t * t * b[k];
    }
    void Start(double out[3]) const { Point(0.0, out); }
    void End(double out[3]) const { Point(1.0, out); }
};

size_t EditDistance(std::string_view a, std::string_view b) {
    std::vector<size_t> row(b.size() + 1);
    for (size_t j = 0; j <= b.size(); ++j) row[j] = j;
    for (size_t i = 1; i <= a.size(); ++i) {
        size_t diagonal = row[0];
        row[0] = i;
        for (size_t j = 1; j <= b.size(); ++j) {
            size_t above = row[j];
            row[j] = std::min({row[j] + 1, row[j - 1] + 1, diagonal + (a[i - 1] == b[j - 1] ? 0 : 1)});
            diagonal = above;
        }
    }
    return row[b.size()];
}

}  // namespace

std::string MainName(const std::string& path) {
    std::string stem = std::filesystem::path(path).stem().string();
    std::replace(stem.begin(), stem.end(), '_', '-');
    return stem;
}

namespace {

class Evaluator {
public:
    explicit Evaluator(const FileReader& read) : m_read(read) {}

    std::vector<Warning>* warnings = nullptr;  // where the warnings go, when anywhere

    // The output of the file at path: its main shape's, or with material its main material's.
    Form Run(const std::string& path, bool material) {
        const char* what = material ? "material" : "shape";
        for (const Form& form : Read(m_read(path), path)) Define(form);
        std::string name = MainName(path);
        auto main = m_values.find(name);
        if (main == m_values.end())
            throw Error(ErrorKind::Name, {path}, std::format("the file has no main {}: a defn named {}", what, name));
        Value v = DefValue(main->second, Form::Symbol(name, main->second.at));
        if (v.type != Type::Function)
            throw Error(ErrorKind::Definition, main->second.at,
                        std::format("the main {} {} is a {}, not a function: (defn {} [params] ...)", what, name, TypeName(v.type), name));
        return material ? EvaluateMaterial(*v.function, name) : EvaluateMain(*v.function, name);
    }

private:
    const FileReader& m_read;
    std::map<std::string, ValueDef, std::less<>> m_values;
    std::map<std::string, Location, std::less<>> m_defined;  // every top-level name, where it is defined
    std::vector<std::string> m_calls;  // the named functions being evaluated, outermost first: errors say which
    std::vector<const Closure*> m_active;  // every function being applied, to find one that calls itself

    // --- Errors

    void Warn(const Form& form, const std::string& message, const std::string& shape) const {
        if (warnings) warnings->push_back({form.at, message, shape, PrintShort(form)});
    }

    // --- Warnings: what compiles but may not do what it seems to.

    // Where a constant shape is and how far it reaches from there along each axis: a primitive of constant sizes,
    // perhaps painted and moved by a constant translate. round: whether its cross section across Y is a circle of
    // radius half[0]. False when it is not known.
    static bool Reach(const Form& node, double center[3], double half[3], bool* round = nullptr) {
        const std::string& h = node.Head();
        auto number = [&](size_t i, double& x) {
            if (i >= node.items.size() || !node.items[i].IsNumber()) return false;
            x = node.items[i].number;
            return true;
        };
        auto vector3 = [&](size_t i, double v[3]) {
            if (i >= node.items.size() || !node.items[i].IsVector() || node.items[i].items.size() != 3) return false;
            for (int k = 0; k < 3; ++k) {
                if (!node.items[i].items[k].IsNumber()) return false;
                v[k] = node.items[i].items[k].number;
            }
            return true;
        };
        if (h == "materialize" && node.items.size() == 3) return Reach(node.items[2], center, half, round);
        if (h == "paint" && node.items.size() == 4) return Reach(node.items[3], center, half, round);
        if (h == "translate" && node.items.size() == 3) {
            double offset[3];
            if (!vector3(1, offset) || !Reach(node.items[2], center, half, round)) return false;
            for (int k = 0; k < 3; ++k) center[k] += offset[k];
            return true;
        }
        center[0] = center[1] = center[2] = 0.0;
        if (round) *round = h == "sphere" || h == "cylinder" || h == "capsule" || h == "torus" || h == "cone";
        double a = 0, b = 0, c = 0;
        if (h == "sphere" && number(1, a)) {
            half[0] = half[1] = half[2] = a;
            return true;
        }
        if ((h == "box" || h == "ellipsoid") && vector3(1, half)) {
            if (h == "box")
                for (int k = 0; k < 3; ++k) half[k] *= 0.5;
            return true;
        }
        if ((h == "cylinder" || h == "capsule") && number(1, a) && number(2, b)) {
            half[0] = half[2] = a;
            half[1] = b * 0.5;
            return true;
        }
        if (h == "torus" && number(1, a) && number(2, b)) {
            half[0] = half[2] = a + b * 0.5;
            half[1] = b * 0.5;
            return true;
        }
        if (h == "cone" && number(1, a) && number(2, b) && number(3, c)) {
            half[0] = half[2] = std::max(a, b);
            half[1] = c * 0.5;
            return true;
        }
        return false;
    }

    // Copies that fold space and reach out of their own region, which cuts them: a repeat's cell, a repeat-polar's
    // wedge.
    void CheckFolds(const Form& node) const {
        const std::string& h = node.Head();
        const std::string shape = m_calls.empty() ? std::string() : m_calls.back();
        double center[3], half[3];
        if (!Reach(node.items.back(), center, half)) return;
        const char* axes[3] = {"X", "Y", "Z"};
        if (h == "repeat" && node.items[1].IsVector() && node.items[2].IsVector()) {
            for (int k = 0; k < 3; ++k) {
                double spacing = node.items[1].items[k].number, count = node.items[2].items[k].number;
                double reach = std::abs(center[k]) + half[k];
                if (count > 1.0 && spacing > 0.0 && reach > spacing * 0.5 + 1e-9)
                    Warn(node,
                         std::format("a copy reaches {} along {} from its cell's middle, past half the spacing, {}: it is "
                                     "cut where it crosses into the next cell",
                                     PrintNumber(reach), axes[k], PrintNumber(spacing * 0.5)),
                         shape);
            }
        }
        if (h == "repeat-polar" && node.items[1].IsNumber()) {
            bool mirrored = false;
            for (size_t i = 2; i + 1 < node.items.size(); ++i)
                if (node.items[i].IsKeyword() && node.items[i].text == "mirror") mirrored = node.items[i + 1].number != 0.0;
            bool round = false;
            Reach(node.items.back(), center, half, &round);
            // Each edge of the wedge, a line through the axis in XZ, by its normal pointing out of the wedge: the copy
            // crosses it when its box, or its circle, reaches past it. Mirrored, the wedge is half as wide, from +X.
            double edge = std::numbers::pi / node.items[1].number;
            std::vector<std::pair<double, double>> normals = {{-std::sin(edge), std::cos(edge)}};
            normals.push_back(mirrored ? std::pair{0.0, -1.0} : std::pair{-std::sin(edge), -std::cos(edge)});
            double over = 0.0;
            for (auto [nx, nz] : normals) {
                double reach = round ? half[0] : std::abs(nx) * half[0] + std::abs(nz) * half[2];
                over = std::max(over, center[0] * nx + center[2] * nz + reach);
            }
            if (over > 1e-9)
                Warn(node,
                     std::format("a copy reaches {} past the edge of its wedge: it is cut where it crosses into the next "
                                 "copy's",
                                 PrintNumber(over)),
                     shape);
        }
    }

    [[noreturn]] void Throw(ErrorKind kind, const Form& form, const std::string& message) const {
        throw Error(kind, form.at, message, m_calls.empty() ? std::string() : m_calls.back(), PrintShort(form));
    }

    std::string Suggest(std::string_view name, const Scope& scope) const {
        std::vector<std::string_view> candidates;
        for (const Scope* s = &scope; s; s = s->parent)
            for (const auto& [n, v] : s->names) candidates.push_back(n);
        for (const auto& [n, at] : m_defined) candidates.push_back(n);
        for (const NodeSpec& n : Nodes()) candidates.push_back(n.name);
        for (const std::string& n : MathFunctionNames()) candidates.push_back(n);
        std::string_view best;
        size_t bestDistance = 3;
        for (std::string_view c : candidates) {
            size_t d = EditDistance(name, c);
            if (d < bestDistance && d < c.size()) {
                bestDistance = d;
                best = c;
            }
        }
        return best.empty() ? std::string() : std::format(", did you mean `{}`?", best);
    }

    // --- Definitions

    void Name(const Form& nameForm, const Form& form) {
        if (!nameForm.IsSymbol()) Throw(ErrorKind::Argument, form, "a definition's name must be a name");
        const std::string& name = nameForm.text;
        if (IsNodeName(name) || IsMathFunction(name) || IsSpecialForm(name) || name == "pi")
            Throw(ErrorKind::Name, form, std::format("`{}` is a built-in", name));
        auto [it, added] = m_defined.emplace(name, form.at);
        if (!added)
            Throw(ErrorKind::Name, form, std::format("`{}` is defined twice, first at {}:{}", name, it->second.file, it->second.line));
    }

    std::vector<Param> Params(const Form& vector, const Form& form) {
        if (!vector.IsVector()) Throw(ErrorKind::Argument, form, "the parameters go in a vector after the name: [a (b 0.5)]");
        std::vector<Param> params;
        for (const Form& p : vector.items) {
            Param param;
            param.at = p.at;
            if (p.IsSymbol()) {
                param.name = p.text;
            } else if (p.IsList() && p.items.size() == 2 && p.items[0].IsSymbol()) {
                param.name = p.items[0].text;
                param.defaultValue = p.items[1];
            } else {
                Throw(ErrorKind::Argument, p, "a parameter is a name, or a name and its default: (radius 0.05)");
            }
            for (const Param& other : params)
                if (other.name == param.name) Throw(ErrorKind::Name, p, std::format("parameter `{}` is listed twice", param.name));
            params.push_back(std::move(param));
        }
        return params;
    }

    void Define(const Form& form) {
        const std::string& head = form.Head();
        if (head == "def") {
            if (form.items.size() != 3) Throw(ErrorKind::Argument, form, "def takes a name and a value: (def name value)");
            Name(form.items[1], form);
            m_values[form.items[1].text] = ValueDef{form.items[2], form.at};
            return;
        }
        if (head == "defn") {
            if (form.items.size() < 4) Throw(ErrorKind::Argument, form, "defn takes a name, a parameter vector and a body");
            Name(form.items[1], form);
            ValueDef def{form, form.at};
            Scope none;
            def.value = MakeFunction(form.items[1].text, form, 2, none);
            m_values[form.items[1].text] = std::move(def);
            return;
        }
        Throw(ErrorKind::Argument, form, "only def and defn go at the top level of a file");
    }

    // A function from form's parameter vector at items[first] and the body after it, with the names of scope. A string
    // first, with a body after it, is the documentation.
    Value MakeFunction(const std::string& name, const Form& form, size_t first, const Scope& scope) {
        auto function = std::make_shared<Closure>();
        function->name = name;
        function->at = form.at;
        function->params = Params(form.items[first], form);
        size_t body = first + 1;
        if (form.items[body].kind == FormKind::String && form.items.size() > body + 1) ++body;
        function->body.assign(form.items.begin() + (ptrdiff_t)body, form.items.end());
        // The names around it, the innermost of each kept: what they are now is what the body sees.
        for (const Scope* s = &scope; s; s = s->parent)
            for (const auto& [n, v] : s->names) function->closure.names.try_emplace(n, v);
        Value v;
        v.type = Type::Function;
        v.at = form.at;
        v.function = std::move(function);
        return v;
    }

    // --- The main shape

    // The main function's parameters, each a run-time value in scope, and as output lists them: (params (name default)
    // ...). what is "shape" or "material".
    Form MainParams(const Closure& main, Scope& scope, const char* what) {
        std::vector<Form> params = {Form::Symbol("params", main.at)};
        for (const Param& p : main.params) {
            if (!p.defaultValue)
                Throw(ErrorKind::Definition, Form::Symbol(p.name, p.at),
                      std::format("the main {1}'s parameter `{0}` has no default: each object may leave it out, so it takes "
                                  "one, ({0} 0.5)",
                                  p.name, what));
            Scope empty;
            Value v = Single(Evaluate(*p.defaultValue, empty), *p.defaultValue);
            if (!v.IsConstant())
                Throw(ErrorKind::Type, *p.defaultValue,
                      std::format("a main {}'s parameter takes a number, vector or bool as its default, got {}", what, TypeName(v.type)));
            scope.names[p.name] = Value::Runtime(v.type, Form::Symbol(p.name, p.at));
            params.push_back(Form::List({Form::Symbol(p.name, p.at), v.ToForm()}, p.at));
        }
        return Form::List(std::move(params), main.at);
    }

    Form EvaluateMain(const Closure& main, const std::string& name) {
        m_calls.push_back(name);
        Scope scope;
        scope.parent = &main.closure;
        Form params = MainParams(main, scope, "shape");

        Form mainForm = Form::List({Form::Symbol("defn", main.at), Form::Symbol(name, main.at)}, main.at);
        Value body = Body(main.body, scope, mainForm);
        if (const Form* surface = FindSurface(body.node)) NotOnSurface(*surface, "a shape");
        if (body.type == Type::Profile) Throw(ErrorKind::Type, mainForm, "the main shape is a profile: make it 3D with extrude or revolve");
        if (body.type != Type::Shape)
            Throw(ErrorKind::Type, mainForm, std::format("the main shape is a {}: make a shape of it, with wire or sweep", TypeName(body.type)));

        std::vector<Form> output = {Form::Symbol("shape", main.at), Form::String(name, main.at), std::move(params), body.node};
        m_calls.pop_back();
        return Form::List(std::move(output), main.at);
    }

    // A material file's main function: (material "name" (params ...) {:key value ...}), every key a material knows, as
    // MaterialFrom writes it.
    Form EvaluateMaterial(const Closure& main, const std::string& name) {
        m_calls.push_back(name);
        Scope scope;
        scope.parent = &main.closure;
        Form params = MainParams(main, scope, "material");
        Form mainForm = Form::List({Form::Symbol("defn", main.at), Form::Symbol(name, main.at)}, main.at);
        if (main.body.size() != 1)
            Throw(ErrorKind::Argument, mainForm, "the main material's body is one form, which gives its dictionary: (defn oak [] {:color [0.5 0.3 0.1]})");
        Value body = Single(Evaluate(main.body[0], scope), main.body[0]);
        if (body.type != Type::Dictionary)
            Throw(ErrorKind::Type, mainForm,
                  std::format("the main material gives a dictionary, {{:color [0.8 0.2 0.1] :roughness 0.4}}, got {}", TypeName(body.type)));
        Value material = MaterialFrom(body, mainForm);
        m_calls.pop_back();
        return Form::List({Form::Symbol("material", main.at), Form::String(name, main.at), std::move(params), material.ToForm()}, main.at);
    }

    // --- Evaluation

    // A single value: the copies of a for as their union.
    Value Single(Value v, const Form& form) {
        if (v.type != Type::Copies) return v;
        if (v.copies.empty()) Throw(ErrorKind::Argument, form, "a for with no copies where a shape goes");
        return Union(v.copies, form);
    }

    // Functions among shapes, profiles or curves: a function of t is sampled among curves or where kind says one goes;
    // anywhere else a function is an error.
    void Resolve(std::vector<Value>& values, const Form& form, std::optional<Type> kind = std::nullopt) {
        if (!kind) {
            kind = Type::Shape;
            for (const Value& v : values)
                if (IsGeometry(v.type)) {
                    kind = v.type;
                    break;
                }
        }
        for (Value& v : values)
            if (v.type == Type::Function) v = FromFunction(v, *kind, kDefaultSegments, form);
    }

    // The union of shapes or profiles, all of one kind; one is itself.
    Value Union(std::vector<Value> values, const Form& form) {
        if (values.empty()) Throw(ErrorKind::Argument, form, "no shapes");
        for (const Value& v : values)
            if (!IsGeometry(v.type) && v.type != Type::Function)
                Throw(ErrorKind::Type, form, std::format("a list of shapes holds a {}", TypeName(v.type)));
        Resolve(values, form);
        Type type = values[0].type;
        for (const Value& v : values)
            if (v.type != type) Throw(ErrorKind::Type, form, "shapes, profiles and curves mixed");
        if (values.size() == 1) return values[0];
        if (IsCurve(type)) Throw(ErrorKind::Type, form, "curves have no inside, so several make no union: join them with join");
        std::vector<Form> items = {Form::Symbol("union", form.at)};
        for (const Value& v : values) items.push_back(v.node);
        return Value::Geometry(type, Form::List(std::move(items), form.at));
    }

    // Shapes, with the copies of a for spread among them.
    void Spread(Value v, std::vector<Value>& out) const {
        if (v.type == Type::Copies) {
            for (Value& c : v.copies) out.push_back(std::move(c));
        } else {
            out.push_back(std::move(v));
        }
    }

    // A function's or let's body of several forms: their union.
    Value Body(const std::vector<Form>& forms, const Scope& scope, const Form& form) {
        std::vector<Value> values;
        for (const Form& f : forms) {
            Value v = Evaluate(f, scope);
            if (!IsGeometry(v.type) && v.type != Type::Copies && v.type != Type::Function)
                Throw(ErrorKind::Type, f, std::format("a body holds shapes, got {}", TypeName(v.type)));
            Spread(std::move(v), values);
        }
        return Union(values, form);
    }

    Value Evaluate(const Form& form, const Scope& scope) {
        switch (form.kind) {
            case FormKind::Int: return Value::Scalar(Type::Int, form.number, form.at);
            case FormKind::Float: return Value::Scalar(Type::Float, form.number, form.at);
            case FormKind::Bool: return Value::Scalar(Type::Bool, form.number, form.at);
            case FormKind::String: {
                Value v;
                v.type = Type::String;
                v.text = form.text;
                v.at = form.at;
                return v;
            }
            case FormKind::Keyword:
                Throw(ErrorKind::Argument, form, std::format("a keyword where a value goes: :{} names an optional argument", form.text));
            case FormKind::Slot: return SlotValue(form);
            case FormKind::Symbol: return Lookup(form, scope);
            case FormKind::Vector: return VectorLiteral(form, scope);
            case FormKind::Map: return Dictionary(form, scope);
            case FormKind::List: return Call(form, scope);
        }
        return {};
    }

    Value Lookup(const Form& form, const Scope& scope) {
        if (const Value* v = scope.Find(form.text)) return *v;
        auto def = m_values.find(form.text);
        if (def != m_values.end()) return DefValue(def->second, form);
        if (form.text == "pi") return Value::Scalar(Type::Float, std::numbers::pi, form.at);
        if (IsNodeName(form.text) || IsMathFunction(form.text) || IsSurfaceFunction(form.text))
            Throw(ErrorKind::Type, form, std::format("`{}` is called, not used as a value: ({} ...)", form.text, form.text));
        Throw(ErrorKind::Name, form, std::format("unknown `{}`{}", form.text, Suggest(form.text, scope)));
    }

    Value DefValue(ValueDef& def, const Form& use) {
        if (def.value) return *def.value;
        Value v = Single(Unscoped(def, use), def.form);
        // A function is named after the def that holds it, and so is a material: (def moss {...}) paints "moss".
        if (v.type == Type::Function && v.text.empty() && v.function->name.empty()) v.text = use.text;
        if (v.type == Type::Dictionary && v.text.empty()) v.text = use.text;
        def.value = v;
        return v;
    }

    // A def's value: evaluated in no function and no scope but the file's.
    Value Unscoped(ValueDef& def, const Form& use) {
        if (def.evaluating) Throw(ErrorKind::Definition, use, std::format("`{}` refers to itself", use.text));
        def.evaluating = true;
        std::vector<std::string> calls;
        std::swap(calls, m_calls);
        Scope empty;
        Value v = Evaluate(def.form, empty);
        std::swap(calls, m_calls);
        def.evaluating = false;
        return v;
    }

    Value VectorLiteral(const Form& form, const Scope& scope) {
        if (form.items.size() < 2 || form.items.size() > 4)
            Throw(ErrorKind::Type, form, std::format("a vector holds 2 to 4 numbers, got {}", form.items.size()));
        std::vector<Value> items;
        for (const Form& f : form.items) {
            Value v = Evaluate(f, scope);
            if (v.type != Type::Int && v.type != Type::Float)
                Throw(ErrorKind::Type, f, std::format("a vector holds numbers, got {}", TypeName(v.type)));
            items.push_back(v);
        }
        return Math(std::format("vec{}", items.size()), items, form);
    }

    Value Math(const std::string& name, const std::vector<Value>& args, const Form& form) const {
        try {
            return ApplyMath(name, args, form.at);
        } catch (const Failure& failure) {
            Throw(failure.kind, form, failure.message);
        }
    }

    Value Call(const Form& form, const Scope& scope) {
        if (form.items.empty()) Throw(ErrorKind::Argument, form, "an empty list");
        const Form& headForm = form.items[0];
        // A call of what a form gives: a function made right there, ((fn [...] ...) :a 1), or a curve, ((arc-curve) 0.5).
        if (!headForm.IsSymbol()) return CallValue(Single(Evaluate(headForm, scope), headForm), form, scope);
        const std::string& head = headForm.text;
        if (head == "defn" || head == "def")
            Throw(ErrorKind::Argument, form, std::format("{} goes only at the top level of a file", head));
        if (head == "fn") {
            if (form.items.size() < 3) Throw(ErrorKind::Argument, form, "fn takes a parameter vector and a body: (fn [(r 1.0)] ...)");
            return MakeFunction("", form, 1, scope);
        }
        if (head == "let") return Let(form, scope);
        if (head == "for") return For(form, scope);
        if (head == "if") return If(form, scope);
        if (head == "pick") return Pick(form, scope);
        if (head == "->" || head == "->>") return Evaluate(Thread(form), scope);
        if (head == "range") Throw(ErrorKind::Argument, form, "range goes only in a for: (for [i (range 3)] ...)");
        if (head == "get") return Get(form, scope);
        if (head == "merge") return Merge(form, scope);
        if (IsMathFunction(head)) {
            std::vector<Value> args;
            for (size_t i = 1; i < form.items.size(); ++i) {
                if (form.items[i].IsKeyword()) Throw(ErrorKind::Argument, form, std::format("{} takes no keywords", head));
                args.push_back(Single(Evaluate(form.items[i], scope), form.items[i]));
            }
            return Math(head, args, form);
        }
        if (IsNodeName(head)) return Node(form, scope);
        if (scope.Find(head) || m_values.contains(head)) return CallValue(Lookup(headForm, scope), form, scope);
        // After the file's own names: a parameter may be called height, and a helper edge.
        if (IsSurfaceFunction(head)) return SurfaceFunction(form, scope);
        Throw(ErrorKind::Name, headForm, std::format("unknown `{}`{}", head, Suggest(head, scope)));
    }

    // A call of a value: a function applied, or a built-in curve at a t. A shape or a profile is not a function.
    Value CallValue(const Value& called, const Form& form, const Scope& scope) {
        if (called.type == Type::Function) return Apply(*called.function, form, scope);
        std::string name = PrintShort(form.items[0]);
        if (!IsCurve(called.type))
            Throw(ErrorKind::Type, form,
                  std::format("`{}` is a {}, not a function: a call starts with one{}", name, TypeName(called.type),
                              IsGeometry(called.type) ? "; shapes together are (union a b)" : ""));
        if (form.items.size() != 2 || form.items[1].IsKeyword())
            Throw(ErrorKind::Argument, form, std::format("`{}` is a curve, a function of t from 0 to 1: ({} t) takes the one t", name, name));
        return CurveAt(called, Single(Evaluate(form.items[1], scope), form.items[1]), form);
    }

    // A built-in curve's point at a constant t.
    Value CurveAt(const Value& curve, const Value& t, const Form& form) {
        if (t.type != Type::Float && t.type != Type::Int)
            Throw(ErrorKind::Type, form, std::format("a curve is a function of a float, t from 0 to 1, got {}", TypeName(t.type)));
        if (t.runtime)
            Throw(ErrorKind::Constant, form,
                  "a built-in's curve is called at a constant t: for a t known as the shape runs, write the curve as a function");
        return CurvePoint(curve.node, t.v[0], form);
    }

    Value Let(const Form& form, const Scope& scope) {
        if (form.items.size() < 3 || !form.items[1].IsVector() || form.items[1].items.size() % 2 != 0)
            Throw(ErrorKind::Argument, form, "let takes a vector of names and values, then a body: (let [a 1 b 2] ...)");
        Scope inner;
        inner.parent = &scope;
        const std::vector<Form>& bindings = form.items[1].items;
        for (size_t i = 0; i < bindings.size(); i += 2) {
            if (!bindings[i].IsSymbol()) Throw(ErrorKind::Argument, bindings[i], "let binds names");
            inner.names[bindings[i].text] = Single(Evaluate(bindings[i + 1], inner), bindings[i + 1]);
        }
        if (form.items.size() == 3) return Evaluate(form.items[2], inner);
        return Body({form.items.begin() + 2, form.items.end()}, inner, form);
    }

    int64_t ConstantInt(const Form& f, const Scope& scope, const char* what) {
        Value v = Evaluate(f, scope);
        if (v.runtime) Throw(ErrorKind::Constant, f, std::format("{} must be constant", what));
        if (v.type != Type::Int) Throw(ErrorKind::Type, f, std::format("{} takes ints, got {}", what, TypeName(v.type)));
        return (int64_t)v.v[0];
    }

    // The values a for runs over: a range of ints, or the elements of a constant vector: numbers, or vectors for a list
    // of points.
    std::vector<Value> Range(const Form& f, const Scope& scope) {
        std::vector<Value> values;
        if (f.Head() == "range") {
            size_t n = f.items.size() - 1;
            if (n < 1 || n > 3) Throw(ErrorKind::Argument, f, "range takes 1 to 3 ints: (range to), (range from to), (range from to step)");
            int64_t from = 0, to = 0, step = 1;
            if (n == 1) {
                to = ConstantInt(f.items[1], scope, "range");
            } else {
                from = ConstantInt(f.items[1], scope, "range");
                to = ConstantInt(f.items[2], scope, "range");
                if (n == 3) step = ConstantInt(f.items[3], scope, "range");
            }
            if (step == 0) Throw(ErrorKind::Limit, f, "range's step must not be 0");
            for (int64_t i = from; step > 0 ? i < to : i > to; i += step) values.push_back(Value::Scalar(Type::Int, (double)i, f.at));
            return values;
        }
        if (f.IsVector()) {
            for (const Form& item : f.items) {
                Value v = Evaluate(item, scope);
                if (v.runtime) Throw(ErrorKind::Constant, item, "a for's values must be constant");
                if (v.type != Type::Int && v.type != Type::Float && !IsVector(v.type))
                    Throw(ErrorKind::Type, item, std::format("a for runs over numbers or vectors, got {}", TypeName(v.type)));
                values.push_back(v);
            }
            return values;
        }
        Value v = Evaluate(f, scope);
        if (v.runtime) Throw(ErrorKind::Constant, f, "a for's values must be constant");
        if (!IsVector(v.type)) Throw(ErrorKind::Type, f, std::format("a for runs over a range or a vector, got {}", TypeName(v.type)));
        for (uint32_t i = 0; i < Components(v.type); ++i) values.push_back(Value::Scalar(Type::Float, v.v[i], f.at));
        return values;
    }

    Value For(const Form& form, const Scope& scope) {
        if (form.items.size() < 3 || !form.items[1].IsVector() || form.items[1].items.size() != 2 || !form.items[1].items[0].IsSymbol())
            Throw(ErrorKind::Argument, form, "for takes a name and its values, then a body: (for [i (range 3)] ...)");
        const std::string& name = form.items[1].items[0].text;
        Value copies;
        copies.type = Type::Copies;
        copies.at = form.at;
        for (const Value& i : Range(form.items[1].items[1], scope)) {
            Scope inner;
            inner.parent = &scope;
            inner.names[name] = i;
            copies.copies.push_back(Body({form.items.begin() + 2, form.items.end()}, inner, form));
        }
        return copies;
    }

    Value If(const Form& form, const Scope& scope) {
        if (form.items.size() != 4) Throw(ErrorKind::Argument, form, "if takes a condition, then and else: (if c a b)");
        Value condition = Evaluate(form.items[1], scope);
        if (condition.type != Type::Bool)
            Throw(ErrorKind::Type, form.items[1], std::format("if's condition is a bool, got {}", TypeName(condition.type)));
        if (!condition.runtime) return Evaluate(form.items[condition.v[0] != 0.0 ? 2 : 3], scope);
        Value a = Single(Evaluate(form.items[2], scope), form.items[2]);
        Value b = Single(Evaluate(form.items[3], scope), form.items[3]);
        if (IsGeometry(a.type) && ReadsSurface(condition.node)) NotOnSurface(form.items[1], "if picking between shapes");
        // A function beside a built-in curve is one too.
        if (a.type == Type::Function && b.type == Type::Function)
            Throw(ErrorKind::Type, form, "a run-time if picks between shapes, profiles or curves, not functions");
        if (a.type == Type::Function && IsGeometry(b.type)) a = FromFunction(a, b.type, kDefaultSegments, form);
        if (b.type == Type::Function && IsGeometry(a.type)) b = FromFunction(b, a.type, kDefaultSegments, form);
        Type type = a.type;
        bool numbers = (a.type == Type::Int || a.type == Type::Float) && (b.type == Type::Int || b.type == Type::Float);
        if (numbers) type = a.type == Type::Int && b.type == Type::Int ? Type::Int : Type::Float;
        else if (a.type != b.type)
            Throw(ErrorKind::Type, form, std::format("if's branches are a {} and a {}", TypeName(a.type), TypeName(b.type)));
        if (type == Type::String || type == Type::Function || type == Type::Dictionary)
            Throw(ErrorKind::Type, form, "a run-time if picks numbers, vectors, bools or shapes");
        Form node = Form::List({Form::Symbol("if", form.at), condition.ToForm(), a.ToForm(), b.ToForm()}, form.at);
        return IsGeometry(type) ? Value::Geometry(type, std::move(node)) : Value::Runtime(type, std::move(node));
    }

    // (pick i a b ...): the item at a constant index, counting from 0; only that one is evaluated.
    Value Pick(const Form& form, const Scope& scope) {
        if (form.items.size() < 3) Throw(ErrorKind::Argument, form, "pick takes an index and the items: (pick i a b ...)");
        Value index = Evaluate(form.items[1], scope);
        if (index.runtime) Throw(ErrorKind::Constant, form.items[1], "pick's index must be constant");
        if (index.type != Type::Int && !(index.type == Type::Float && index.v[0] == std::floor(index.v[0])))
            Throw(ErrorKind::Type, form.items[1], std::format("pick's index is a whole number, got {}", TypeName(index.type)));
        size_t count = form.items.size() - 2;
        if (index.v[0] < 0 || index.v[0] >= (double)count)
            Throw(ErrorKind::Argument, form.items[1], std::format("pick's index is {:g}, but it has {} items, from 0", index.v[0], count));
        return Evaluate(form.items[2 + (size_t)index.v[0]], scope);
    }

    // (-> x (f :a 1) g): x threaded through the steps, each the first argument of the next, (g (f x :a 1)); ->> makes it
    // the last, (g (f :a 1 x)). A step that is a name alone is called with it, g as (g x).
    Form Thread(const Form& form) const {
        const std::string& head = form.Head();
        if (form.items.size() < 2)
            Throw(ErrorKind::Argument, form, std::format("{} takes a value, then the steps it goes through: ({} s (translate :offset v))", head, head));
        bool last = head == "->>";
        Form value = form.items[1];
        for (size_t i = 2; i < form.items.size(); ++i) {
            const Form& step = form.items[i];
            if (step.IsSymbol()) {
                value = Form::List({step, std::move(value)}, step.at);
            } else if (step.IsList() && !step.items.empty()) {
                Form call = step;
                call.items.insert(last ? call.items.end() : call.items.begin() + 1, std::move(value));
                value = std::move(call);
            } else {
                Throw(ErrorKind::Argument, step, std::format("a step of {} is a call, (f :a 1), or a name", head));
            }
        }
        return value;
    }

    // --- Functions

    using Arguments = std::map<std::string, std::pair<Value, const Form*>, std::less<>>;

    // A function's required parameters, those without a default, in order.
    static std::vector<const Param*> Required(const Closure& def) {
        std::vector<const Param*> required;
        for (const Param& p : def.params)
            if (!p.defaultValue) required.push_back(&p);
        return required;
    }

    // How a call of def is written: (rock :wet ... shape).
    static std::string CallUsage(const Closure& def, const std::string& name) {
        std::string usage = "(" + name;
        for (const Param& p : def.params)
            if (p.defaultValue) usage += " :" + p.name + " ...";
        for (const Param* p : Required(def)) usage += " " + p->name;
        return usage + ")";
    }

    // A call of a function: its optional arguments by keyword, each left out taking its default, and its required ones
    // in order; the keywords go anywhere among them. A body of one form is its value, of any type; a body
    // of several, their union.
    Value Apply(const Closure& def, const Form& form, const Scope& callerScope) {
        const std::string name = def.name.empty() ? "fn" : def.name;
        Arguments keywords;
        std::vector<std::pair<Value, const Form*>> given;
        for (size_t i = 1; i < form.items.size(); ++i) {
            const Form& f = form.items[i];
            if (!f.IsKeyword()) {
                given.push_back({Single(Evaluate(f, callerScope), f), &f});
                continue;
            }
            if (i + 1 >= form.items.size()) Throw(ErrorKind::Argument, form, std::format(":{} without a value", f.text));
            if (keywords.contains(f.text)) Throw(ErrorKind::Argument, form, std::format(":{} given twice", f.text));
            keywords.emplace(f.text, std::make_pair(Single(Evaluate(form.items[i + 1], callerScope), form.items[i + 1]), &f));
            ++i;
        }
        for (const auto& [key, value] : keywords) {
            auto p = std::find_if(def.params.begin(), def.params.end(), [&](const Param& q) { return q.name == key; });
            if (p == def.params.end()) {
                std::string known;
                for (const Param& q : def.params)
                    if (q.defaultValue) known += (known.empty() ? " :" : ", :") + q.name;
                Throw(ErrorKind::Argument, form,
                      std::format("unknown :{}; {} takes{}", key, name, known.empty() ? " no keywords" : known));
            }
            if (!p->defaultValue)
                Throw(ErrorKind::Argument, form,
                      std::format("`{}` is required, so it has no keyword: {}", key, CallUsage(def, name)));
        }
        std::vector<const Param*> required = Required(def);
        if (given.size() != required.size())
            Throw(ErrorKind::Argument, form,
                  std::format("{} takes {} required argument{}, got {}: {}", name, required.size(),
                              required.size() == 1 ? "" : "s", given.size(), CallUsage(def, name)));
        for (size_t i = 0; i < required.size(); ++i) keywords.emplace(required[i]->name, std::move(given[i]));
        return Invoke(def, keywords, form);
    }

    // A function called with one value, its one required parameter, its others left at their defaults: a shape, a
    // profile, a curve or a material, what says what it is a function of.
    Value CallWith(const Value& f, Value arg, const Form& form, const std::string& what) {
        const Closure& def = *f.function;
        std::vector<const Param*> required = Required(def);
        if (required.size() != 1)
            Throw(ErrorKind::Argument, form,
                  std::format("a {} takes one required parameter; {} takes {}", what,
                              !def.name.empty() ? def.name : !f.text.empty() ? f.text : "this fn", required.size()));
        Arguments keywords;
        keywords.emplace(required[0]->name, std::make_pair(std::move(arg), &form));
        return Invoke(def, keywords, form);
    }

    // The body of def, its parameters given by keywords or by their defaults.
    Value Invoke(const Closure& def, const Arguments& keywords, const Form& form) {
        const std::string name = def.name.empty() ? "fn" : def.name;
        if (std::find(m_active.begin(), m_active.end(), &def) != m_active.end())
            Throw(ErrorKind::Definition, form, std::format("`{}` calls itself", name));
        // A required parameter must be given.
        for (const Param& p : def.params)
            if (!p.defaultValue && !keywords.contains(p.name))
                Throw(ErrorKind::Argument, form, std::format("{}'s required `{}` is not given: {}", name, p.name, CallUsage(def, name)));
        Scope scope;
        scope.parent = &def.closure;
        // Errors inside a fn are told in the named function around it.
        m_calls.push_back(!def.name.empty() || m_calls.empty() ? def.name : m_calls.back());
        m_active.push_back(&def);
        for (const Param& p : def.params) {
            auto given = keywords.find(p.name);
            scope.names[p.name] = given != keywords.end() ? given->second.first : Single(Evaluate(*p.defaultValue, scope), *p.defaultValue);
        }
        Value body = def.body.size() == 1 ? Single(Evaluate(def.body[0], scope), def.body[0]) : Body(def.body, scope, form);
        m_active.pop_back();
        m_calls.pop_back();
        return body;
    }

    // --- Functions where geometry goes: curves sampled; shapes and profiles are made of built-ins only

    static constexpr int64_t kDefaultSegments = 64;  // what takes curves samples one that is a function into this many

    // A function given where a shape or a profile goes: Slime has no hand-written distances.
    [[noreturn]] void NoDistance(const Form& form, Type kind) const {
        Throw(ErrorKind::Type, form,
              std::format("a function where a {0} goes: a {0} is made of built-ins, as (sphere :r 0.5), not written as a distance",
                          TypeName(kind)));
    }

    // A function where geometry of kind goes: a curve sampled, else an error.
    Value FromFunction(const Value& f, Type kind, int64_t segments, const Form& form) {
        if (!IsCurve(kind)) NoDistance(form, kind);
        return SampleCurve(f, segments, form);
    }

    // A function given where a curve goes, as a polyline through count + 1 points of it, t evenly from 0 to 1: a 2D
    // curve when every point lies in the XY plane, and closed when its end is its start.
    Value SampleCurve(const Value& f, int64_t count, const Form& form) {
        std::vector<Value> points;
        for (int64_t i = 0; i <= count; ++i) {
            Value p = CallWith(f, Value::Scalar(Type::Float, (double)i / (double)count, form.at), form, "curve, a function of a float,");
            if (p.type != Type::Vec2 && p.type != Type::Vec3)
                Throw(ErrorKind::Type, form, std::format("a curve gives the point at its t, a vec3, not a {}", TypeName(p.type)));
            // What rounding leaves of a 0, as sin(pi) is, is 0: so a closed curve ends where it starts.
            if (!p.runtime)
                for (double& c : p.v) c = std::abs(c) < 1e-12 ? 0.0 : std::round(c * 1e12) / 1e12;
            points.push_back(std::move(p));
        }
        // In the plane when every point's z is the constant 0: [x y], or (vec3 x y 0).
        auto flat = [](const Value& p) {
            if (p.type == Type::Vec2) return true;
            if (!p.runtime) return p.v[2] == 0.0;
            const Form& n = p.node;
            return n.Head() == "vec3" && n.items.size() == 4 && n.items[3].IsNumber() && n.items[3].number == 0.0;
        };
        bool plane = std::all_of(points.begin(), points.end(), flat);
        for (Value& p : points) {
            if (plane && p.type == Type::Vec3) {
                if (p.runtime) p = Value::Runtime(Type::Vec2, Form::List({Form::Symbol("vec2", form.at), p.node.items[1], p.node.items[2]}, form.at));
                else p.type = Type::Vec2;
            }
            if (!plane && p.type == Type::Vec2) {
                if (p.runtime) p = Value::Runtime(Type::Vec3, Form::List({Form::Symbol("vec3", form.at), p.node, Form::Float(0.0, form.at)}, form.at));
                else p.type = Type::Vec3, p.v[2] = 0.0;
            }
        }
        auto text = [](const Value& p) { return PrintShort(p.ToForm(), std::string::npos); };
        if (std::all_of(points.begin(), points.end(), [&](const Value& p) { return text(p) == text(points.front()); }))
            Throw(ErrorKind::Argument, form, "a curve that is a function runs somewhere: its points are all one");
        bool closed = text(points.front()) == text(points.back());
        if (closed) points.pop_back();
        std::vector<Form> items = {Form::Symbol("polyline", form.at), Form::Bool(closed, form.at), Form::Float(0.0, form.at)};
        for (const Value& p : points) items.push_back(p.ToForm());
        return Value::Geometry(plane ? Type::Curve2 : Type::Curve3, Form::List(std::move(items), form.at));
    }

    // A built-in curve's segments, its points constant, in 3D.
    std::vector<CurveSegment> Segments(const Form& curve, const Form& form) const {
        auto constant = [&](const Form& f, double out[3]) {
            out[2] = 0.0;
            if (f.IsNumber()) {
                out[0] = f.number;
                return;
            }
            if (!f.IsVector() || std::any_of(f.items.begin(), f.items.end(), [](const Form& c) { return !c.IsNumber(); }))
                Throw(ErrorKind::Constant, form,
                      "a built-in's curve is called at a t when its points are constant: write one that changes at run time as a "
                      "function");
            for (size_t k = 0; k < f.items.size() && k < 3; ++k) out[k] = f.items[k].number;
        };
        auto number = [&](const Form& f) {
            double v[3];
            constant(f, v);
            return v[0];
        };
        const std::string& h = curve.Head();
        std::vector<CurveSegment> out;
        auto line = [&](const double* a, const double* b) {
            CurveSegment s;
            std::copy(a, a + 3, s.a);
            std::copy(b, b + 3, s.b);
            out.push_back(s);
        };
        auto quadratic = [&](const double* a, const double* c, const double* b) {
            CurveSegment s;
            s.kind = CurveSegment::Kind::Quadratic;
            std::copy(a, a + 3, s.a);
            std::copy(c, c + 3, s.control);
            std::copy(b, b + 3, s.b);
            out.push_back(s);
        };
        // The curves an operation takes: what comes after its arguments, which are numbers and vectors.
        std::vector<const Form*> children;
        for (size_t i = 1; i < curve.items.size(); ++i)
            if (curve.items[i].IsList() && !FindNodes(curve.items[i].Head()).empty()) children.push_back(&curve.items[i]);
        if (h == "polyline" || h == "spline" || h == "bezier") {
            bool closed = curve.items[1].number != 0.0;
            size_t first = h == "polyline" ? 3 : 2;
            std::vector<std::array<double, 3>> points;
            for (size_t i = first; i < curve.items.size() && !curve.items[i].IsKeyword(); ++i) {
                std::array<double, 3> p;
                constant(curve.items[i], p.data());
                points.push_back(p);
            }
            size_t n = points.size();
            auto at = [&](size_t i) { return points[i % n].data(); };
            if (h == "polyline") {
                const Form& round = curve.items[2];
                auto corner = [&](size_t k, double in[3], double outPoint[3]) {
                    double r = number(round.IsVector() ? round.items[k] : round);
                    const double *p = at(k + n - 1), *c = at(k), *q = at(k + 1);
                    double lp = 0.0, lq = 0.0;
                    for (int j = 0; j < 3; ++j) lp += (c[j] - p[j]) * (c[j] - p[j]), lq += (q[j] - c[j]) * (q[j] - c[j]);
                    lp = std::sqrt(lp), lq = std::sqrt(lq);
                    for (int j = 0; j < 3; ++j) {
                        in[j] = c[j] - (c[j] - p[j]) / std::max(lp, 1e-9) * std::min(r, 0.5 * lp);
                        outPoint[j] = c[j] + (q[j] - c[j]) / std::max(lq, 1e-9) * std::min(r, 0.5 * lq);
                    }
                    return r > 0.0;
                };
                if (!closed) {
                    std::array<double, 3> from;
                    std::copy(at(0), at(0) + 3, from.data());
                    for (size_t k = 1; k + 1 < n; ++k) {
                        double in[3], outPoint[3];
                        bool rounded = corner(k, in, outPoint);
                        line(from.data(), rounded ? in : at(k));
                        if (rounded) quadratic(in, at(k), outPoint);
                        std::copy(rounded ? outPoint : at(k), (rounded ? outPoint : at(k)) + 3, from.data());
                    }
                    line(from.data(), at(n - 1));
                    return out;
                }
                std::vector<std::array<double, 3>> ins(n), outs(n);
                std::vector<bool> rounded(n);
                for (size_t k = 0; k < n; ++k) {
                    rounded[k] = corner(k, ins[k].data(), outs[k].data());
                    if (!rounded[k]) ins[k] = outs[k] = points[k];
                }
                for (size_t k = 0; k < n; ++k) {
                    if (rounded[k]) quadratic(ins[k].data(), at(k), outs[k].data());
                    line(outs[k].data(), ins[(k + 1) % n].data());
                }
                return out;
            }
            if (h == "bezier") {
                for (size_t i = 0; closed ? i + 1 < n : i + 2 < n; i += 2) quadratic(at(i), at(i + 1), at(i + 2));
                return out;
            }
            auto middle = [&](size_t i, size_t j) {
                std::array<double, 3> m;
                for (int k = 0; k < 3; ++k) m[k] = 0.5 * (at(i)[k] + at(j)[k]);
                return m;
            };
            if (closed) {
                for (size_t i = 0; i < n; ++i) quadratic(middle(i + n - 1, i).data(), at(i), middle(i, i + 1).data());
                return out;
            }
            for (size_t i = 1; i + 1 < n; ++i) {
                std::array<double, 3> a = middle(i - 1, i), b = middle(i, i + 1);
                quadratic(i == 1 ? at(0) : a.data(), at(i), i + 2 == n ? at(n - 1) : b.data());
            }
            return out;
        }
        if (h == "arc-curve") {
            CurveSegment s;
            s.kind = CurveSegment::Kind::Arc;
            s.r = number(curve.items[1]);
            s.from = number(curve.items[2]);
            s.to = number(curve.items[3]);
            out.push_back(s);
            return out;
        }
        if (h == "join") {
            for (const Form* c : children) {
                std::vector<CurveSegment> next = Segments(*c, form);
                if (next.empty()) continue;
                if (!out.empty()) {
                    double end[3], start[3];
                    out.back().End(end);
                    next.front().Start(start);
                    if (end[0] != start[0] || end[1] != start[1] || end[2] != start[2]) line(end, start);
                }
                out.insert(out.end(), next.begin(), next.end());
            }
            return out;
        }
        if (h == "reverse") {
            out = Segments(*children[0], form);
            std::reverse(out.begin(), out.end());
            for (CurveSegment& s : out) {
                if (s.kind == CurveSegment::Kind::Arc) std::swap(s.from, s.to);
                else std::swap(s.a, s.b);
            }
            return out;
        }
        // Moved: each point through a map, an arc's center and its angles with it.
        auto mapped = [&](const std::function<void(double*)>& f) {
            out = Segments(*children[0], form);
            for (CurveSegment& s : out) {
                f(s.a);
                f(s.control);
                f(s.b);
            }
            return out;
        };
        if (h == "translate") {
            double offset[3];
            constant(curve.items[1], offset);
            return mapped([&](double* p) {
                for (int k = 0; k < 3; ++k) p[k] += offset[k];
            });
        }
        if (h == "scale") {
            double k3[3];
            constant(curve.items[1], k3);
            if (curve.items[1].IsNumber()) k3[1] = k3[2] = k3[0];
            if (curve.items[1].IsVector() && curve.items[1].items.size() == 2) k3[2] = 1.0;
            mapped([&](double* p) {
                for (int k = 0; k < 3; ++k) p[k] *= k3[k];
            });
            for (CurveSegment& s : out) s.r *= k3[0];
            return out;
        }
        if (h == "rotate") {
            bool flat = !curve.items[1].IsVector();
            double axis[3] = {0.0, 0.0, 1.0};
            if (!flat) constant(curve.items[1], axis);
            double degrees = number(curve.items[flat ? 1 : 2]);
            double angle = degrees * std::numbers::pi / 180.0, c = std::cos(angle), s = std::sin(angle);
            mapped([&](double* p) {
                // Rodrigues: p turned about the unit axis by angle.
                double d = axis[0] * p[0] + axis[1] * p[1] + axis[2] * p[2];
                double x[3] = {axis[1] * p[2] - axis[2] * p[1], axis[2] * p[0] - axis[0] * p[2], axis[0] * p[1] - axis[1] * p[0]};
                for (int k = 0; k < 3; ++k) p[k] = p[k] * c + x[k] * s + axis[k] * d * (1.0 - c);
            });
            for (CurveSegment& seg : out)
                if (seg.kind == CurveSegment::Kind::Arc) seg.from += degrees * (axis[2] < 0 ? -1.0 : 1.0), seg.to += degrees * (axis[2] < 0 ? -1.0 : 1.0);
            return out;
        }
        Throw(ErrorKind::Argument, form, std::format("`{}` is not a curve to call at a t", h));
    }

    // A built-in curve's point at t from 0 to 1, each of its segments an even share of t.
    Value CurvePoint(const Form& curve, double t, const Form& form) const {
        std::vector<CurveSegment> segments = Segments(curve, form);
        if (segments.empty()) Throw(ErrorKind::Argument, form, "the curve has no segments");
        double scaled = std::clamp(t, 0.0, 1.0) * (double)segments.size();
        size_t i = std::min((size_t)scaled, segments.size() - 1);
        double p[3];
        segments[i].Point(scaled - (double)i, p);
        for (double& c : p) c = std::abs(c) < 1e-12 ? 0.0 : c;
        return Value::Number(Type::Vec3, p, form.at);
    }

    // --- Dictionaries and materials

    // {:color [1 0 0] :roughness 0.4}: keywords and their values, in pairs.
    Value Dictionary(const Form& form, const Scope& scope) {
        if (form.items.size() % 2 != 0)
            Throw(ErrorKind::Argument, form, "a dictionary holds keys and values in pairs: {:color [1 0 0] :roughness 0.4}");
        Value d;
        d.type = Type::Dictionary;
        d.at = form.at;
        for (size_t i = 0; i < form.items.size(); i += 2) {
            const Form& key = form.items[i];
            if (!key.IsKeyword()) Throw(ErrorKind::Argument, key, "a dictionary's keys are keywords: {:color [1 0 0]}");
            if (d.Find(key.text)) Throw(ErrorKind::Argument, form, std::format(":{} given twice", key.text));
            d.entries.push_back({key.text, Single(Evaluate(form.items[i + 1], scope), form.items[i + 1])});
        }
        return d;
    }

    Value DictionaryArgument(const Form& f, const Scope& scope, const char* what) {
        Value v = Single(Evaluate(f, scope), f);
        if (v.type != Type::Dictionary) Throw(ErrorKind::Type, f, std::format("{} takes dictionaries, got {}", what, TypeName(v.type)));
        return v;
    }

    // (get d :key): the value of a key; (get d :key default), or default when d has none.
    Value Get(const Form& form, const Scope& scope) {
        if (form.items.size() != 3 && form.items.size() != 4)
            Throw(ErrorKind::Argument, form, "get takes a dictionary and a key, and a default if you like: (get d :color [1 1 1])");
        Value d = DictionaryArgument(form.items[1], scope, "get");
        if (!form.items[2].IsKeyword()) Throw(ErrorKind::Argument, form.items[2], "get's key is a keyword: (get d :color)");
        if (const Value* v = d.Find(form.items[2].text)) return *v;
        if (form.items.size() == 4) return Single(Evaluate(form.items[3], scope), form.items[3]);
        Throw(ErrorKind::Argument, form, std::format("the dictionary has no :{}", form.items[2].text));
    }

    // (merge a b ...): every key of them all, the last one's value where several have it.
    Value Merge(const Form& form, const Scope& scope) {
        if (form.items.size() < 2) Throw(ErrorKind::Argument, form, "merge takes dictionaries: (merge a {:roughness 0.2})");
        Value out = DictionaryArgument(form.items[1], scope, "merge");
        for (size_t i = 2; i < form.items.size(); ++i)
            for (Value::Entry& e : DictionaryArgument(form.items[i], scope, "merge").entries) {
                auto it = std::find_if(out.entries.begin(), out.entries.end(), [&](const Value::Entry& o) { return o.key == e.key; });
                if (it != out.entries.end()) it->value = std::move(e.value);
                else out.entries.push_back(std::move(e));
            }
        out.text.clear();  // a new material, named after the def that holds it
        out.at = form.at;
        return out;
    }

    Value MaterialDefault(const MaterialKeySpec& key, const Form& form) {
        Form f = Read(key.defaultSource, form.at.file).at(0);
        f.at = form.at;
        Scope empty;
        Value v = Evaluate(f, empty);
        if (v.type == Type::Int) v.type = Type::Float;
        return v;
    }

    // A material's value for key, given as at: what the key takes, an int made a float, a constant within its limits;
    // a texture's path, a string, where the key takes one; or, where the key is not constant, an expression of the
    // parameters or of the surface point, a number where a color goes standing for a gray.
    void CheckMaterialValue(const MaterialKeySpec& key, Value& v, const Form& at) const {
        if (v.type == Type::String) {
            if (!key.texture)
                Throw(ErrorKind::Type, at, std::format(":{} takes {}, not a texture", key.name, MaterialValueName(key.value)));
            if (v.text.empty()) Throw(ErrorKind::Argument, at, std::format(":{} takes a texture's path, relative to the file", key.name));
            return;
        }
        if (v.runtime) {
            if (key.constant)
                Throw(ErrorKind::Constant, at,
                      std::format(":{} is constant: the same all over the surface, and depending on no parameter", key.name));
            if (v.type == Type::Int) v.type = Type::Float;
            bool color = key.value == MaterialValue::Rgb;
            if (color && v.type == Type::Float) v = Value::Runtime(Type::Vec3, Form::List({Form::Symbol("vec3", at.at), v.node}, at.at));
            if (v.type != (color ? Type::Vec3 : Type::Float))
                Throw(ErrorKind::Type, at,
                      std::format(":{} takes {}, got {}", key.name, color ? "a color, a vec3" : "a number", TypeName(v.type)));
            return;
        }
        if (v.type == Type::Int) v.type = Type::Float;
        auto expect = [&](bool ok) {
            if (!ok)
                Throw(ErrorKind::Type, at,
                      std::format(":{} takes {}{}, got {}", key.name, MaterialValueName(key.value), key.texture ? " or a texture" : "",
                                  TypeName(v.type)));
        };
        auto within = [&](double lo, double hi, const char* limit) {
            for (uint32_t i = 0; i < Components(v.type); ++i)
                if (!(v.v[i] >= lo && v.v[i] <= hi)) Throw(ErrorKind::Limit, at, std::format(":{} is {}, got {}", key.name, limit, PrintNumber(v.v[i])));
        };
        constexpr double kHuge = std::numeric_limits<double>::infinity();
        switch (key.value) {
            case MaterialValue::Rgb:
                expect(v.type == Type::Vec3);
                within(0.0, kHuge, ">= 0");
                break;
            case MaterialValue::Fraction:
                expect(v.type == Type::Float);
                within(0.0, 1.0, "0 to 1");
                break;
            case MaterialValue::Positive:
                expect(v.type == Type::Float);
                if (!(v.v[0] > 0.0)) Throw(ErrorKind::Limit, at, std::format(":{} must be > 0, got {}", key.name, PrintNumber(v.v[0])));
                break;
            case MaterialValue::Meters: expect(v.type == Type::Float); break;
        }
    }

    // The texture at path, repeating every scale meters, as a surface value: what a path in a material is where the
    // material's values are expressions.
    static Value TextureValue(const std::string& path, double scale, const Location& at) {
        return Value::Runtime(Type::Vec3, Form::List({Form::Symbol("surface-texture", at), Form::String(path, at), Form::Float(scale, at)}, at));
    }

    // The material a dictionary describes: every key a material knows, in the order MaterialKeys lists them, each given
    // or at its default; :height left out is none. A material whose
    // values are all constant keeps its textures as paths, and its :scale; one with an expression among them, or any
    // with expand (mix's), has its textures as (texture path :scale scale) instead, and no :scale.
    Value MaterialFrom(const Value& d, const Form& form, bool expand = false) {
        for (const Value::Entry& e : d.entries)
            if (!FindMaterialKey(e.key)) {
                std::string known, near;
                for (const MaterialKeySpec& k : MaterialKeys()) {
                    known += (known.empty() ? " :" : ", :") + k.name;
                    if (near.empty() && EditDistance(e.key, k.name) <= 2) near = k.name;
                }
                Throw(ErrorKind::Argument, form,
                      std::format("a material has no :{}{}; it has{}", e.key, near.empty() ? "" : std::format(", did you mean :{}?", near), known));
            }
        std::map<std::string, Value, std::less<>> values;
        for (const MaterialKeySpec& key : MaterialKeys()) {
            Value v;
            if (const Value* given = d.Find(key.name)) {
                v = *given;
                CheckMaterialValue(key, v, form);
            } else if (key.defaultSource.empty()) {
                continue;
            } else {
                v = MaterialDefault(key, form);
            }
            values[key.name] = std::move(v);
        }
        double scale = values.at("scale").v[0];
        bool procedural = expand || std::any_of(values.begin(), values.end(), [](const auto& e) { return e.second.runtime; });
        auto expanded = [&](Value& v) {
            if (v.type == Type::String) v = TextureValue(v.text, scale, form.at);
        };
        Value m;
        m.type = Type::Dictionary;
        m.at = form.at;
        for (const MaterialKeySpec& key : MaterialKeys()) {
            auto it = values.find(key.name);
            if (it == values.end() || (procedural && key.name == "scale")) continue;
            if (procedural) expanded(it->second);
            m.entries.push_back({key.name, std::move(it->second)});
        }
        return m;
    }

    // --- Surface values: what a material's values may depend on besides the parameters (SurfaceFunctions)

    [[noreturn]] void NotOnSurface(const Form& form, const std::string& what) const {
        Throw(ErrorKind::Type, form,
              std::format("{} takes no value of the surface point: (texture), (noise), (cavity) and the like go only into a "
                          "material's values",
                          what));
    }

    // The first (surface-...) form in f, or null.
    static const Form* FindSurface(const Form& f) {
        if (!f.IsList()) return nullptr;
        if (f.Head().starts_with("surface-")) return &f;
        for (const Form& item : f.items)
            if (const Form* found = FindSurface(item)) return found;
        return nullptr;
    }

    // A surface function's arguments: its keywords, each given or at its default, and count values with no keyword.
    struct SurfaceArgs {
        std::map<std::string, std::pair<Value, const Form*>, std::less<>> keys;
        std::vector<std::pair<Value, const Form*>> values;
    };
    SurfaceArgs SurfaceArguments(const Form& form, const Scope& scope, const SurfaceFunctionSpec& spec,
                                 std::initializer_list<std::pair<const char*, const char*>> keys, size_t count) {
        SurfaceArgs args;
        for (size_t i = 1; i < form.items.size(); ++i) {
            const Form& f = form.items[i];
            if (!f.IsKeyword()) {
                args.values.push_back({Single(Evaluate(f, scope), f), &f});
                continue;
            }
            auto key = std::find_if(keys.begin(), keys.end(), [&](const auto& k) { return f.text == k.first; });
            if (key == keys.end()) Throw(ErrorKind::Argument, form, std::format("unknown :{}: {}", f.text, spec.usage));
            if (i + 1 >= form.items.size()) Throw(ErrorKind::Argument, form, std::format(":{} without a value", f.text));
            if (args.keys.contains(f.text)) Throw(ErrorKind::Argument, form, std::format(":{} given twice", f.text));
            args.keys.emplace(f.text, std::make_pair(Single(Evaluate(form.items[i + 1], scope), form.items[i + 1]), &form.items[i + 1]));
            ++i;
        }
        if (args.values.size() != count)
            Throw(ErrorKind::Argument, form,
                  std::format("{} takes {} value{} with no keyword, got {}: {}", spec.name, count, count == 1 ? "" : "s", args.values.size(),
                              spec.usage));
        for (const auto& [key, source] : keys)
            if (!args.keys.contains(key)) {
                Form f = Read(source, form.at.file).at(0);
                f.at = form.at;
                Scope empty;
                args.keys.emplace(key, std::make_pair(Evaluate(f, empty), &form));
            }
        return args;
    }

    // A number argument of a surface function: constant if it must be, > 0 when constant (but a seed), and never of the
    // surface point.
    Value SurfaceNumber(const SurfaceArgs& args, const char* key, bool constant) const {
        const auto& [v, f] = args.keys.at(key);
        if (v.type != Type::Float && v.type != Type::Int) Throw(ErrorKind::Type, *f, std::format(":{} takes a number, got {}", key, TypeName(v.type)));
        if (v.runtime && constant) Throw(ErrorKind::Constant, *f, std::format(":{} must be constant", key));
        if (v.runtime && ReadsSurface(v.node)) NotOnSurface(*f, std::format(":{}", key));
        if (!v.runtime && !(v.v[0] > 0.0) && std::string_view(key) != "seed")
            Throw(ErrorKind::Limit, *f, std::format(":{} must be > 0, got {}", key, PrintNumber(v.v[0])));
        Value out = v;
        if (out.type == Type::Int) out.type = Type::Float;
        return out;
    }

    Value SurfaceFunction(const Form& form, const Scope& scope) {
        const std::string& name = form.Head();
        const SurfaceFunctionSpec& spec =
            *std::find_if(SurfaceFunctions().begin(), SurfaceFunctions().end(), [&](const SurfaceFunctionSpec& f) { return f.name == name; });
        auto input = [&](const std::string& head, Type type, std::vector<Form> args = {}) {
            args.insert(args.begin(), Form::Symbol(head, form.at));
            return Value::Runtime(type, Form::List(std::move(args), form.at));
        };
        // A point argument: a vec3; (position) left out of the output, as the surface's own point is the default.
        auto point = [&](const std::pair<Value, const Form*>& given, std::vector<Form>& args, bool always) {
            const auto& [v, f] = given;
            if (v.type != Type::Vec3) Throw(ErrorKind::Type, *f, std::format("{} takes a point, a vec3, got {}", name, TypeName(v.type)));
            if (always || v.node.Head() != "surface-position") args.push_back(v.ToForm());
        };
        if (name == "texture") {
            SurfaceArgs a = SurfaceArguments(form, scope, spec, {{"scale", "1"}, {"at", "(position)"}}, 1);
            const auto& [path, at] = a.values[0];
            if (path.type != Type::String || path.text.empty())
                Throw(ErrorKind::Type, *at, std::format("texture takes an image's path, a string, relative to the file: {}", spec.usage));
            Value v = TextureValue(path.text, SurfaceNumber(a, "scale", true).v[0], form.at);
            point(a.keys.at("at"), v.node.items, false);
            return v;
        }
        if (name == "ridges" || name == "cells") {
            bool cells = name == "cells";
            SurfaceArgs a = cells ? SurfaceArguments(form, scope, spec, {{"scale", "1"}, {"jitter", "1"}, {"seed", "0"}, {"at", "(position)"}}, 0)
                                  : SurfaceArguments(form, scope, spec, {{"scale", "1"}, {"octaves", "3"}, {"seed", "0"}, {"at", "(position)"}}, 0);
            std::vector<Form> args = {SurfaceNumber(a, "scale", false).ToForm()};
            if (cells) {
                const auto& [jitter, jf] = a.keys.at("jitter");
                if (jitter.type != Type::Float && jitter.type != Type::Int) Throw(ErrorKind::Type, *jf, ":jitter takes a number");
                if (jitter.runtime && ReadsSurface(jitter.node)) NotOnSurface(*jf, ":jitter");
                args.push_back(jitter.ToForm());
            } else {
                const auto& [octaves, of] = a.keys.at("octaves");
                if (octaves.type != Type::Int || octaves.runtime) Throw(ErrorKind::Type, *of, ":octaves takes a constant int");
                if (octaves.v[0] < 1 || octaves.v[0] > 8) Throw(ErrorKind::Limit, *of, std::format(":octaves is 1 to 8, got {}", octaves.v[0]));
                args.push_back(octaves.ToForm());
            }
            args.push_back(SurfaceNumber(a, "seed", false).ToForm());
            point(a.keys.at("at"), args, false);
            return input("surface-" + name, cells ? Type::Vec3 : Type::Float, std::move(args));
        }
        if (name == "warp") {
            SurfaceArgs a = SurfaceArguments(form, scope, spec, {{"amount", "0.01"}, {"scale", "0.1"}, {"octaves", "3"}, {"seed", "0"}}, 1);
            std::vector<Form> args;
            point(a.values[0], args, true);
            const auto& [amount, af] = a.keys.at("amount");
            if (amount.type != Type::Float && amount.type != Type::Int) Throw(ErrorKind::Type, *af, ":amount takes a number");
            if (amount.runtime && ReadsSurface(amount.node)) NotOnSurface(*af, ":amount");
            args.push_back(amount.ToForm());
            args.push_back(SurfaceNumber(a, "scale", false).ToForm());
            const auto& [octaves, of] = a.keys.at("octaves");
            if (octaves.type != Type::Int || octaves.runtime) Throw(ErrorKind::Type, *of, ":octaves takes a constant int");
            if (octaves.v[0] < 1 || octaves.v[0] > 8) Throw(ErrorKind::Limit, *of, std::format(":octaves is 1 to 8, got {}", octaves.v[0]));
            args.push_back(octaves.ToForm());
            args.push_back(SurfaceNumber(a, "seed", false).ToForm());
            return input("surface-warp", Type::Vec3, std::move(args));
        }
        if (name == "grow" || name == "blur") {
            SurfaceArgs a = SurfaceArguments(form, scope, spec, {{"radius", "0.002"}, {"samples", "12"}}, 1);
            const auto& [v, vf] = a.values[0];
            if (!IsNumeric(v.type)) Throw(ErrorKind::Type, *vf, std::format("{} takes a number or a color, got {}", name, TypeName(v.type)));
            const auto& [samples, sf] = a.keys.at("samples");
            if (samples.type != Type::Int || samples.runtime) Throw(ErrorKind::Type, *sf, ":samples takes a constant int");
            if (samples.v[0] < 1 || samples.v[0] > 64) Throw(ErrorKind::Limit, *sf, std::format(":samples is 1 to 64, got {}", samples.v[0]));
            Value radius = SurfaceNumber(a, "radius", false);
            Type type = v.type == Type::Int ? Type::Float : v.type;
            // A constant is the same all round.
            if (!v.runtime) {
                Value out = v;
                out.type = type;
                return out;
            }
            return input("surface-" + name, type, {radius.ToForm(), samples.ToForm(), v.node});
        }
        if (name == "random") {
            SurfaceArgs a = SurfaceArguments(form, scope, spec, {{"seed", "0"}}, 1);
            std::vector<Form> args;
            point(a.values[0], args, true);
            args.push_back(SurfaceNumber(a, "seed", false).ToForm());
            return input("surface-random", Type::Float, std::move(args));
        }
        if (name == "noise") {
            for (size_t i = 1; i < form.items.size(); ++i) {
                if (form.items[i].IsKeyword()) {
                    ++i;
                    continue;
                }
                Throw(ErrorKind::Name, form,
                      "noise is a pattern for materials now: on shapes it is displace-noise, (displace-noise :amplitude 0.01 :frequency 10 ...)");
            }
            SurfaceArgs a = SurfaceArguments(form, scope, spec,
                                             {{"scale", "1"}, {"octaves", "3"}, {"gain", "0.5"}, {"seed", "0"}, {"at", "(position)"}}, 0);
            const auto& [octaves, at] = a.keys.at("octaves");
            if (octaves.type != Type::Int || octaves.runtime) Throw(ErrorKind::Type, *at, ":octaves takes a constant int");
            if (octaves.v[0] < 1 || octaves.v[0] > 8) Throw(ErrorKind::Limit, *at, std::format(":octaves is 1 to 8, got {}", octaves.v[0]));
            Value gain = SurfaceNumber(a, "gain", false);
            if (!gain.runtime && gain.v[0] > 1.0)
                Throw(ErrorKind::Limit, *a.keys.at("gain").second, std::format(":gain is 0 to 1, got {}", PrintNumber(gain.v[0])));
            std::vector<Form> args = {SurfaceNumber(a, "scale", false).ToForm(), octaves.ToForm(), gain.ToForm(),
                                      SurfaceNumber(a, "seed", false).ToForm()};
            // A point given, not the surface's own, is the noise's fifth argument.
            const auto& [point, pointForm] = a.keys.at("at");
            if (point.type != Type::Vec3) Throw(ErrorKind::Type, *pointForm, std::format(":at takes a point, a vec3, got {}", TypeName(point.type)));
            if (point.node.Head() != "surface-position") args.push_back(point.ToForm());
            return input("surface-noise", Type::Float, std::move(args));
        }
        if (name == "volume") {
            SurfaceArgs a = SurfaceArguments(form, scope, spec,
                                             {{"coverage", "0.5"}, {"softness", "0.1"}, {"scale", "0.25"}, {"seed", "0"}, {"at", "(position)"}}, 1);
            const auto& [volume, vf] = a.values[0];
            if (volume.type != Type::String || volume.text.empty())
                Throw(ErrorKind::Type, *vf, std::format("volume takes a volume's name, a string: {}", spec.usage));
            if (!std::all_of(volume.text.begin(), volume.text.end(), [](unsigned char c) { return std::isalnum(c) || c == '_' || c == '-'; }))
                Throw(ErrorKind::Argument, *vf, std::format("a volume's name is letters, digits, '_' and '-': \"{}\"", volume.text));
            std::vector<Form> args = {Form::String(volume.text, form.at)};
            for (const char* key : {"coverage", "softness"}) {
                const auto& [v, f] = a.keys.at(key);
                if (v.type != Type::Float && v.type != Type::Int) Throw(ErrorKind::Type, *f, std::format(":{} takes a number, got {}", key, TypeName(v.type)));
                Value out = v;
                if (out.type == Type::Int) out.type = Type::Float;
                args.push_back(out.ToForm());
            }
            args.push_back(SurfaceNumber(a, "scale", false).ToForm());
            args.push_back(SurfaceNumber(a, "seed", false).ToForm());
            point(a.keys.at("at"), args, false);
            return input("surface-volume", Type::Float, std::move(args));
        }
        if (name == "displacement") {
            SurfaceArguments(form, scope, spec, {}, 0);
            return input("surface-displacement", Type::Float);
        }
        if (name == "cavity" || name == "edge") {
            SurfaceArgs a = SurfaceArguments(form, scope, spec, {{"radius", name == "cavity" ? "0.1" : "0.02"}}, 0);
            return input("surface-" + name, Type::Float, {SurfaceNumber(a, "radius", true).ToForm()});
        }
        if (name == "height" || name == "position" || name == "normal") {
            SurfaceArguments(form, scope, spec, {}, 0);
            return input("surface-" + name, name == "height" ? Type::Float : Type::Vec3);
        }
        if (name == "remap") {
            SurfaceArgs a = SurfaceArguments(form, scope, spec, {}, 3);
            return Math("smoothstep", {a.values[1].first, a.values[2].first, a.values[0].first}, form);
        }
        // mix
        SurfaceArgs a = SurfaceArguments(form, scope, spec, {{"factor", "0.5"}}, 2);
        const auto& [factor, factorForm] = a.keys.at("factor");
        if (factor.type != Type::Float && factor.type != Type::Int)
            Throw(ErrorKind::Type, *factorForm, std::format(":factor takes a number, got {}", TypeName(factor.type)));
        Value t = Math("saturate", {factor}, form);
        const Value& x = a.values[0].first;
        const Value& y = a.values[1].first;
        if (x.type == Type::Dictionary && y.type == Type::Dictionary) return MixMaterials(x, y, t, form);
        for (const auto& [v, f] : a.values)
            if (!IsNumeric(v.type))
                Throw(ErrorKind::Type, *f, std::format("mix takes two numbers, two colors or two materials, got {}", TypeName(v.type)));
        return Math("lerp", {x, y, t}, form);
    }

    // Two materials blended key by key by t, from 0 to 1: a key one leaves out at its default, and 0 for :height. :alpha is constant, so two materials of different :alpha blend only by a constant.
    Value MixMaterials(const Value& a, const Value& b, const Value& t, const Form& form) {
        Value x = MaterialFrom(a, form, true), y = MaterialFrom(b, form, true);
        Value flat = Value::Scalar(Type::Float, 0.0, form.at);
        Value m;
        m.type = Type::Dictionary;
        m.at = form.at;
        for (const MaterialKeySpec& key : MaterialKeys()) {
            const Value* p = x.Find(key.name);
            const Value* q = y.Find(key.name);
            if (!p && !q) continue;
            const Value& u = p ? *p : flat;
            const Value& v = q ? *q : flat;
            if (key.name == "alpha" && t.runtime && u.v[0] != v.v[0])
                Throw(ErrorKind::Constant, form,
                      std::format(":alpha is constant: materials of :alpha {} and {} mix only by a constant :factor", PrintNumber(u.v[0]),
                                  PrintNumber(v.v[0])));
            bool same = !u.runtime && !v.runtime && u.type == v.type && std::equal(u.v, u.v + Components(u.type), v.v);
            m.entries.push_back({key.name, same ? u : Math("lerp", {u, v, t}, form)});
        }
        return m;
    }

    // A slot argument, v given as valueForm: a keyword, :wood, as the slot's name in a string. A material itself, a
    // dictionary, goes in a material file of its own, which the slot finds by its name.
    Value SlotArgument(const Value& v, const Form& valueForm) {
        if (v.type == Type::Dictionary)
            Throw(ErrorKind::Type, valueForm,
                  std::format("paint takes a material slot, such as @{0}, not a material: put the material in a material "
                              "file, materials/{1}.slime, and paint with @{0}",
                              v.text.empty() ? "wood" : v.text, v.text.empty() ? "wood" : MaterialFileStem(v.text)));
        if (v.type == Type::String)
            Throw(ErrorKind::Type, valueForm, std::format("\"{0}\" is a string, not a slot: paint with @{0}", v.text));
        if (v.type != Type::Slot) Throw(ErrorKind::Type, valueForm, std::format("paint takes a material slot, such as @wood, got {}", TypeName(v.type)));
        Value slot;
        slot.type = Type::String;
        slot.text = v.text;
        slot.at = valueForm.at;
        return slot;
    }


    // --- Built-in nodes

    bool Accepts(ArgType type, Type value) const {
        switch (type) {
            case ArgType::Float: return value == Type::Float || value == Type::Int;
            case ArgType::Int: return value == Type::Int;
            case ArgType::Vec2:
            case ArgType::Direction2: return value == Type::Vec2;
            case ArgType::Vec3:
            case ArgType::Direction3:
            case ArgType::Counts3: return value == Type::Vec3;
            case ArgType::FloatOrVec2: return value == Type::Float || value == Type::Int || value == Type::Vec2;
            case ArgType::FloatOrVec3: return value == Type::Float || value == Type::Int || value == Type::Vec3;
            case ArgType::String: return value == Type::String;
            case ArgType::Bool: return value == Type::Bool;
            case ArgType::Point: return value == Type::Vec2 || value == Type::Vec3;
            case ArgType::Curve: return IsCurve(value);
            case ArgType::FloatList: return value == Type::Float || value == Type::Int;
            case ArgType::Slot: return value == Type::Slot;
            case ArgType::Region: return value == Type::Shape;
        }
        return false;
    }

    // An argument checked against its spec: its type, that it is constant if it must be, its limits if it is constant;
    // a direction normalized, an int where a float goes made a float.
    Value Argument(const ArgSpec& spec, Value v, const Form& form) const {
        // A vec2 where a position, an offset or a direction in 3D goes lies in the XY plane: [x y] is [x y 0]. Not a
        // size, a scale or a count, which have no plane.
        bool place = spec.type == ArgType::Direction3 || (spec.type == ArgType::Vec3 && spec.limit == Limit::Any);
        if (place && v.type == Type::Vec2) {
            if (v.runtime) {
                v = Value::Runtime(Type::Vec3, Form::List({Form::Symbol("vec3", form.at), v.node, Form::Float(0.0, form.at)}, form.at));
            } else {
                v.type = Type::Vec3;
                v.v[2] = 0.0;
            }
        }
        if (!Accepts(spec.type, v.type))
            Throw(ErrorKind::Type, form, std::format("`{}` expects {}, got {}", spec.name, ArgTypeName(spec.type), TypeName(v.type)));
        if (spec.constant && v.runtime) Throw(ErrorKind::Constant, form, std::format("`{}` must be constant", spec.name));
        if (v.runtime && ReadsSurface(v.node)) NotOnSurface(form, std::format("`{}`", spec.name));
        if (v.runtime || !IsNumeric(v.type)) return v;
        uint32_t n = Components(v.type);
        for (uint32_t i = 0; i < n; ++i) {
            double x = v.v[i];
            if (spec.limit == Limit::Positive && !(x > 0.0))
                Throw(ErrorKind::Limit, form, std::format("`{}` must be > 0, got {}", spec.name, PrintNumber(x)));
            if (spec.limit == Limit::NonNegative && !(x >= 0.0))
                Throw(ErrorKind::Limit, form, std::format("`{}` must be >= 0, got {}", spec.name, PrintNumber(x)));
            if (spec.type == ArgType::Counts3 && x != std::floor(x))
                Throw(ErrorKind::Limit, form, std::format("`{}` counts copies: whole numbers, got {}", spec.name, PrintNumber(x)));
        }
        if (spec.type == ArgType::Direction2 || spec.type == ArgType::Direction3) {
            double length = 0.0;
            for (uint32_t i = 0; i < n; ++i) length += v.v[i] * v.v[i];
            length = std::sqrt(length);
            if (length == 0.0) Throw(ErrorKind::Limit, form, std::format("`{}` must not be zero", spec.name));
            for (uint32_t i = 0; i < n; ++i) v.v[i] /= length;
        }
        if (spec.type == ArgType::Float || spec.type == ArgType::FloatOrVec2 || spec.type == ArgType::FloatOrVec3)
            if (v.type == Type::Int) v.type = Type::Float;
        return v;
    }

    // The limits between arguments, on constants: a capsule at least as tall as it is wide, rounding at most half
    // the smallest size, and the like.
    void CrossCheck(const NodeSpec& spec, const std::map<std::string, Value, std::less<>>& args, const Form& form) const {
        auto constant = [&](const char* name) -> const Value* {
            auto it = args.find(name);
            return it != args.end() && it->second.IsConstant() ? &it->second : nullptr;
        };
        auto smallest = [](const Value& v) {
            double m = v.v[0];
            for (uint32_t i = 1; i < Components(v.type); ++i) m = std::min(m, v.v[i]);
            return m;
        };
        if (const Value* paint = constant("paint"); paint && paint->v[0] > 1.0)
            Throw(ErrorKind::Limit, form, std::format("`paint` is at most 1, got {}", PrintNumber(paint->v[0])));
        if (spec.name == "skin") {
            const Value* side = constant("side");
            if (side && side->v[0] != -1.0 && side->v[0] != 0.0 && side->v[0] != 1.0)
                Throw(ErrorKind::Limit, form, std::format("`side` is -1, 0 or 1, got {}", PrintNumber(side->v[0])));
        }
        // An edge is rounded or bevelled, not both: each is given unless it is the constant 0.
        auto given = [&](const char* name) {
            auto it = args.find(name);
            return it != args.end() && !(it->second.IsConstant() && it->second.v[0] == 0.0);
        };
        if (given("round") && given("chamfer")) Throw(ErrorKind::Argument, form, "`round` and `chamfer` together: give one");
        for (const char* edge : {"round", "chamfer"}) {
            const Value* e = constant(edge);
            if (!e || e->v[0] <= 0.0) continue;
            double limit = -1.0;
            if (const Value* size = constant("size")) limit = smallest(*size) * 0.5;
            if (const Value* section = constant("section")) limit = smallest(*section) * 0.5;
            if (const Value* depth = constant("depth")) limit = depth->v[0] * 0.5;
            if (spec.name == "cylinder") {
                const Value* r = constant("r");
                const Value* h = constant("height");
                if (r && h) limit = std::min(r->v[0], h->v[0] * 0.5);
            }
            if (limit >= 0.0 && e->v[0] > limit)
                Throw(ErrorKind::Limit, form, std::format("`{}` must be at most half the smallest size, {}", edge, PrintNumber(limit)));
        }
        if (spec.name == "capsule") {
            const Value* r = constant("r");
            const Value* h = constant("height");
            if (r && h && h->v[0] < 2.0 * r->v[0]) Throw(ErrorKind::Limit, form, "`height` must be at least 2 * r, caps included");
        }
        if (spec.name == "cone" || spec.name == "round-cone") {
            const Value* b = constant("bottom");
            const Value* t = constant("top");
            if (b && t && b->v[0] == 0.0 && t->v[0] == 0.0) Throw(ErrorKind::Limit, form, "`bottom` and `top` must not both be 0");
        }
        const Value* from = constant("from");
        const Value* to = constant("to");
        if (from && to && spec.name != "capsule" && spec.name != "round-cone" && from->v[0] == to->v[0] && from->v[1] == to->v[1] &&
            from->v[2] == to->v[2])
            Throw(ErrorKind::Limit, form, "`from` and `to` must differ");
    }

    // A node turned so its own axis, its :axis default, points along axis: a rotate around it, by the shortest turn.
    // An operation that takes one thing works about the axis instead: its child is turned onto its own axis, and the whole turned back.
    Form Turned(const NodeSpec& spec, const Value& axis, Form node, const Form& form) {
        Value native = Default(*spec.axis, form.at);
        auto rotate = [&](std::vector<Form> args, Form child) {
            std::vector<Form> items = {Form::Symbol("rotate", form.at)};
            for (Form& a : args) items.push_back(std::move(a));
            items.push_back(std::move(child));
            return Form::List(std::move(items), form.at);
        };
        auto degrees = [&](double radians) { return Value::Scalar(Type::Float, radians * 180.0 / std::numbers::pi, form.at).ToForm(); };
        if (axis.type == Type::Vec2) {
            double turn = std::atan2(axis.v[1], axis.v[0]) - std::atan2(native.v[1], native.v[0]);
            if (std::abs(turn) < 1e-9) return node;
            return rotate({degrees(turn)}, std::move(node));
        }
        const double* n = native.v;
        const double* t = axis.v;
        double c = n[0] * t[0] + n[1] * t[1] + n[2] * t[2];
        if (c > 1.0 - 1e-12) return node;
        double about[3] = {n[1] * t[2] - n[2] * t[1], n[2] * t[0] - n[0] * t[2], n[0] * t[1] - n[1] * t[0]};
        double length = std::sqrt(about[0] * about[0] + about[1] * about[1] + about[2] * about[2]);
        if (length < 1e-9) {
            // Opposite: half a turn about any direction across the own axis.
            double other[3] = {std::abs(n[0]) < 0.9 ? 1.0 : 0.0, std::abs(n[0]) < 0.9 ? 0.0 : 1.0, 0.0};
            about[0] = n[1] * other[2] - n[2] * other[1];
            about[1] = n[2] * other[0] - n[0] * other[2];
            about[2] = n[0] * other[1] - n[1] * other[0];
            length = std::sqrt(about[0] * about[0] + about[1] * about[1] + about[2] * about[2]);
        }
        for (double& a : about) a /= length;
        return TurnedAbout(spec, about, std::acos(std::clamp(c, -1.0, 1.0)), std::move(node), form);
    }

    // A node turned by angle radians about the unit direction about: a primitive or a solid turned whole, an operation
    // working about the turned frame, its child turned into its own frame and the whole turned back.
    Form TurnedAbout(const NodeSpec& spec, const double* about, double angle, Form node, const Form& form) {
        auto rotate = [&](double radians, Form child) {
            return Form::List({Form::Symbol("rotate", form.at), Value::Number(Type::Vec3, about, form.at).ToForm(),
                               Value::Scalar(Type::Float, radians * 180.0 / std::numbers::pi, form.at).ToForm(), std::move(child)},
                              form.at);
        };
        if (spec.category == Category::Operation) {
            Form child = std::move(node.items.back());
            node.items.back() = rotate(-angle, std::move(child));
        }
        return rotate(angle, std::move(node));
    }

    // A node whose own frame, X along and Y up, is turned onto axis and up: up made square to axis first.
    Form Framed(const NodeSpec& spec, const Value& axis, const Value& up, Form node, const Form& form) {
        const double* x = axis.v;
        double along = up.v[0] * x[0] + up.v[1] * x[1] + up.v[2] * x[2];
        double y[3] = {up.v[0] - along * x[0], up.v[1] - along * x[1], up.v[2] - along * x[2]};
        double length = std::sqrt(y[0] * y[0] + y[1] * y[1] + y[2] * y[2]);
        if (length < 1e-6) Throw(ErrorKind::Limit, form, "`up` must not be along `axis`");
        for (double& c : y) c /= length;
        double z[3] = {x[1] * y[2] - x[2] * y[1], x[2] * y[0] - x[0] * y[2], x[0] * y[1] - x[1] * y[0]};
        // The rotation's columns are the new X, Y and Z; m[row][column].
        double m[3][3] = {{x[0], y[0], z[0]}, {x[1], y[1], z[1]}, {x[2], y[2], z[2]}};
        double angle = std::acos(std::clamp((m[0][0] + m[1][1] + m[2][2] - 1.0) * 0.5, -1.0, 1.0));
        if (angle < 1e-9) return node;
        double about[3] = {m[2][1] - m[1][2], m[0][2] - m[2][0], m[1][0] - m[0][1]};
        double s = std::sqrt(about[0] * about[0] + about[1] * about[1] + about[2] * about[2]);
        if (s < 1e-6) {
            // Half a turn: the axis from the diagonal, its largest component first.
            int i = m[0][0] >= m[1][1] && m[0][0] >= m[2][2] ? 0 : (m[1][1] >= m[2][2] ? 1 : 2);
            about[i] = std::sqrt(std::max(0.0, (m[i][i] + 1.0) * 0.5));
            for (int j = 0; j < 3; ++j)
                if (j != i) about[j] = m[i][j] / (2.0 * about[i]);
            s = std::sqrt(about[0] * about[0] + about[1] * about[1] + about[2] * about[2]);
        }
        for (double& a : about) a /= s;
        return TurnedAbout(spec, about, angle, std::move(node), form);
    }

    // An argument's default, read from its source and checked like a given value.
    Value Default(const ArgSpec& arg, const Location& at) {
        Form f = Read(arg.defaultSource, at.file).at(0);
        f.at = at;
        Scope empty;
        return Argument(arg, Single(Evaluate(f, empty), f), f);
    }

    // A float, or a list of them: written out, [0 0.02 0.05], or a constant vector. Each is checked as a float
    // argument; the output has the float, or a vector of them, which may be longer than a Slime vector.
    Form FloatList(const ArgSpec& spec, const Form& valueForm, const Scope& scope) {
        ArgSpec each = spec;
        each.type = ArgType::Float;
        std::vector<Form> items;
        if (valueForm.IsVector()) {
            for (const Form& item : valueForm.items) items.push_back(Argument(each, Single(Evaluate(item, scope), item), item).ToForm());
            return Form::Vector(std::move(items), valueForm.at);
        }
        Value v = Single(Evaluate(valueForm, scope), valueForm);
        if (!IsVector(v.type) || v.runtime) return Argument(each, v, valueForm).ToForm();
        for (uint32_t i = 0; i < Components(v.type); ++i)
            items.push_back(Argument(each, Value::Scalar(Type::Float, v.v[i], valueForm.at), valueForm).ToForm());
        return Form::Vector(std::move(items), valueForm.at);
    }

    // A variadic argument's points: a list of them, [[0 0] [1 0]], or one point on its own, [1 0 0].
    std::vector<std::pair<Value, const Form*>> Points(const Form& valueForm, const Scope& scope) {
        std::vector<std::pair<Value, const Form*>> points;
        bool list = valueForm.IsVector() && !valueForm.items.empty() &&
                    std::none_of(valueForm.items.begin(), valueForm.items.end(), [](const Form& f) { return f.IsNumber(); });
        if (!list) {
            points.push_back({Single(Evaluate(valueForm, scope), valueForm), &valueForm});
            return points;
        }
        for (const Form& item : valueForm.items) points.push_back({Single(Evaluate(item, scope), item), &item});
        return points;
    }

    // (paint :region r @slot shapes...), :region anywhere among the shapes: the shapes painted with the material slot,
    // all of them or, with :region, where their surface is inside r. The slot is @name, or anything that gives one,
    // (pick i @red @blue). Output as (materialize slot shape), the innermost winning, or (paint slot r shape), over what is
    // painted inside it.
    Value Paint(const Form& form, const Scope& scope) {
        const NodeSpec& spec = *FindNodes("paint")[0];
        std::optional<Value> region;
        std::optional<std::pair<Value, const Form*>> slot;
        std::vector<Value> shapes;
        auto setSlot = [&](Value v, const Form& f) {
            if (slot) Throw(ErrorKind::Argument, f, std::format("paint takes one slot, got @{} and @{}", slot->first.text, v.text));
            slot = std::make_pair(std::move(v), &f);
        };
        for (size_t i = 1; i < form.items.size(); ++i) {
            const Form& f = form.items[i];
            if (f.IsKeyword() && f.text != "region") Throw(ErrorKind::Argument, form, std::format("unknown :{}; paint takes :region", f.text));
            if (f.IsKeyword()) {
                if (region) Throw(ErrorKind::Argument, form, ":region given twice");
                if (i + 1 >= form.items.size()) Throw(ErrorKind::Argument, form, ":region without a value");
                const Form& r = form.items[++i];
                Value v = Single(Evaluate(r, scope), r);
                if (v.type == Type::Function) NoDistance(r, Type::Shape);
                if (v.type != Type::Shape) Throw(ErrorKind::Type, r, std::format("`region` expects a shape, got {}", TypeName(v.type)));
                region = std::move(v);
                continue;
            }
            // The slot and the shapes in any order, told apart by what they are: (paint @wood s) or (paint s @wood). A
            // function is a shape; anything else is meant as the slot.
            Value v = Evaluate(f, scope);
            if (IsGeometry(v.type) || v.type == Type::Copies || v.type == Type::Function) {
                Spread(std::move(v), shapes);
                continue;
            }
            if (v.type != Type::Slot) SlotArgument(v, f);
            setSlot(std::move(v), f);
        }
        if (!slot) Throw(ErrorKind::Argument, form, std::format("paint takes a material slot, such as @wood: {}", spec.usage));
        if (shapes.empty()) Throw(ErrorKind::Argument, form, std::format("paint takes shapes besides its slot: {}", spec.usage));
        Resolve(shapes, form, Type::Shape);
        for (const Value& s : shapes)
            if (s.type != Type::Shape) Throw(ErrorKind::Type, form, std::format("paint takes shapes, got a {}", TypeName(s.type)));
        Value name = SlotArgument(slot->first, *slot->second);

        Form shape = Union(shapes, form).node;
        if (region)
            return Value::Geometry(Type::Shape, Form::List({Form::Symbol("paint", form.at), name.ToForm(), region->node, std::move(shape)}, form.at));
        return Value::Geometry(Type::Shape, Form::List({Form::Symbol("materialize", form.at), name.ToForm(), std::move(shape)}, form.at));
    }

    // @wood or @rusty-iron/lid: a material slot, its material's name and, after a slash, what tells it from other slots of
    // that material.
    Value SlotValue(const Form& form) const {
        const std::string& name = form.text;
        size_t slash = name.find('/');
        auto word = [](std::string_view w) {
            return !w.empty() && std::all_of(w.begin(), w.end(), [](char c) { return std::isalnum((unsigned char)c) || c == '-' || c == '_'; });
        };
        if (!word(std::string_view(name).substr(0, slash)) || (slash != std::string::npos && !word(std::string_view(name).substr(slash + 1))))
            Throw(ErrorKind::Argument, form,
                  std::format("@{} is not a slot's name: letters, digits, - and _, and a variant after one /, as in @rusty-iron/lid", name));
        Value v;
        v.type = Type::Slot;
        v.text = name;
        v.at = form.at;
        return v;
    }

    // A node's :segments, which samples its curves that are functions: a constant int > 0, read before its other
    // keywords, which may be such curves; the default where the node takes none.
    int64_t SegmentsOption(const NodeSpec& spec, const std::vector<std::pair<const Form*, const Form*>>& keywords, const Scope& scope) {
        auto option = std::find_if(spec.options.begin(), spec.options.end(), [](const ArgSpec& o) { return o.name == "segments"; });
        if (option == spec.options.end()) return kDefaultSegments;
        for (const auto& [keyword, valueForm] : keywords)
            if (keyword->text == "segments") return (int64_t)Argument(*option, Single(Evaluate(*valueForm, scope), *valueForm), *valueForm).v[0];
        return kDefaultSegments;
    }

    Value Node(const Form& form, const Scope& scope) {
        const std::string& name = form.Head();
        if (name == "paint") return Paint(form, scope);
        if (name == "materialize") Throw(ErrorKind::Name, form, "materialize is now paint: (paint @slot ...)");
        std::vector<const NodeSpec*> specs = FindNodes(name);
        if (specs[0]->internal && name == "align") Throw(ErrorKind::Name, form, "`align` is written as :align on the node it places");
        if (specs[0]->internal) Throw(ErrorKind::Name, form, std::format("`{}` is the compiler's, never written in a file", name));
        // The copies of a for are separate shapes for a node that takes any number of them; for one that takes a
        // fixed number (extrude's profile), and for paint's region, they are one, their union.
        bool spreads = specs[0]->maxChildren == 0;
        // Optional arguments by keyword, anywhere; the required ones in order, and shapes. The keywords' values stay
        // forms until the spec is known.
        size_t requiredCount = (size_t)std::count_if(specs[0]->args.begin(), specs[0]->args.end(), [](const ArgSpec& a) { return a.required; });
        std::vector<std::pair<const Form*, const Form*>> keywords;
        std::vector<std::pair<Value, const Form*>> required;
        std::vector<Value> children;
        for (size_t i = 1; i < form.items.size(); ++i) {
            const Form& f = form.items[i];
            if (f.IsKeyword()) {
                if (i + 1 >= form.items.size()) Throw(ErrorKind::Argument, form, std::format(":{} without a value", f.text));
                for (const ArgSpec& a : specs[0]->args)
                    if (a.required && a.name == f.text)
                        Throw(ErrorKind::Argument, form, std::format("`{}` is required, so it has no keyword: {}", f.text, specs[0]->usage));
                keywords.push_back({&f, &form.items[i + 1]});
                ++i;
                continue;
            }
            // Shapes are the shapes, and so are functions; any other value fills the next required argument.
            Value v = Evaluate(f, scope);
            bool shape = IsGeometry(v.type) || v.type == Type::Copies || v.type == Type::Function;
            if (!shape && required.size() < requiredCount) {
                required.push_back({Single(std::move(v), f), &f});
                continue;
            }
            if (shape) {
                bool region = name == "paint" && children.empty();
                if (spreads && !region) Spread(std::move(v), children);
                else children.push_back(Single(std::move(v), f));
                continue;
            }
            if (specs[0]->args.size() == requiredCount && specs[0]->options.empty())
                Throw(ErrorKind::Argument, f, std::format("{} takes no arguments, got a {}", name, TypeName(v.type)));
            const std::string& first = specs[0]->args.size() == requiredCount ? specs[0]->options[0].name : specs[0]->args[requiredCount].name;
            Throw(ErrorKind::Argument, f, std::format("optional arguments have keywords: ({} :{} ...)", name, first));
        }
        if (required.size() < requiredCount)
            Throw(ErrorKind::Argument, form, std::format("{} takes its {}, with no keyword: {}", name, specs[0]->args[required.size()].name, specs[0]->usage));

        // Functions among the children: curves sampled, at :segments; where shapes or profiles go, an error.
        int64_t segments = SegmentsOption(*specs[0], keywords, scope);
        switch (specs[0]->children) {
            case Children::Curves:
                for (Value& c : children)
                    if (c.type == Type::Function) c = SampleCurve(c, segments, form);
                break;
            case Children::Profiles:
            case Children::OneProfile: Resolve(children, form, Type::Profile); break;
            case Children::Shapes: Resolve(children, form, Type::Shape); break;
            case Children::None:
                if (std::any_of(children.begin(), children.end(), [](const Value& c) { return c.type == Type::Function; }))
                    Throw(ErrorKind::Argument, form,
                          std::format("{} takes no shapes{}", name,
                                      std::any_of(specs[0]->args.begin(), specs[0]->args.end(), [](const ArgSpec& a) { return a.type == ArgType::Curve; })
                                          ? std::format(": its curve goes as :curve, ({} :curve (fn [t] ...))", name)
                                          : ""));
                break;
            default: Resolve(children, form); break;
        }

        // What the children are: shapes, profiles, or curves of one kind. A 2D curve takes an operation's profile form.
        Type kind = children.empty() ? Type::Shape : children[0].type;
        for (const Value& c : children)
            if (c.type != kind)
                Throw(ErrorKind::Type, form, IsCurve(c.type) && IsCurve(kind) ? "2D and 3D curves mixed" : "shapes, profiles and curves mixed");
        bool profiles = kind == Type::Profile;
        bool curves = IsCurve(kind);
        const NodeSpec* spec = specs[0];
        if (specs.size() > 1 && (profiles || kind == Type::Curve2)) spec = specs[1];
        if (curves && !spec->curves && spec->children != Children::Curves)
            Throw(ErrorKind::Type, form,
                  std::format("{} takes no curves: a curve has no inside, so make a profile or a shape of it first", name));
        if (!curves && !children.empty() && spec->children == Children::Curves)
            Throw(ErrorKind::Type, form, std::format("{} takes curves, got a {}", name, TypeName(kind)));
        if (curves && spec->curveKind == Type::Curve2 && kind != Type::Curve2)
            Throw(ErrorKind::Type, form, std::format("{} takes 2D curves, got a 3D one", name));

        switch (spec->children) {
            case Children::None:
                if (!children.empty()) Throw(ErrorKind::Argument, form, std::format("{} takes no shapes", name));
                break;
            case Children::Shapes:
                if (profiles) Throw(ErrorKind::Type, form, std::format("{} takes shapes, got a profile", name));
                break;
            case Children::Profiles:
            case Children::OneProfile:
                if (!children.empty() && !profiles && !curves) Throw(ErrorKind::Type, form, std::format("{} takes a profile, got a shape", name));
                break;
            case Children::Geometry:
            case Children::Curves: break;
        }
        if (children.size() < spec->minChildren)
            Throw(ErrorKind::Argument, form,
                  spec->minChildren == 1 ? std::format("{} takes {} after its arguments", name, spec->children == Children::OneProfile ? "a profile" : "shapes")
                                         : std::format("{} takes {} shapes after its arguments", name, spec->minChildren));
        if (spec->maxChildren > 0 && children.size() > spec->maxChildren)
            Throw(ErrorKind::Argument, form,
                  spec->maxChildren == 1 ? std::format("{} takes one profile", name) : std::format("{} takes {} shapes", name, spec->maxChildren));

        // The keywords: the arguments, the options, and :from and :to for the primitives placed between two points.
        std::map<std::string, Value, std::less<>> named;
        std::map<std::string, Form, std::less<>> lists;     // the float lists' output forms
        std::vector<std::pair<Value, const Form*>> points;  // the variadic argument's
        bool hasFrom = false, hasTo = false, hasPoints = false;
        for (auto& [keyword, valueForm] : keywords) {
            const std::string& key = keyword->text;
            if (named.contains(key) || lists.contains(key) || (hasPoints && key == spec->args.back().name))
                Throw(ErrorKind::Argument, form, std::format(":{} given twice", key));
            if (spec->fromTo && (key == "from" || key == "to")) {
                ArgSpec point;
                point.name = key;
                point.type = ArgType::Vec3;
                named[key] = Argument(point, Single(Evaluate(*valueForm, scope), *valueForm), *valueForm);
                (key == "from" ? hasFrom : hasTo) = true;
                continue;
            }
            if (spec->variadic && key == spec->args.back().name) {
                points = Points(*valueForm, scope);
                hasPoints = true;
                continue;
            }
            auto match = [&](const ArgSpec& a) { return a.name == key; };
            const ArgSpec* found = spec->axis && key == "axis" ? &*spec->axis : nullptr;
            if (spec->up && key == "up") found = &*spec->up;
            if (spec->align && key == "align") found = &*spec->align;
            if (auto a = std::find_if(spec->args.begin(), spec->args.end(), match); a != spec->args.end()) found = &*a;
            if (auto o = std::find_if(spec->options.begin(), spec->options.end(), match); o != spec->options.end()) found = &*o;
            if (found && found->required)
                Throw(ErrorKind::Argument, form, std::format("`{}` is required, so it has no keyword: {}", key, spec->usage));
            if (!found && name == "displace" && key == "frequency")
                Throw(ErrorKind::Argument, form,
                      "displace moves the surface by a volume now, (displace :volume \"rust_spread\" :amplitude -0.001 ...); "
                      "its sine waves are ripple: (ripple :amplitude 0.01 :frequency 10 ...)");
            if (!found) {
                std::string known;
                for (const ArgSpec& a : spec->args)
                    if (!a.required) known += (known.empty() ? " :" : ", :") + a.name;
                for (const ArgSpec& o : spec->options) known += (known.empty() ? " :" : ", :") + o.name;
                if (spec->axis) known += known.empty() ? " :axis" : ", :axis";
                if (spec->up) known += ", :up";
                if (spec->align) known += known.empty() ? " :align" : ", :align";
                if (spec->fromTo) known += known.empty() ? " :from, :to" : ", :from, :to";
                Throw(ErrorKind::Argument, form,
                      std::format("unknown :{}; {} takes{}", key, name, known.empty() ? " no keywords" : known));
            }
            if (found->type == ArgType::FloatList) {
                lists[key] = FloatList(*found, *valueForm, scope);
                continue;
            }
            if (found->type == ArgType::Curve) {
                Value curve = Single(Evaluate(*valueForm, scope), *valueForm);
                if (curve.type == Type::Function) curve = SampleCurve(curve, segments, *valueForm);
                named[key] = Argument(*found, std::move(curve), *valueForm);
                continue;
            }
            named[key] = Argument(*found, Single(Evaluate(*valueForm, scope), *valueForm), *valueForm);
        }
        // The required arguments, in order; a slot as its name.
        for (size_t a = 0, r = 0; a < spec->args.size(); ++a) {
            const ArgSpec& arg = spec->args[a];
            if (!arg.required) continue;
            auto& [v, f] = required[r++];
            named[arg.name] = arg.type == ArgType::Slot ? SlotArgument(v, *f) : Argument(arg, std::move(v), *f);
        }
        if (hasFrom != hasTo) Throw(ErrorKind::Argument, form, ":from and :to go together");
        if (name == "displace") {
            const std::string volume = named.contains("volume") ? named.at("volume").text : "";
            if (volume.empty())
                Throw(ErrorKind::Argument, form,
                      "displace takes :volume, a volume's name: (displace :volume \"rust_spread\" :amplitude -0.001 ...)");
            if (!std::all_of(volume.begin(), volume.end(), [](unsigned char c) { return std::isalnum(c) || c == '_' || c == '-'; }))
                Throw(ErrorKind::Argument, form, std::format("a volume's name is letters, digits, '_' and '-': \"{}\"", volume));
        }
        if (hasFrom && named.contains(spec->args.back().name))
            Throw(ErrorKind::Argument, form, std::format(":from and :to replace :{}", spec->args.back().name));
        if (hasFrom && named.contains("axis")) Throw(ErrorKind::Argument, form, ":from and :to place it: no :axis with them");
        if (hasFrom && named.contains("align")) Throw(ErrorKind::Argument, form, ":from and :to place it: no :align with them");
        if (const Value* align = named.contains("align") && named.at("align").IsConstant() ? &named.at("align") : nullptr)
            for (uint32_t i = 0; i < Components(align->type); ++i)
                if (align->v[i] < -1.0 || align->v[i] > 1.0)
                    Throw(ErrorKind::Limit, form, std::format("`align` is -1 to 1 on each axis, got {}", PrintNumber(align->v[i])));

        // The output: the arguments by position, given or by default; with :from and :to, the height is left out.
        std::vector<Form> items = {Form::Symbol(name, form.at)};
        Type pointType = Type::Vec2;  // a curve's points
        size_t count = spec->args.size() - (hasFrom ? 1 : 0);
        for (size_t i = 0; i < count; ++i) {
            const ArgSpec& arg = spec->args[i];
            if (spec->variadic && i + 1 == spec->args.size()) {
                if (!hasPoints) {
                    Form list = Read(arg.defaultSource, form.at.file).at(0);
                    for (Form& item : list.items) item.at = form.at;
                    Scope empty;
                    points = Points(list, empty);
                    for (auto& point : points) point.second = &form;  // the default's forms die with list
                }
                if (points.size() < spec->minVariadic)
                    Throw(ErrorKind::Argument, form, std::format("{} takes at least {} {}", name, spec->minVariadic, arg.name));
                // A curve's points are all of one kind, and a bezier's alternate anchors and controls.
                if (spec->category == Category::Curve) {
                    pointType = points[0].first.type;
                    for (auto& [v, f] : points)
                        if (v.type != pointType) Throw(ErrorKind::Type, *f, "a curve's points are all vec2 or all vec3");
                    bool isClosed = named.contains("closed") && named.at("closed").v[0] != 0.0;
                    if (name == "bezier" && points.size() % 2 == (isClosed ? 1u : 0u))
                        Throw(ErrorKind::Argument, form,
                              isClosed ? "a closed bezier takes an even number of points: anchor, control, ... control"
                                       : "a bezier takes an odd number of points: anchor, control, anchor, ... anchor");
                }
                for (auto& [v, f] : points) items.push_back(Argument(arg, v, *f).ToForm());
                continue;
            }
            if (auto list = lists.find(arg.name); list != lists.end()) {
                items.push_back(list->second);
                continue;
            }
            if (arg.type == ArgType::FloatList) {
                Form f = Read(arg.defaultSource, form.at.file).at(0);
                f.at = form.at;
                Scope empty;
                items.push_back(lists[arg.name] = FloatList(arg, f, empty));
                continue;
            }
            auto it = named.find(arg.name);
            if (it == named.end()) it = named.emplace(arg.name, Default(arg, form.at)).first;
            items.push_back(it->second.ToForm());
        }
        // A list gives one per point, or one per profile, from 0 to 1 and rising; an empty one is spaced evenly.
        for (const auto& [key, list] : lists) {
            if (!list.IsVector()) continue;
            if (spec->variadic) {
                if (list.items.size() != points.size())
                    Throw(ErrorKind::Argument, form,
                          std::format("`{}` gives one per point: {} points, {} given", key, points.size(), list.items.size()));
                continue;
            }
            if (list.items.empty()) continue;
            if (list.items.size() != children.size())
                Throw(ErrorKind::Argument, form,
                      std::format("`{}` gives one per profile: {} profiles, {} given", key, children.size(), list.items.size()));
            for (size_t i = 0; i < list.items.size(); ++i) {
                const Form& f = list.items[i];
                if (!f.IsNumber()) continue;
                if (f.number > 1.0) Throw(ErrorKind::Limit, f, std::format("`{}` is a fraction, 0 to 1, got {}", key, PrintNumber(f.number)));
                if (i > 0 && list.items[i - 1].IsNumber() && f.number <= list.items[i - 1].number)
                    Throw(ErrorKind::Limit, f, std::format("`{}` rises from one profile to the next", key));
            }
        }
        CrossCheck(*spec, named, form);

        // Every option written out, with its default where it was left out, but :segments, which sampled the curves
        // already; then :from and :to.
        for (const ArgSpec& o : spec->options) {
            if (o.name == "segments") continue;
            items.push_back(Form::Keyword(o.name, form.at));
            auto it = named.find(o.name);
            items.push_back(it != named.end() ? it->second.ToForm() : Default(o, form.at).ToForm());
        }
        if (hasFrom) {
            items.push_back(Form::Keyword("from", form.at));
            items.push_back(named["from"].ToForm());
            items.push_back(Form::Keyword("to", form.at));
            items.push_back(named["to"].ToForm());
        }

        // An operation that takes one thing has one child: the union of what it was given.
        if (spec->single && children.size() > 1) {
            items.push_back(Union(children, form).node);
        } else if (name == "paint" && children.size() > 2) {
            // A paint's region, then the union of the shapes it paints.
            items.push_back(children[0].node);
            items.push_back(Union({children.begin() + 1, children.end()}, form).node);
        } else {
            for (const Value& c : children) items.push_back(c.node);
        }
        Type type = spec->MakesProfile(profiles) ? Type::Profile : Type::Shape;
        if (spec->category == Category::Curve) type = pointType == Type::Vec3 ? Type::Curve3 : Type::Curve2;
        else if (spec->category == Category::Solid) type = spec->makes;
        else if (curves) type = kind;
        Form node = Form::List(std::move(items), form.at);
        if (spec->up) {
            if (named.contains("axis") || named.contains("up"))
                node = Framed(*spec, named.contains("axis") ? named.at("axis") : Default(*spec->axis, form.at),
                              named.contains("up") ? named.at("up") : Default(*spec->up, form.at), std::move(node), form);
        } else if (auto axis = named.find("axis"); spec->axis && axis != named.end()) {
            node = Turned(*spec, axis->second, std::move(node), form);
        }
        if (warnings && (spec->name == "repeat" || spec->name == "repeat-polar")) CheckFolds(node);
        // :align places the node, turned by :axis, by its box; all 0 leaves it in the middle, as it is.
        if (auto align = named.find("align"); align != named.end()) {
            const Value& v = align->second;
            bool middle = v.IsConstant() && std::all_of(v.v, v.v + Components(v.type), [](double c) { return c == 0.0; });
            if (!middle) node = Form::List({Form::Symbol("align", form.at), v.ToForm(), std::move(node)}, form.at);
        }
        return Value::Geometry(type, std::move(node));
    }
};

}  // namespace

Form Evaluate(const std::string& path, const FileReader& read, std::vector<Warning>* warnings) {
    Evaluator evaluator(read);
    evaluator.warnings = warnings;
    return evaluator.Run(path, false);
}

Form EvaluateMaterial(const std::string& path, const FileReader& read, std::vector<Warning>* warnings) {
    Evaluator evaluator(read);
    evaluator.warnings = warnings;
    return evaluator.Run(path, true);
}

bool IsMaterialFile(const std::string& path) {
    std::error_code error;
    std::filesystem::path file = std::filesystem::absolute(path, error);
    if (file.extension() != ".slime") return false;
    for (std::filesystem::path folder = file.parent_path(); !folder.empty() && folder != folder.parent_path(); folder = folder.parent_path())
        if (folder.filename() == "materials") return true;
    return false;
}

std::string MaterialFileStem(const std::string& slot) {
    std::string stem = slot.substr(0, slot.find('/'));
    std::replace(stem.begin(), stem.end(), '-', '_');
    return stem;
}

}  // namespace slime
