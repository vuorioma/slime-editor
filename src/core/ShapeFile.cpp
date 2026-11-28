#include "core/ShapeFile.h"

#include <algorithm>
#include <charconv>
#include <cmath>
#include <format>
#include <fstream>
#include <functional>
#include <iterator>
#include <unordered_map>
#include <variant>

// One expression: a number, a $parameter, a name or a list, with where it starts.
struct ShapeFile::Expr {
    enum class Kind { Number, Param, Symbol, List };
    Kind kind = Kind::Number;
    float number = 0;
    std::string text;  // a parameter's name without the $, or a symbol
    std::vector<Expr> items;
    uint32_t line = 0;
    uint32_t column = 0;
};

ShapeFileError::ShapeFileError(std::string file, uint32_t line, uint32_t column, const std::string& message)
    : std::runtime_error(line ? std::format("{}:{}:{}: {}", file, line, column, message) : std::format("{}: {}", file, message)),
      file(std::move(file)), line(line), column(column) {}

namespace {

using Expr = ShapeFile::Expr;

bool IsDelimiter(char c) { return c == '(' || c == ')' || c == ';' || c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

bool IsNameStart(char c) { return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_'; }
bool IsNameChar(char c) { return IsNameStart(c) || (c >= '0' && c <= '9') || c == '-'; }

// Reads the text into its top-level expressions.
class Parser {
public:
    Parser(std::string_view text, const std::string& name) : m_text(text), m_name(name) {}

    std::vector<Expr> Forms() {
        std::vector<Expr> forms;
        for (SkipSpace(); m_pos < m_text.size(); SkipSpace()) forms.push_back(Next());
        return forms;
    }

private:
    [[noreturn]] void Fail(uint32_t line, uint32_t column, const std::string& message) const {
        throw ShapeFileError(m_name, line, column, message);
    }

    void Advance() {
        if (m_text[m_pos++] == '\n') {
            ++m_line;
            m_column = 1;
        } else {
            ++m_column;
        }
    }

    // Whitespace and comments, which run from ; to the end of the line.
    void SkipSpace() {
        while (m_pos < m_text.size()) {
            char c = m_text[m_pos];
            if (c == ';') {
                while (m_pos < m_text.size() && m_text[m_pos] != '\n') Advance();
            } else if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
                Advance();
            } else {
                break;
            }
        }
    }

    Expr Next() {
        Expr expr;
        expr.line = m_line;
        expr.column = m_column;
        char c = m_text[m_pos];
        if (c == ')') Fail(m_line, m_column, "unexpected )");
        if (c == '(') {
            Advance();
            expr.kind = Expr::Kind::List;
            for (SkipSpace(); m_pos < m_text.size() && m_text[m_pos] != ')'; SkipSpace()) expr.items.push_back(Next());
            if (m_pos == m_text.size()) Fail(expr.line, expr.column, "this ( is never closed");
            Advance();
            if (expr.items.empty()) Fail(expr.line, expr.column, "empty list");
            return expr;
        }
        size_t start = m_pos;
        while (m_pos < m_text.size() && !IsDelimiter(m_text[m_pos])) Advance();
        std::string_view atom = m_text.substr(start, m_pos - start);
        if (atom[0] == '$') {
            std::string_view name = atom.substr(1);
            if (name.empty() || !IsNameStart(name[0]) || name.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_") != name.npos)
                Fail(expr.line, expr.column, std::format("'{}' is not a parameter name: $ then letters, digits and _", atom));
            expr.kind = Expr::Kind::Param;
            expr.text = name;
            return expr;
        }
        if (IsNameStart(atom[0])) {
            for (char ch : atom)
                if (!IsNameChar(ch)) Fail(expr.line, expr.column, std::format("'{}' is not a name", atom));
            expr.kind = Expr::Kind::Symbol;
            expr.text = atom;
            return expr;
        }
        // A number; from_chars does not take a leading +.
        std::string_view digits = atom[0] == '+' ? atom.substr(1) : atom;
        auto [end, error] = std::from_chars(digits.data(), digits.data() + digits.size(), expr.number);
        if (error != std::errc() || end != digits.data() + digits.size() || !std::isfinite(expr.number))
            Fail(expr.line, expr.column, std::format("'{}' is not a number", atom));
        return expr;
    }

    std::string_view m_text;
    const std::string& m_name;
    size_t m_pos = 0;
    uint32_t m_line = 1;
    uint32_t m_column = 1;
};

// What an expression evaluates to.
using Value = std::variant<float, Shape, Profile>;

const char* KindName(const Value& value) {
    return std::holds_alternative<float>(value) ? "a number" : std::holds_alternative<Shape>(value) ? "a shape" : "a profile";
}

// A form's evaluated arguments, with the expressions they came from for errors.
class Args {
public:
    Args(const std::string& file, const Expr& form, std::vector<Value> values) : m_file(file), m_form(form), m_values(std::move(values)) {}

    const std::string& Name() const { return m_form.items[0].text; }
    size_t Count() const { return m_values.size(); }
    size_t Numbers() const {
        size_t n = 0;
        while (n < m_values.size() && std::holds_alternative<float>(m_values[n])) ++n;
        return n;
    }
    bool IsProfile(size_t i) const { return i < m_values.size() && std::holds_alternative<Profile>(m_values[i]); }

    [[noreturn]] void Fail(const std::string& message) const { throw ShapeFileError(m_file, m_form.line, m_form.column, message); }
    [[noreturn]] void FailAt(size_t i, const std::string& message) const {
        const Expr& at = m_form.items[i + 1];
        throw ShapeFileError(m_file, at.line, at.column, message);
    }

    float Number(size_t i) const {
        if (!std::holds_alternative<float>(m_values[i])) FailAt(i, std::format("{} takes a number here, not {}", Name(), KindName(m_values[i])));
        return std::get<float>(m_values[i]);
    }
    uint32_t Index(size_t i) const {
        float v = Number(i);
        if (v < 0 || v != std::floor(v) || v > 1e9f) FailAt(i, std::format("{} takes a whole number of 0 or more here, not {}", Name(), v));
        return (uint32_t)v;
    }
    bool Flag(size_t i) const {
        float v = Number(i);
        if (v != 0 && v != 1) FailAt(i, std::format("{} takes 0 or 1 here, not {}", Name(), v));
        return v == 1;
    }
    const Shape& GetShape(size_t i) const {
        if (!std::holds_alternative<Shape>(m_values[i])) FailAt(i, std::format("{} takes a shape here, not {}", Name(), KindName(m_values[i])));
        return std::get<Shape>(m_values[i]);
    }
    const Profile& GetProfile(size_t i) const {
        if (!std::holds_alternative<Profile>(m_values[i])) FailAt(i, std::format("{} takes a profile here, not {}", Name(), KindName(m_values[i])));
        return std::get<Profile>(m_values[i]);
    }

    // Exactly numbers numbers (or between min and max of them) and then children non-numbers.
    void Expect(size_t minNumbers, size_t maxNumbers, size_t children, const char* usage) const {
        size_t numbers = Numbers();
        if (numbers < minNumbers || numbers > maxNumbers || Count() != numbers + children) Fail(std::format("usage: ({} {})", Name(), usage));
    }
    // numbers numbers, then at least one child.
    void ExpectMany(size_t numbers, const char* usage) const {
        if (Numbers() != numbers || Count() < numbers + 1) Fail(std::format("usage: ({} {})", Name(), usage));
    }

private:
    const std::string& m_file;
    const Expr& m_form;
    std::vector<Value> m_values;
};

float3 Vec3(const Args& a, size_t i) { return {a.Number(i), a.Number(i + 1), a.Number(i + 2)}; }
float2 Vec2(const Args& a, size_t i) { return {a.Number(i), a.Number(i + 1)}; }

// An operation over its children from index first on: shapes, or profiles.
Value Combine(const Args& a, size_t first, const std::function<Shape(const Shape&, const Shape&)>& shapes,
              const std::function<Profile(const Profile&, const Profile&)>& profiles) {
    if (a.IsProfile(first)) {
        Profile result = a.GetProfile(first);
        for (size_t i = first + 1; i < a.Count(); ++i) result = profiles(result, a.GetProfile(i));
        return result;
    }
    Shape result = a.GetShape(first);
    for (size_t i = first + 1; i < a.Count(); ++i) result = shapes(result, a.GetShape(i));
    return result;
}

using Form = std::function<Value(const Args&)>;

const std::unordered_map<std::string, Form>& Forms() {
    static const std::unordered_map<std::string, Form> forms = {
        // Primitives.
        {"sphere", [](const Args& a) -> Value { a.Expect(1, 1, 0, "r"); return Sdf::Sphere(a.Number(0)); }},
        {"box", [](const Args& a) -> Value {
             a.Expect(3, 4, 0, "x y z [rounding]");
             return Sdf::Box(Vec3(a, 0), a.Count() > 3 ? a.Number(3) : 0);
         }},
        {"capsule", [](const Args& a) -> Value { a.Expect(2, 2, 0, "r height"); return Sdf::Capsule(a.Number(0), a.Number(1)); }},
        {"cylinder", [](const Args& a) -> Value {
             a.Expect(2, 3, 0, "r height [rounding]");
             return Sdf::Cylinder(a.Number(0), a.Number(1), a.Count() > 2 ? a.Number(2) : 0);
         }},
        {"torus", [](const Args& a) -> Value { a.Expect(2, 2, 0, "major minor"); return Sdf::Torus(a.Number(0), a.Number(1)); }},
        {"cone", [](const Args& a) -> Value {
             a.Expect(2, 3, 0, "height bottom [top]");
             return Sdf::Cone(a.Number(0), a.Number(1), a.Count() > 2 ? a.Number(2) : 0);
         }},
        {"ellipsoid", [](const Args& a) -> Value { a.Expect(3, 3, 0, "x y z"); return Sdf::Ellipsoid(Vec3(a, 0)); }},
        {"plane", [](const Args& a) -> Value {
             a.Expect(3, 4, 0, "nx ny nz [height]");
             if (Length(Vec3(a, 0)) == 0) a.Fail("plane needs a normal that is not zero");
             return Sdf::Plane(Vec3(a, 0), a.Count() > 3 ? a.Number(3) : 0);
         }},
        // Profiles.
        {"circle", [](const Args& a) -> Value { a.Expect(1, 1, 0, "r"); return Sdf2D::Circle(a.Number(0)); }},
        {"rectangle", [](const Args& a) -> Value {
             a.Expect(2, 3, 0, "x y [rounding]");
             return Sdf2D::Rectangle(Vec2(a, 0), a.Count() > 2 ? a.Number(2) : 0);
         }},
        {"segment", [](const Args& a) -> Value { a.Expect(4, 4, 0, "ax ay bx by"); return Sdf2D::Segment(Vec2(a, 0), Vec2(a, 2)); }},
        {"triangle", [](const Args& a) -> Value {
             a.Expect(6, 6, 0, "ax ay bx by cx cy");
             return Sdf2D::Triangle(Vec2(a, 0), Vec2(a, 2), Vec2(a, 4));
         }},
        {"arc", [](const Args& a) -> Value { a.Expect(3, 3, 0, "r aperture width"); return Sdf2D::Arc(a.Number(0), a.Number(1), a.Number(2)); }},
        // Profiles into solids.
        {"extrude", [](const Args& a) -> Value { a.Expect(1, 1, 1, "height P"); return Sdf::Extrude(a.GetProfile(1), a.Number(0)); }},
        {"revolve", [](const Args& a) -> Value {
             a.Expect(0, 1, 1, "[offset] P");
             return Sdf::Revolve(a.GetProfile(a.Count() - 1), a.Count() > 1 ? a.Number(0) : 0);
         }},
        // Modifiers.
        {"move", [](const Args& a) -> Value {
             if (a.IsProfile(2)) {
                 a.Expect(2, 2, 1, "x y P");
                 return a.GetProfile(2).Move(a.Number(0), a.Number(1));
             }
             a.Expect(3, 3, 1, "x y z S");
             return a.GetShape(3).Move(Vec3(a, 0));
         }},
        {"rotate", [](const Args& a) -> Value {
             if (a.IsProfile(1)) {
                 a.Expect(1, 1, 1, "degrees P");
                 return a.GetProfile(1).Rotate(a.Number(0));
             }
             a.Expect(4, 4, 1, "ax ay az degrees S");
             if (Length(Vec3(a, 0)) == 0) a.Fail("rotate needs an axis that is not zero");
             return a.GetShape(4).Rotate(Normalize(Vec3(a, 0)), a.Number(3));
         }},
        {"rotate-x", [](const Args& a) -> Value { a.Expect(1, 1, 1, "degrees S"); return a.GetShape(1).RotateX(a.Number(0)); }},
        {"rotate-y", [](const Args& a) -> Value { a.Expect(1, 1, 1, "degrees S"); return a.GetShape(1).RotateY(a.Number(0)); }},
        {"rotate-z", [](const Args& a) -> Value { a.Expect(1, 1, 1, "degrees S"); return a.GetShape(1).RotateZ(a.Number(0)); }},
        {"scale", [](const Args& a) -> Value {
             a.Expect(1, 1, 1, "k S|P");
             if (a.Number(0) <= 0) a.FailAt(0, "scale takes a number above 0");
             if (a.IsProfile(1)) return a.GetProfile(1).Scale(a.Number(0));
             return a.GetShape(1).Scale(a.Number(0));
         }},
        {"place", [](const Args& a) -> Value { a.Expect(4, 4, 1, "x y z yaw S"); return a.GetShape(4).Place(Vec3(a, 0), a.Number(3)); }},
        {"repeat", [](const Args& a) -> Value {
             a.Expect(6, 6, 1, "sx sy sz cx cy cz S");
             for (size_t i = 3; i < 6; ++i) a.Index(i);
             return a.GetShape(6).Repeat(Vec3(a, 0), Vec3(a, 3));
         }},
        {"repeat-polar", [](const Args& a) -> Value { a.Expect(1, 1, 1, "n S"); return a.GetShape(1).RepeatPolar(a.Index(0)); }},
        {"mirror", [](const Args& a) -> Value {
             a.Expect(3, 3, 1, "x y z S");
             return a.GetShape(3).Mirror(a.Flag(0), a.Flag(1), a.Flag(2));
         }},
        {"twist", [](const Args& a) -> Value { a.Expect(1, 1, 1, "degrees S"); return a.GetShape(1).Twist(a.Number(0)); }},
        {"bend", [](const Args& a) -> Value { a.Expect(1, 1, 1, "degrees S"); return a.GetShape(1).Bend(a.Number(0)); }},
        {"displace", [](const Args& a) -> Value {
             a.Expect(2, 2, 1, "amplitude frequency S");
             return a.GetShape(2).Displace(a.Number(0), a.Number(1));
         }},
        {"noise", [](const Args& a) -> Value {
             a.Expect(2, 3, 1, "amplitude frequency [octaves] S");
             return a.GetShape(a.Count() - 1).Noise(a.Number(0), a.Number(1), a.Count() > 3 ? a.Index(2) : 4);
         }},
        {"round", [](const Args& a) -> Value {
             a.Expect(1, 1, 1, "r S|P");
             if (a.IsProfile(1)) return a.GetProfile(1).Round(a.Number(0));
             return a.GetShape(1).Round(a.Number(0));
         }},
        {"onion", [](const Args& a) -> Value {
             a.Expect(1, 1, 1, "thickness S|P");
             if (a.IsProfile(1)) return a.GetProfile(1).Onion(a.Number(0));
             return a.GetShape(1).Onion(a.Number(0));
         }},
        {"slot", [](const Args& a) -> Value { a.Expect(1, 1, 1, "index S"); return a.GetShape(1).Slot(a.Index(0)); }},
        {"bone", [](const Args& a) -> Value { a.Expect(1, 1, 1, "index S"); return Sdf::BoneTransform(a.Index(0), a.GetShape(1)); }},
        // Operations.
        {"union", [](const Args& a) -> Value {
             a.ExpectMany(0, "S...");
             if (a.IsProfile(0)) return Combine(a, 0, {}, [](const Profile& x, const Profile& y) { return x.Union(y); });
             std::vector<Shape> shapes;
             for (size_t i = 0; i < a.Count(); ++i) shapes.push_back(a.GetShape(i));
             return shapes.size() == 1 ? shapes[0] : Sdf::Union(std::move(shapes));
         }},
        {"smooth-union", [](const Args& a) -> Value {
             a.ExpectMany(1, "k S...");
             float k = a.Number(0);
             if (a.IsProfile(1)) return Combine(a, 1, {}, [k](const Profile& x, const Profile& y) { return x.SmoothUnion(y, k); });
             std::vector<Shape> shapes;
             for (size_t i = 1; i < a.Count(); ++i) shapes.push_back(a.GetShape(i));
             return shapes.size() == 1 ? shapes[0] : Sdf::SmoothUnion(k, std::move(shapes));
         }},
        {"subtract", [](const Args& a) -> Value {
             a.ExpectMany(0, "S cutter...");
             if (a.Count() < 2) a.Fail("usage: (subtract S cutter...)");
             return Combine(a, 0, [](const Shape& x, const Shape& y) { return x.Subtract(y); },
                            [](const Profile& x, const Profile& y) { return x.Subtract(y); });
         }},
        {"smooth-subtract", [](const Args& a) -> Value {
             a.Expect(1, 1, 2, "k S cutter");
             float k = a.Number(0);
             return Combine(a, 1, [k](const Shape& x, const Shape& y) { return x.Subtract(y, k); },
                            [k](const Profile& x, const Profile& y) { return x.Subtract(y, k); });
         }},
        {"intersect", [](const Args& a) -> Value {
             a.ExpectMany(0, "S...");
             if (a.Count() < 2) a.Fail("usage: (intersect S S...)");
             return Combine(a, 0, [](const Shape& x, const Shape& y) { return x.Intersect(y); },
                            [](const Profile& x, const Profile& y) { return x.Intersect(y); });
         }},
        {"smooth-intersect", [](const Args& a) -> Value {
             a.Expect(1, 1, 2, "k S S");
             float k = a.Number(0);
             return Combine(a, 1, [k](const Shape& x, const Shape& y) { return x.Intersect(y, k); },
                            [k](const Profile& x, const Profile& y) { return x.Intersect(y, k); });
         }},
    };
    return forms;
}

// Evaluates expressions, with the defs so far and the parameters' values.
class Builder {
public:
    Builder(const std::string& file, const ShapeParams& params) : m_file(file), m_params(params) {}

    void Define(const Expr& form) {
        if (form.items.size() != 3 || form.items[1].kind != Expr::Kind::Symbol) Fail(form, "usage: (def name expr)");
        const std::string& name = form.items[1].text;
        if (Forms().contains(name) || name == "def") Fail(form.items[1], std::format("'{}' is a form; a def needs another name", name));
        if (m_defs.contains(name)) Fail(form.items[1], std::format("'{}' is already defined", name));
        m_defs.emplace(name, Eval(form.items[2]));
    }

    Value Eval(const Expr& expr) {
        switch (expr.kind) {
        case Expr::Kind::Number: return expr.number;
        case Expr::Kind::Param: {
            auto it = m_params.find(expr.text);
            if (it == m_params.end()) Fail(expr, std::format("${} has no value", expr.text));
            return it->second;
        }
        case Expr::Kind::Symbol: {
            auto it = m_defs.find(expr.text);
            if (it == m_defs.end()) {
                if (Forms().contains(expr.text)) Fail(expr, std::format("'{}' is a form; write it in a list: ({} ...)", expr.text, expr.text));
                Fail(expr, std::format("'{}' is not defined", expr.text));
            }
            return it->second;
        }
        case Expr::Kind::List: break;
        }
        const Expr& head = expr.items[0];
        if (head.kind != Expr::Kind::Symbol) Fail(head, "a list starts with the name of a form");
        if (head.text == "def") Fail(expr, "def is only allowed at the top of the file");
        auto form = Forms().find(head.text);
        if (form == Forms().end()) Fail(head, std::format("'{}' is not a form", head.text));
        std::vector<Value> values;
        for (size_t i = 1; i < expr.items.size(); ++i) values.push_back(Eval(expr.items[i]));
        return form->second(Args(m_file, expr, std::move(values)));
    }

    [[noreturn]] void Fail(const Expr& at, const std::string& message) const { throw ShapeFileError(m_file, at.line, at.column, message); }

private:
    const std::string& m_file;
    const ShapeParams& m_params;
    std::unordered_map<std::string, Value> m_defs;
};

bool IsDef(const Expr& form) {
    return form.kind == Expr::Kind::List && form.items[0].kind == Expr::Kind::Symbol && form.items[0].text == "def";
}

void CollectParams(const Expr& expr, std::vector<std::string>& params) {
    if (expr.kind == Expr::Kind::Param && std::find(params.begin(), params.end(), expr.text) == params.end()) params.push_back(expr.text);
    for (const Expr& item : expr.items) CollectParams(item, params);
}

}  // namespace

ShapeFile ShapeFile::Parse(std::string_view text, std::string name) {
    std::vector<Expr> forms = Parser(text, name).Forms();
    size_t shapes = 0;
    for (const Expr& form : forms) {
        if (IsDef(form)) {
            if (shapes) throw ShapeFileError(name, form.line, form.column, "defs come before the shape");
        } else if (++shapes > 1) {
            throw ShapeFileError(name, form.line, form.column, "a file holds one shape; join them with (union ...)");
        }
    }
    if (!shapes) throw ShapeFileError(name, 0, 0, "the file has no shape");

    ShapeFile file;
    for (const Expr& form : forms) CollectParams(form, file.m_params);
    file.m_forms = std::make_shared<const std::vector<Expr>>(std::move(forms));
    file.m_name = std::move(name);
    // Built once now, so a file with an error in a form is rejected here and not only when it is built. Without
    // the parameters' values, each counts as 1 for this check.
    ShapeParams ones;
    for (const std::string& param : file.m_params) ones.emplace(param, 1.0f);
    file.Build(ones);
    return file;
}

ShapeFile ShapeFile::Load(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) throw ShapeFileError(path, 0, 0, "cannot read the file");
    std::string text{std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
    return Parse(text, path);
}

const std::string& ShapeFile::Name() const { return m_name; }
const std::vector<std::string>& ShapeFile::Params() const { return m_params; }

Shape ShapeFile::Build(const ShapeParams& params) const {
    for (const auto& [param, value] : params)
        if (std::find(m_params.begin(), m_params.end(), param) == m_params.end())
            throw ShapeFileError(m_name, 0, 0, std::format("there is no ${} in the file", param));
    Builder builder(m_name, params);
    for (const Expr& form : *m_forms) {
        if (IsDef(form)) {
            builder.Define(form);
            continue;
        }
        Value value = builder.Eval(form);
        if (!std::holds_alternative<Shape>(value)) builder.Fail(form, std::format("the file's shape is {}, not a shape", KindName(value)));
        return std::get<Shape>(value);
    }
    throw ShapeFileError(m_name, 0, 0, "the file has no shape");
}
