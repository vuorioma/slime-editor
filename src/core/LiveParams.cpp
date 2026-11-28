#include "core/LiveParams.h"

#include <algorithm>
#include <cmath>
#include <map>
#include <type_traits>

namespace {

using namespace SdfNodes;

void Add(std::vector<float>& out, float v) { out.push_back(v); }
void Add(std::vector<float>& out, float2 v) { out.insert(out.end(), {v.x, v.y}); }
void Add(std::vector<float>& out, float3 v) { out.insert(out.end(), {v.x, v.y, v.z}); }
void Add(std::vector<float>& out, quat v) { out.insert(out.end(), {v.x, v.y, v.z, v.w}); }

template <class... T>
std::vector<float> Floats(const T&... values) {
    std::vector<float> out;
    (Add(out, values), ...);
    return out;
}

std::vector<float> FloatsOf(const Sphere& n) { return Floats(n.radius); }
std::vector<float> FloatsOf(const Box& n) { return Floats(n.halfSize, n.rounding); }
std::vector<float> FloatsOf(const Capsule& n) { return Floats(n.radius, n.halfLength); }
std::vector<float> FloatsOf(const Cylinder& n) { return Floats(n.radius, n.halfHeight, n.rounding); }
std::vector<float> FloatsOf(const Torus& n) { return Floats(n.majorRadius, n.minorRadius); }
std::vector<float> FloatsOf(const Cone& n) { return Floats(n.halfHeight, n.bottomRadius, n.topRadius); }
std::vector<float> FloatsOf(const Ellipsoid& n) { return Floats(n.radii); }
std::vector<float> FloatsOf(const Plane& n) { return Floats(n.normal, n.height); }
std::vector<float> FloatsOf(const Circle& n) { return Floats(n.radius); }
std::vector<float> FloatsOf(const Rectangle& n) { return Floats(n.halfSize, n.rounding); }
std::vector<float> FloatsOf(const Segment& n) { return Floats(n.a, n.b); }
std::vector<float> FloatsOf(const Triangle& n) { return Floats(n.a, n.b, n.c); }
std::vector<float> FloatsOf(const Arc& n) { return Floats(n.sc, n.radius, n.halfWidth); }
std::vector<float> FloatsOf(const SdfNodes::Transform& n) { return Floats(n.position, n.rotation, n.scale); }
std::vector<float> FloatsOf(const Repeat& n) { return Floats(n.spacing, n.count); }
std::vector<float> FloatsOf(const RepeatPolar&) { return {}; }
std::vector<float> FloatsOf(const Mirror&) { return {}; }
std::vector<float> FloatsOf(const Twist& n) { return Floats(n.rate); }
std::vector<float> FloatsOf(const Bend& n) { return Floats(n.rate); }
std::vector<float> FloatsOf(const Displace& n) { return Floats(n.amplitude, n.frequency); }
std::vector<float> FloatsOf(const Noise& n) { return Floats(n.amplitude, n.frequency); }
std::vector<float> FloatsOf(const Round& n) { return Floats(n.radius); }
std::vector<float> FloatsOf(const Onion& n) { return Floats(n.thickness); }
std::vector<float> FloatsOf(const Slot&) { return {}; }
std::vector<float> FloatsOf(const BoneTransform&) { return {}; }
std::vector<float> FloatsOf(const Extrude& n) { return Floats(n.halfHeight); }
std::vector<float> FloatsOf(const Revolve& n) { return Floats(n.offset); }
std::vector<float> FloatsOf(const Union& n) { return Floats(n.smoothness); }
std::vector<float> FloatsOf(const Subtract& n) { return Floats(n.smoothness); }
std::vector<float> FloatsOf(const Intersect& n) { return Floats(n.smoothness); }

// The numbers of a node that are not among NodeFloats; they cannot be live.
std::vector<uint32_t> IntsOf(const SdfNodeData& data) {
    if (auto n = std::get_if<RepeatPolar>(&data)) return {n->count};
    if (auto n = std::get_if<Mirror>(&data)) return {n->x, n->y, n->z};
    if (auto n = std::get_if<Noise>(&data)) return {n->octaves};
    if (auto n = std::get_if<Slot>(&data)) return {n->index};
    if (auto n = std::get_if<BoneTransform>(&data)) return {n->bone};
    return {};
}

bool IsWarp(const SdfNodeData& data) {
    return std::holds_alternative<Twist>(data) || std::holds_alternative<Bend>(data) || std::holds_alternative<Displace>(data) ||
           std::holds_alternative<Noise>(data);
}

// A number whose sign picks the code generated for the node (core/SdfCodegen.cpp): a smoothness above 0 makes an
// operation smooth, and a repeat's spacing above 0 repeats its axis. Live, it would have to stay on its side.
bool PicksCode(const SdfNodeData& data, uint32_t field) {
    if (std::holds_alternative<Union>(data) || std::holds_alternative<Subtract>(data) || std::holds_alternative<Intersect>(data)) return true;
    return std::holds_alternative<Repeat>(data) && field < 3;
}

bool SameStructure(const std::vector<SdfNode>& a, const std::vector<SdfNode>& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i)
        if (a[i].data.index() != b[i].data.index() || a[i].children != b[i].children || IntsOf(a[i].data) != IntsOf(b[i].data)) return false;
    return true;
}

bool Near(float a, float b, float tolerance) { return std::abs(a - b) <= tolerance * (1.0f + std::max(std::abs(a), std::abs(b))); }

using FieldKey = std::pair<uint32_t, uint32_t>;  // node, field

// The slopes and constants come from float differences, which leave rounding behind: 1.0000001 for 1. A value
// within that much of a multiple of 1/4096 is taken to be it.
float Snap(double v) {
    double snapped = std::round(v * 4096.0) / 4096.0;
    return std::abs(v - snapped) <= 1e-5 * (1.0 + std::abs(v)) ? (float)snapped : (float)v;
}

}  // namespace

std::vector<float> NodeFloats(const SdfNodeData& data) {
    return std::visit([](const auto& n) { return FloatsOf(n); }, data);
}

const LiveField* LiveLayout::Find(uint32_t node, uint32_t field) const {
    for (const LiveField& f : fields)
        if (f.node == node && f.field == field) return &f;
    return nullptr;
}

LiveLayout AnalyzeParams(const ShapeFile& file, const ShapeParams& values) {
    LiveLayout layout;
    if (file.Params().empty()) return layout;
    const std::vector<SdfNode> base = file.Build(values).Nodes();
    std::vector<std::vector<float>> floats;
    for (const SdfNode& node : base) floats.push_back(NodeFloats(node.data));

    // The nodes at or below a warp, whose distance factor comes from bounds fixed at compile time.
    std::vector<bool> underWarp(base.size(), false);
    for (size_t i = base.size(); i-- > 0;) {
        if (IsWarp(base[i].data)) underWarp[i] = true;
        if (underWarp[i])
            for (uint32_t child : base[i].children) underWarp[child] = true;
    }

    // Per parameter, the numbers it moves and by how much per unit, from two steps away from its value.
    std::map<std::string, std::map<FieldKey, float>> slopes;
    std::map<std::string, float> steps;
    for (const std::string& param : file.Params()) {
        float value = values.at(param);
        float step = std::max(0.1f, std::abs(value) * 0.1f);
        std::vector<SdfNode> once, twice;
        try {
            ShapeParams moved = values;
            moved[param] = value + step;
            once = file.Build(moved).Nodes();
            moved[param] = value + 2 * step;
            twice = file.Build(moved).Nodes();
        } catch (const ShapeFileError&) {
            layout.baked.push_back(param);  // nearby values are not valid: a count, a slot
            continue;
        }
        bool live = SameStructure(base, once) && SameStructure(base, twice);
        std::map<FieldKey, float> moves;
        for (uint32_t node = 0; live && node < base.size(); ++node) {
            std::vector<float> a = NodeFloats(once[node].data), b = NodeFloats(twice[node].data);
            for (uint32_t field = 0; field < a.size(); ++field) {
                float f0 = floats[node][field];
                float d1 = a[field] - f0, d2 = b[field] - a[field];
                if (Near(a[field], f0, 1e-6f) && Near(b[field], a[field], 1e-6f)) continue;
                if (!Near(d1, d2, 1e-4f) || underWarp[node] || (PicksCode(base[node].data, field) && f0 <= 0)) {
                    live = false;
                    break;
                }
                moves[{node, field}] = Snap((double)d1 / step);
            }
        }
        if (!live) {
            layout.baked.push_back(param);
            continue;
        }
        slopes[param] = std::move(moves);
        steps[param] = step;
    }

    // Each parameter alone is linear; together they may multiply (a live scale over a live offset). Moving them all at
    // once must land where their slopes add up to, or the ones a number disagrees for are compiled in too.
    for (bool settled = false; !settled && !slopes.empty();) {
        settled = true;
        ShapeParams moved = values;
        for (const auto& [param, step] : steps)
            if (slopes.contains(param)) moved[param] += step;
        std::vector<SdfNode> together = file.Build(moved).Nodes();
        std::vector<std::string> disagree;
        for (uint32_t node = 0; node < base.size(); ++node) {
            std::vector<float> actual = NodeFloats(together[node].data);
            for (uint32_t field = 0; field < actual.size(); ++field) {
                float predicted = floats[node][field];
                std::vector<std::string> involved;
                for (const auto& [param, moves] : slopes) {
                    auto it = moves.find({node, field});
                    if (it == moves.end()) continue;
                    predicted += it->second * steps[param];
                    involved.push_back(param);
                }
                if (involved.size() > 1 && !Near(predicted, actual[field], 1e-4f)) disagree.insert(disagree.end(), involved.begin(), involved.end());
            }
        }
        for (const std::string& param : disagree) {
            if (!slopes.erase(param)) continue;
            layout.baked.push_back(param);
            settled = false;
        }
    }

    for (const std::string& param : file.Params())
        if (slopes.contains(param)) layout.params.push_back(param);
    std::map<FieldKey, LiveField> fields;
    for (uint32_t p = 0; p < layout.params.size(); ++p) {
        const std::string& param = layout.params[p];
        for (const auto& [key, slope] : slopes[param]) {
            LiveField& field = fields[key];
            field.node = key.first;
            field.field = key.second;
            field.terms.push_back({p, slope});
        }
    }
    for (auto& [key, field] : fields) {
        double constant = floats[key.first][key.second];
        for (const LiveField::Term& term : field.terms) constant -= (double)term.scale * values.at(layout.params[term.param]);
        field.constant = Snap(constant);
        layout.fields.push_back(field);
    }
    layout.nodeLive.assign(base.size(), false);
    for (const LiveField& field : layout.fields) layout.nodeLive[field.node] = true;
    // Children come before their parents.
    for (uint32_t node = 0; node < base.size(); ++node)
        for (uint32_t child : base[node].children)
            if (layout.nodeLive[child]) layout.nodeLive[node] = true;
    std::sort(layout.baked.begin(), layout.baked.end());
    return layout;
}
