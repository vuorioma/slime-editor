#include "seal/Evaluator.h"

#include "seal/Builtins.h"
#include "seal/Error.h"
#include "seal/Math.h"
#include "seal/Printer.h"
#include "seal/Reader.h"
#include "seal/Value.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <format>
#include <fstream>
#include <iterator>
#include <map>
#include <numbers>
#include <optional>

namespace seal {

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

// A defshape, a defprofile, a defcurve or a defproxy.
struct ShapeDef {
    std::string name;
    Type type = Type::Shape;  // what its body must be: a shape, a profile, or a curve (Curve3 for either kind)
    std::vector<Param> params;
    std::vector<Form> body;
    Location at;
};

// A def or a defconst: evaluated the first time it is used, in no scope but the file's. A defconst's value is its
// default, a constant, unless the evaluation sets it.
struct ValueDef {
    Form form;
    Location at;
    std::optional<Value> value;
    bool evaluating = false;
    bool isConst = false;
    std::optional<Form> override;  // a defconst's value from the evaluation
};

// The names a form sees: let and for bindings and a defshape's parameters, innermost first. A helper's scope does
// not see its caller's.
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

bool IsNodeName(std::string_view name) { return !FindNodes(name).empty(); }
bool IsSpecialForm(std::string_view name) {
    return name == "defshape" || name == "defproxy" || name == "def" || name == "defconst" || name == "let" ||
           name == "for" ||
           name == "if" || name == "pick" || name == "range";
}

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

std::string MainName(const std::string& path) {
    std::string stem = std::filesystem::path(path).stem().string();
    std::replace(stem.begin(), stem.end(), '_', '-');
    return stem;
}


class Evaluator {
public:
    explicit Evaluator(const FileReader& read) : m_read(read) {}

    std::vector<Warning>* warnings = nullptr;  // where the warnings go, when anywhere

    Form Run(const std::string& path, const Constants& constants) {
        for (const Form& form : Read(m_read(path), path)) Define(form);
        CheckProxies();
        std::string name = MainName(path);
        auto main = m_shapes.find(name);
        if (main == m_shapes.end())
            throw Error(ErrorKind::Name, {path}, std::format("the file has no main shape: a defshape named {}", name));
        if (main->second.type != Type::Shape)
            throw Error(ErrorKind::Definition, main->second.at, std::format("the main shape {} must be a defshape", name));
        // The defconsts set. Each is checked now, used or not; those that differ from their
        // default are listed in the output.
        std::vector<Form> changed;
        for (const auto& [constName, value] : constants) {
            auto def = m_values.find(constName);
            if (def == m_values.end() || !def->second.isConst)
                throw Error(ErrorKind::Name, {path}, std::format("the file has no defconst {}", constName));
            Form use = Form::Symbol(constName, def->second.at);
            Value standard = ConstDefault(def->second, use);
            def->second.override = value;
            Value set = DefValue(def->second, use);
            if (Print(set.ToForm(), 1000000) != Print(standard.ToForm(), 1000000))
                changed.push_back(Form::List({Form::Symbol(constName, def->second.at), set.ToForm()}, def->second.at));
        }
        // Every const's default is checked, used or not.
        for (auto& [constName, def] : m_values)
            if (def.isConst) DefValue(def, Form::Symbol(constName, def.at));
        Form output = EvaluateMain(main->second);
        if (warnings && output.items.size() > 3) CheckSplits(output.items[3], true, name);
        if (!changed.empty()) {
            changed.insert(changed.begin(), Form::Symbol("constants", output.at));
            output.items.push_back(Form::List(std::move(changed), output.at));
        }
        return output;
    }

private:
    const FileReader& m_read;
    std::map<std::string, ShapeDef, std::less<>> m_shapes;
    std::map<std::string, ShapeDef, std::less<>> m_proxies;
    std::map<std::string, ValueDef, std::less<>> m_values;
    std::map<std::string, Location, std::less<>> m_defined;  // every top-level name, where it is defined
    std::vector<std::string> m_calls;  // the defshapes being evaluated, outermost first

    // --- Errors

    void Warn(const Form& form, const std::string& message, const std::string& shape) const {
        if (warnings) warnings->push_back({form.at, message, shape, PrintShort(form)});
    }

    // --- Warnings: what compiles but may not do what it seems to.

    // Splits where they make no parts: anywhere but directly under the shape, a union, another split, or an operation
    // that takes one thing and carries over to each part (all but skin).
    void CheckSplits(const Form& node, bool parts, const std::string& shape) const {
        if (!node.IsList()) return;
        const std::string& h = node.Head();
        std::vector<const NodeSpec*> specs = h.empty() ? std::vector<const NodeSpec*>{} : FindNodes(h);
        if (specs.empty()) return;
        if (h == "split" && !parts)
            Warn(node,
                 "this split makes no parts here, only a plain union: a split makes parts directly under the shape, a "
                 "union, another split, or an operation that takes one thing (but skin)",
                 shape);
        size_t geometry = 0;
        for (size_t i = 1; i < node.items.size(); ++i)
            if (node.items[i].IsList() && !node.items[i].Head().empty() && !FindNodes(node.items[i].Head()).empty()) ++geometry;
        bool keep = h == "split" || h == "union" || (specs[0]->single && h != "skin" && geometry == 1);
        for (size_t i = 1; i < node.items.size(); ++i) CheckSplits(node.items[i], parts && keep, shape);
    }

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

    std::vector<Param> Params(const Form& vector, const Form& form, bool proxy) {
        if (!vector.IsVector()) Throw(ErrorKind::Argument, form, "the parameters go in a vector after the name: [a (b 0.5)]");
        std::vector<Param> params;
        for (const Form& p : vector.items) {
            Param param;
            param.at = p.at;
            if (p.IsSymbol()) {
                param.name = p.text;
            } else if (p.IsList() && p.items.size() == 2 && p.items[0].IsSymbol() && !proxy) {
                param.name = p.items[0].text;
                param.defaultValue = p.items[1];
            } else {
                Throw(ErrorKind::Argument, p, proxy ? "a defproxy's parameters are names, with no defaults"
                                                     : "a parameter is a name, or a name and its default: (radius 0.05)");
            }
            for (const Param& other : params)
                if (other.name == param.name) Throw(ErrorKind::Name, p, std::format("parameter `{}` is listed twice", param.name));
            params.push_back(std::move(param));
        }
        return params;
    }

    void Define(const Form& form) {
        const std::string& head = form.Head();
        if (head == "def" || head == "defconst") {
            if (form.items.size() != 3)
                Throw(ErrorKind::Argument, form, std::format("{} takes a name and a value: ({} name value)", head, head));
            Name(form.items[1], form);
            ValueDef def{form.items[2], form.at};
            def.isConst = head == "defconst";
            m_values[form.items[1].text] = std::move(def);
            return;
        }
        if (head == "defshape" || head == "defprofile" || head == "defcurve" || head == "defproxy") {
            bool proxy = head == "defproxy";
            if (form.items.size() < 4)
                Throw(ErrorKind::Argument, form, std::format("{} takes a name, a parameter vector and a body", head));
            ShapeDef def;
            def.at = form.at;
            if (!form.items[1].IsSymbol()) Throw(ErrorKind::Argument, form, "a definition's name must be a name");
            def.name = form.items[1].text;
            def.type = head == "defprofile" ? Type::Profile : head == "defcurve" ? Type::Curve3 : Type::Shape;
            def.params = Params(form.items[2], form, proxy);
            size_t first = 3;
            // A string first, with a body after it, is the documentation.
            if (!proxy && form.items[3].kind == FormKind::String && form.items.size() > 4) first = 4;
            def.body.assign(form.items.begin() + (ptrdiff_t)first, form.items.end());
            if (proxy) {
                if (m_proxies.contains(def.name)) Throw(ErrorKind::Name, form, std::format("`{}` has two defproxy", def.name));
                m_proxies[def.name] = std::move(def);
            } else {
                Name(form.items[1], form);
                m_shapes[def.name] = std::move(def);
            }
            return;
        }
        Throw(ErrorKind::Argument, form, "only defshape, defprofile, defcurve, defproxy, def and defconst go at the top level of a file");
    }

    void CheckProxies() const {
        for (const auto& [name, proxy] : m_proxies) {
            auto shape = m_shapes.find(name);
            if (shape == m_shapes.end())
                throw Error(ErrorKind::Definition, proxy.at, std::format("defproxy {} has no defshape {}", name, name));
            bool same = shape->second.params.size() == proxy.params.size();
            for (size_t i = 0; same && i < proxy.params.size(); ++i) same = shape->second.params[i].name == proxy.params[i].name;
            if (!same)
                throw Error(ErrorKind::Definition, proxy.at,
                            std::format("defproxy {} must list the parameters of its defshape, in the same order", name));
        }
    }

    // --- The main shape

    Form EvaluateMain(const ShapeDef& main) {
        m_calls.push_back(main.name);
        Scope scope;
        std::vector<Form> params = {Form::Symbol("params", main.at)};
        for (const Param& p : main.params) {
            if (!p.defaultValue) {
                // Without a default, a main shape's parameter is a bone.
                Value bone = Value::Geometry(Type::Bone, Form::Symbol(p.name, p.at));
                scope.names[p.name] = bone;
                params.push_back(Form::Symbol(p.name, p.at));
                continue;
            }
            Scope empty;
            Value v = Single(Evaluate(*p.defaultValue, empty), *p.defaultValue);
            if (!v.IsConstant())
                Throw(ErrorKind::Type, *p.defaultValue,
                      std::format("a main shape's parameter takes a number, vector or bool as its default, got {}", TypeName(v.type)));
            scope.names[p.name] = Value::Runtime(v.type, Form::Symbol(p.name, p.at));
            params.push_back(Form::List({Form::Symbol(p.name, p.at), v.ToForm()}, p.at));
        }

        Form mainForm = Form::List({Form::Symbol("defshape", main.at), Form::Symbol(main.name, main.at)}, main.at);
        Value body = Body(main.body, scope, mainForm);
        if (body.type == Type::Profile) Throw(ErrorKind::Type, mainForm, "the main shape is a profile: make it 3D with extrude or revolve");
        if (body.type != Type::Shape)
            Throw(ErrorKind::Type, mainForm, std::format("the main shape is a {}: make a shape of it, with wire or sweep", TypeName(body.type)));
        CheckBones(body.node, false);

        std::vector<Form> output = {Form::Symbol("shape", main.at), Form::String(main.name, main.at),
                                    Form::List(std::move(params), main.at), body.node};
        auto proxy = m_proxies.find(main.name);
        if (proxy != m_proxies.end()) {
            Value stand = Body(proxy->second.body, scope, mainForm);
            if (stand.type != Type::Shape) Throw(ErrorKind::Type, mainForm, "the defproxy is a profile");
            output.push_back(Form::List({Form::Symbol("proxy", proxy->second.at), stand.node}, proxy->second.at));
        }
        m_calls.pop_back();
        return Form::List(std::move(output), main.at);
    }

    // No on-bone inside an operation that moves space.
    void CheckBones(const Form& node, bool moved) const {
        const std::string& head = node.Head();
        if (head == "if") {
            CheckBones(node.items[2], moved);
            CheckBones(node.items[3], moved);
            return;
        }
        std::vector<const NodeSpec*> specs = FindNodes(head);
        if (specs.empty()) return;
        const NodeSpec& spec = *specs[0];
        if (head == "on-bone" && moved)
            throw Error(ErrorKind::Argument, node.at, "on-bone inside an operation that moves space: none goes around it",
                        m_calls.back(), PrintShort(node));
        bool childMoved = moved || spec.kind == Kind::MovesSpace;
        for (const Form& item : node.items)
            if (item.IsList() && (IsNodeName(item.Head()) || item.Head() == "if")) CheckBones(item, childMoved);
    }

    // --- Evaluation

    // A single value: the copies of a for as their union.
    Value Single(Value v, const Form& form) const {
        if (v.type != Type::Copies) return v;
        if (v.copies.empty()) Throw(ErrorKind::Argument, form, "a for with no copies where a shape goes");
        return Union(v.copies, form);
    }

    // The union of shapes or profiles, all of one kind; one is itself.
    Value Union(const std::vector<Value>& values, const Form& form) const {
        if (values.empty()) Throw(ErrorKind::Argument, form, "no shapes");
        Type type = values[0].type;
        for (const Value& v : values) {
            if (!IsGeometry(v.type))
                Throw(ErrorKind::Type, form, std::format("a list of shapes holds a {}", TypeName(v.type)));
            if (v.type != type) Throw(ErrorKind::Type, form, "shapes, profiles and curves mixed");
        }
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

    // A defshape's or let's body: the union of its forms.
    Value Body(const std::vector<Form>& forms, const Scope& scope, const Form& form) {
        std::vector<Value> values;
        for (const Form& f : forms) {
            Value v = Evaluate(f, scope);
            if (!IsGeometry(v.type) && v.type != Type::Copies)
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
            case FormKind::Keyword: Throw(ErrorKind::Argument, form, "a keyword where a value goes");
            case FormKind::Symbol: return Lookup(form, scope);
            case FormKind::Vector: return VectorLiteral(form, scope);
            case FormKind::List: return Call(form, scope);
        }
        return {};
    }

    Value Lookup(const Form& form, const Scope& scope) {
        if (const Value* v = scope.Find(form.text)) return *v;
        auto def = m_values.find(form.text);
        if (def != m_values.end()) return DefValue(def->second, form);
        if (form.text == "pi") return Value::Scalar(Type::Float, std::numbers::pi, form.at);
        if (IsNodeName(form.text) || IsMathFunction(form.text) || m_shapes.contains(form.text))
            Throw(ErrorKind::Type, form, std::format("`{}` is called, not used as a value: ({} ...)", form.text, form.text));
        Throw(ErrorKind::Name, form, std::format("unknown `{}`{}", form.text, Suggest(form.text, scope)));
    }

    Value DefValue(ValueDef& def, const Form& use) {
        if (def.value) return *def.value;
        Value v = def.isConst ? ConstValue(def, use) : Unscoped(def, use);
        if (IsGeometry(v.type) || v.type == Type::Copies)
            throw Error(ErrorKind::Type, def.form.at,
                        std::format("def {} holds a number, vector, bool or string, got a {}: a shape goes in a defshape, a "
                                    "profile in a defprofile, a curve in a defcurve",
                                    use.text, v.type == Type::Copies ? "shape" : TypeName(v.type)));
        def.value = v;
        return v;
    }

    // A def's value: evaluated in no defshape and no scope but the file's.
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

    // A defconst's default: a constant number, vector or bool.
    Value ConstDefault(ValueDef& def, const Form& use) {
        Value v = Unscoped(def, use);
        if (!v.IsConstant())
            throw Error(ErrorKind::Type, def.form.at,
                        std::format("defconst {} takes a number, vector or bool as its default, got {}", use.text,
                                    v.runtime ? "a run-time value" : TypeName(v.type)));
        return v;
    }

    // A defconst's value: its default, or the value set for it, of the default's type.
    Value ConstValue(ValueDef& def, const Form& use) {
        Value standard = ConstDefault(def, use);
        if (!def.override) return standard;
        const Form& set = *def.override;
        auto wrong = [&]() -> Value {
            throw Error(ErrorKind::Type, def.at, std::format("defconst {} is a {}, set to {}", use.text, TypeName(standard.type), PrintShort(set)));
        };
        switch (standard.type) {
            case Type::Bool:
                if (set.kind == FormKind::Bool) return Value::Scalar(Type::Bool, set.number, def.at);
                if (set.kind == FormKind::Int && (set.number == 0.0 || set.number == 1.0)) return Value::Scalar(Type::Bool, set.number, def.at);
                return wrong();
            case Type::Int:
                if (set.kind != FormKind::Int) return wrong();
                return Value::Scalar(Type::Int, set.number, def.at);
            case Type::Float:
                if (!set.IsNumber()) return wrong();
                return Value::Scalar(Type::Float, set.number, def.at);
            default: {
                if (!set.IsVector() || set.items.size() != Components(standard.type)) return wrong();
                double v[4] = {};
                for (size_t i = 0; i < set.items.size(); ++i) {
                    if (!set.items[i].IsNumber()) return wrong();
                    v[i] = set.items[i].number;
                }
                return Value::Number(standard.type, v, def.at);
            }
        }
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
        if (!headForm.IsSymbol()) return BareUnion(form, scope);
        const std::string& head = headForm.text;
        if (head == "defshape" || head == "defproxy" || head == "def" || head == "defconst")
            Throw(ErrorKind::Argument, form, std::format("{} goes only at the top level of a file", head));
        if (head == "let") return Let(form, scope);
        if (head == "for") return For(form, scope);
        if (head == "if") return If(form, scope);
        if (head == "pick") return Pick(form, scope);
        if (head == "range") Throw(ErrorKind::Argument, form, "range goes only in a for: (for [i (range 3)] ...)");
        if (IsMathFunction(head)) {
            std::vector<Value> args;
            for (size_t i = 1; i < form.items.size(); ++i) {
                if (form.items[i].IsKeyword()) Throw(ErrorKind::Argument, form, std::format("{} takes no keywords", head));
                args.push_back(Single(Evaluate(form.items[i], scope), form.items[i]));
            }
            return Math(head, args, form);
        }
        if (IsNodeName(head)) return Node(form, scope);
        auto shape = m_shapes.find(head);
        if (shape != m_shapes.end()) return Helper(shape->second, form, scope);
        if (scope.Find(head) || m_values.contains(head)) return BareUnion(form, scope);
        Throw(ErrorKind::Name, headForm, std::format("unknown `{}`{}", head, Suggest(head, scope)));
    }

    Value BareUnion(const Form& form, const Scope& scope) {
        std::vector<Value> values;
        for (const Form& f : form.items) {
            if (f.IsKeyword()) Throw(ErrorKind::Argument, form, "a keyword in a list of shapes");
            Spread(Evaluate(f, scope), values);
        }
        for (size_t i = 0; i < values.size(); ++i)
            if (!IsGeometry(values[i].type))
                Throw(ErrorKind::Type, form,
                      std::format("a list of shapes holds a {}: a call starts with a name", TypeName(values[i].type)));
        return Union(values, form);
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
        Type type = a.type;
        bool numbers = (a.type == Type::Int || a.type == Type::Float) && (b.type == Type::Int || b.type == Type::Float);
        if (numbers) type = a.type == Type::Int && b.type == Type::Int ? Type::Int : Type::Float;
        else if (a.type != b.type)
            Throw(ErrorKind::Type, form, std::format("if's branches are a {} and a {}", TypeName(a.type), TypeName(b.type)));
        if (type == Type::String || type == Type::Bone) Throw(ErrorKind::Type, form, "a run-time if picks numbers, vectors, bools or shapes");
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

    // --- Helpers

    Value Helper(const ShapeDef& def, const Form& form, const Scope& callerScope) {
        if (std::find(m_calls.begin(), m_calls.end(), def.name) != m_calls.end())
            Throw(ErrorKind::Definition, form, std::format("`{}` calls itself", def.name));
        // A helper's parameters all have defaults; a call names the ones it sets.
        for (const Param& p : def.params)
            if (!p.defaultValue)
                Throw(ErrorKind::Definition, form,
                      std::format("{}'s parameter `{}` needs a default: ({} value)", def.name, p.name, p.name));
        std::map<std::string, std::pair<Value, const Form*>, std::less<>> keywords;
        for (size_t i = 1; i < form.items.size(); ++i) {
            const Form& f = form.items[i];
            if (!f.IsKeyword()) {
                Throw(ErrorKind::Argument, f,
                      def.params.empty() ? std::format("{} takes no arguments", def.name)
                                         : std::format("arguments are named: ({} :{} ...)", def.name, def.params[0].name));
            }
            if (i + 1 >= form.items.size()) Throw(ErrorKind::Argument, form, std::format(":{} without a value", f.text));
            if (keywords.contains(f.text)) Throw(ErrorKind::Argument, form, std::format(":{} given twice", f.text));
            keywords.emplace(f.text, std::make_pair(Single(Evaluate(form.items[i + 1], callerScope), form.items[i + 1]), &f));
            ++i;
        }
        for (const auto& [name, value] : keywords)
            if (std::none_of(def.params.begin(), def.params.end(), [&](const Param& p) { return p.name == name; })) {
                std::string known;
                for (const Param& p : def.params) known += (known.empty() ? " :" : ", :") + p.name;
                Throw(ErrorKind::Argument, form,
                      std::format("unknown :{}; {} takes{}", name, def.name, known.empty() ? " no arguments" : known));
            }
        Scope scope;
        m_calls.push_back(def.name);
        for (const Param& p : def.params) {
            auto given = keywords.find(p.name);
            scope.names[p.name] = given != keywords.end() ? given->second.first : Single(Evaluate(*p.defaultValue, scope), *p.defaultValue);
        }
        Value body = Body(def.body, scope, form);
        m_calls.pop_back();
        bool fits = def.type == Type::Curve3 ? IsCurve(body.type) : body.type == def.type;
        if (!fits) {
            auto definition = [](Type t) { return t == Type::Profile ? "defprofile" : IsCurve(t) ? "defcurve" : "defshape"; };
            Throw(ErrorKind::Type, form,
                  std::format("{} is a {} but its body is a {}: define it with {}", def.name, definition(def.type),
                              TypeName(body.type), definition(body.type)));
        }
        return body;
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
            case ArgType::Bone: return value == Type::Bone;
            case ArgType::Bool: return value == Type::Bool;
            case ArgType::Point: return value == Type::Vec2 || value == Type::Vec3;
            case ArgType::Curve: return IsCurve(value);
            case ArgType::FloatList: return value == Type::Float || value == Type::Int;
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
    // argument; the output has the float, or a vector of them, which may be longer than a SEAL vector.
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

    Value Node(const Form& form, const Scope& scope) {
        const std::string& name = form.Head();
        std::vector<const NodeSpec*> specs = FindNodes(name);
        if (specs[0]->internal) Throw(ErrorKind::Name, form, std::format("`{0}` is written as :{0} on the node it places", name));
        // The copies of a for are separate shapes for a node that takes any number of them; for one that takes a
        // fixed number (paint's region, extrude's profile), they are one, their union.
        bool spreads = specs[0]->maxChildren == 0;
        // Arguments by keyword, then shapes. The values stay forms until the spec is known.
        std::vector<std::pair<const Form*, const Form*>> keywords;
        std::vector<Value> children;
        for (size_t i = 1; i < form.items.size(); ++i) {
            const Form& f = form.items[i];
            if (f.IsKeyword()) {
                if (i + 1 >= form.items.size()) Throw(ErrorKind::Argument, form, std::format(":{} without a value", f.text));
                if (!children.empty()) Throw(ErrorKind::Argument, form, std::format(":{} after the shapes: keywords go before them", f.text));
                keywords.push_back({&f, &form.items[i + 1]});
                ++i;
                continue;
            }
            Value v = Evaluate(f, scope);
            if (IsGeometry(v.type) || v.type == Type::Copies) {
                if (spreads) Spread(std::move(v), children);
                else children.push_back(Single(std::move(v), f));
                continue;
            }
            if (specs[0]->args.empty() && specs[0]->options.empty())
                Throw(ErrorKind::Argument, f, std::format("{} takes no arguments, got a {}", name, TypeName(v.type)));
            const std::string& first = specs[0]->args.empty() ? specs[0]->options[0].name : specs[0]->args[0].name;
            Throw(ErrorKind::Argument, f, std::format("arguments are named: ({} :{} ...)", name, first));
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
            if (!found) {
                std::string known;
                for (const ArgSpec& a : spec->args) known += (known.empty() ? " :" : ", :") + a.name;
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
            named[key] = Argument(*found, Single(Evaluate(*valueForm, scope), *valueForm), *valueForm);
        }
        if (hasFrom != hasTo) Throw(ErrorKind::Argument, form, ":from and :to go together");
        if (hasFrom && named.contains(spec->args.back().name))
            Throw(ErrorKind::Argument, form, std::format(":from and :to replace :{}", spec->args.back().name));
        if (hasFrom && named.contains("axis")) Throw(ErrorKind::Argument, form, ":from and :to place it: no :axis with them");
        if (hasFrom && named.contains("align")) Throw(ErrorKind::Argument, form, ":from and :to place it: no :align with them");
        if (const Value* align = named.contains("align") && named.at("align").IsConstant() ? &named.at("align") : nullptr)
            for (uint32_t i = 0; i < Components(align->type); ++i)
                if (align->v[i] < -1.0 || align->v[i] > 1.0)
                    Throw(ErrorKind::Limit, form, std::format("`align` is -1 to 1 on each axis, got {}", PrintNumber(align->v[i])));

        // A bone left out: no bone, so the shapes stay put.
        if (spec->name == "on-bone" && !named.contains("b")) return Union(children, form);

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

        // Every option written out, with its default where it was left out; then :from and :to.
        for (const ArgSpec& o : spec->options) {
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

Form Evaluate(const std::string& path, const FileReader& read, const Constants& constants, std::vector<Warning>* warnings) {
    Evaluator evaluator(read);
    evaluator.warnings = warnings;
    return evaluator.Run(path, constants);
}

}  // namespace seal
