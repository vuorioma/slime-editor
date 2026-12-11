#include "ShapeCalls.h"

#include "GpuResources.h"
#include "common/Shared.h"
#include "core/SceneModule.h"

#include <chrono>
#include <cstdio>
#include <cstring>
#include <format>
#include <map>

namespace {

constexpr uint32_t kRecord = D3D12_SHADER_IDENTIFIER_SIZE_IN_BYTES;  // no local arguments
constexpr uint32_t kRayGenStride = D3D12_RAYTRACING_SHADER_TABLE_BYTE_ALIGNMENT;

// The ray generation shaders of ShapeCalls::Pass, in its order: (module, entry point).
const ShaderCompiler::Entries kPasses = {
    {"march/march", "rgTileDepth"}, {"march/march", "rgMain"}, {"march/march", "rgReflect"},
    {"march/march", "rgTransmit"},  {"accel/bounds", "rgBounds"},
};

uint64_t Fnv1a(const std::string& text, uint64_t hash = 0xCBF29CE484222325ull) {
    for (char c : text) hash = (hash ^ (uint8_t)c) * 0x100000001B3ull;
    return (hash ^ 0xFF) * 0x100000001B3ull;
}

std::wstring Wide(const std::string& text) { return std::wstring(text.begin(), text.end()); }

double SecondsSince(std::chrono::steady_clock::time_point start) {
    return std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
}

// How a unit calls its part: the module it imports, the Params type, and the calls with their arguments.
struct PartCode {
    std::vector<std::string> imports;
    std::string type;        // the shape's struct, whose Params the callables read
    std::string eval;        // the eval function, called as eval<R>(partArgument p, prm)
    std::string partArgument;  // "3u, " for part 3 of a shape in parts; empty for one that is one
    std::string bounds;      // the box's expression, with prm
    bool shadow = false;     // a shadow shape: shadow(p, prm) and shadowBounds(prm)
};

// The module of a unit's callable, with @ where its hash goes in its name: every kind of call of
// slang/march/shapes.slang, picked by the call's kind.
std::string CallableSource(const PartCode& code, const ShapeLayout& layout, bool gradients) {
    std::string s = "// The callable of one part of a shape (src/ShapeCalls.cpp).\nimport sdf;\nimport march.shapes;\n";
    for (const std::string& module : code.imports) s += std::format("import {};\n", module);
    s += "\n" + GenerateLoadParams(layout, code.type + ".Params", "loadParams") + "\n";
    std::string distance = code.shadow ? std::format("{}.shadow(c.p, prm)", code.type)
                                       : std::format("{}.{}<float>({}c.p, prm)", code.type, code.eval, code.partArgument);
    std::string sample = code.shadow ? std::format("SdfSample.leaf({}, 0)", distance)
                                     : std::format("{}.{}<SdfSample>({}c.p, prm)", code.type, code.eval, code.partArgument);
    s += "[shader(\"callable\")]\nvoid c_@(inout ShapeCall c) {\n    bindPose(c.pose);\n    let prm = loadParams();\n";
    s += std::format("    if (c.kind == kCallDistance) {{\n        c.d = {};\n        return;\n    }}\n", distance);
    s += std::format("    if (c.kind == kCallMaterial) {{\n        SdfSample s = {};\n"
                     "        c.d = s.d;\n        c.m = s.m;\n        c.uv = s.uv;\n        c.motion = s.motion;\n        c.displacement = s.displacement;\n"
                     "        return;\n    }}\n",
                     sample);

    s += std::format("    if (c.kind == kCallBounds) {{\n        Aabb box = {};\n        c.p = box.lo;\n        c.motion = box.hi;\n        return;\n    }}\n",
                     code.bounds);
    // The gradient by forward differentiation along one axis per pass of a loop, as the scene module's mapGradient.
    if (gradients && !code.shadow)
        s += std::format("    float4 g = float4(0.0, 0.0, 0.0, kSdfFar);\n    [loop]\n    for (uint axis = 0; axis < 3; ++axis) {{\n"
                         "        DifferentialPair<float3> dp = diffPair(c.p, float3(axis == 0 ? 1.0 : 0.0, axis == 1 ? 1.0 : 0.0, axis == 2 ? 1.0 : 0.0));\n"
                         "        DifferentialPair<float> d = fwd_diff({}.{}<float>)({}dp, prm);\n"
                         "        g[axis] = d.d;\n        g.w = d.p;\n    }}\n    c.motion = g.xyz;\n    c.d = g.w;\n",
                         code.type, code.eval, code.partArgument);
    return s + "}\n";
}

// The module of a procedural material's callable, with @ where its hash goes in its name: kCallSurface, the material's
// values at the call's surface, its Params read from the pose's paramsOffset, the start of its slot's block.
std::string MaterialCallableSource(const Material& material, const std::string& module) {
    std::string s = "// The callable of one material (src/ShapeCalls.cpp).\nimport sdf;\nimport march.shapes;\n";
    s += std::format("import {};\n\n", module);
    s += GenerateLoadParams(LayoutOf(material.paramTypes, module, "MaterialSurface"), "MaterialSurface.Params", "loadParams") + "\n";
    s += "[shader(\"callable\")]\nvoid c_@(inout ShapeCall c) {\n    bindPose(c.pose);\n    let prm = loadParams();\n"
         "    c.values = MaterialSurface.surface(c.surface, prm);\n}\n";
    return s;
}

std::string ExportName(const ShapeCalls::Unit& unit) { return "c_" + unit.hash; }

}  // namespace

void ShapeCalls::Init(ID3D12Device* device, ID3D12RootSignature* root, ShaderCompiler& compiler, bool gradients) {
    CHECK_HR(device->QueryInterface(IID_PPV_ARGS(&m_device)));
    D3D12_FEATURE_DATA_D3D12_OPTIONS5 options = {};
    m_device->CheckFeatureSupport(D3D12_FEATURE_D3D12_OPTIONS5, &options, sizeof(options));
    if (options.RaytracingTier < D3D12_RAYTRACING_TIER_1_1)
        throw ShaderError("the renderer calls shapes as callable shaders, which needs a GPU with DirectX Raytracing tier 1.1");
    m_root = root;
    m_compiler = &compiler;
    m_gradients = gradients;
    compiler.StartLibraryWorkers();

    std::vector<ShaderCompiler::LibraryJob> jobs;
    for (const auto& [module, entry] : kPasses) jobs.push_back({{}, module, entry});
    auto start = std::chrono::steady_clock::now();
    std::vector<std::vector<uint8_t>> codes = compiler.CompileLibraries(jobs);
    double compiled = SecondsSince(start);
    m_stateObject = Grow(nullptr, jobs, codes);
    printf("Shape passes ready in %.2f s (state object %.2f s)\n", SecondsSince(start), SecondsSince(start) - compiled);

    m_rayGenTable = CreateBuffer(device, (uint64_t)Pass::Count * kRayGenStride, D3D12_HEAP_TYPE_UPLOAD);
    WriteTables();
}

ShapeCalls::Plan ShapeCalls::MakePlan(const Scene& scene, const std::vector<ShapeLayout>& layouts) const {
    // The modules of the shapes written in Slang (not Slime's, whose parts come apart), which their units import.
    ShaderCompiler::Modules files;
    std::unordered_set<std::string> slimeModules;
    for (const Shape& shape : scene.shapes)
        if (!shape.PartSources().empty()) slimeModules.insert(shape.Module());
    for (ShapeModule& module : scene.ShapeModules())
        if (!slimeModules.contains(module.name)) files.push_back({std::move(module.name), std::move(module.source), std::move(module.path)});

    Plan plan;
    std::map<std::string, uint32_t> unitIndex;
    auto addSource = [&](std::string source, bool shadow, ShaderCompiler::Modules modules, const std::string& origin) {
        uint64_t hash = Fnv1a(source);
        for (const ShaderCompiler::Module& module : modules) hash = Fnv1a(module.source, Fnv1a(module.name, hash));
        std::string name = std::format("{:016x}", hash);
        auto [found, inserted] = unitIndex.try_emplace(name, (uint32_t)plan.units.size());
        if (inserted) {
            size_t at = 0;
            while ((at = source.find('@', at)) != std::string::npos) source.replace(at, 1, name);
            Unit unit;
            unit.hash = name;
            unit.shadow = shadow;
            unit.modules = std::move(modules);
            unit.modules.push_back({"calls_" + name, std::move(source), std::format("{} (callables {})", origin, name)});
            plan.units.push_back(std::move(unit));
        }
        plan.slotUnits.push_back(found->second);
    };
    // A part that displaces by a volume has its analytic gradient whatever m_gradients says: its distance has creases
    // (displacedByVolume in slang/sdf/volume.slang) that the march's finite differences would see.
    auto add = [&](const PartCode& code, const ShapeLayout& layout, ShaderCompiler::Modules modules, const std::string& origin, bool volume) {
        addSource(CallableSource(code, layout, m_gradients || volume), code.shadow, std::move(modules), origin);
    };

    for (size_t i = 0; i < scene.shapes.size(); ++i) {
        const Shape& shape = scene.shapes[i];
        const ShapeLayout& layout = layouts[i];
        plan.shapeSlots.push_back((uint32_t)plan.slotUnits.size());
        const std::vector<std::string>& parts = shape.PartSources();
        if (!parts.empty()) {
            // Slime: each part its own module, named by its text, which nothing else imports.
            for (size_t k = 0; k < parts.size(); ++k) {
                std::string module = std::format("part_{:016x}", Fnv1a(parts[k]));
                PartCode code = {{module}, "PartShape", "eval", "", "PartShape.bounds(loadParams())", false};
                add(code, layout, {{module, parts[k], std::format("{} (part {}, {})", shape.Path(), k, module)}}, std::format("{} (part {})", shape.Path(), k),
                    parts[k].find("displacedByVolume") != std::string::npos);
            }
            continue;
        }
        // Slang: the file's module (a built-in shape's is in sdf) with what it imports, its part picked by number.
        std::vector<std::string> imports;
        ShaderCompiler::Modules modules;
        if (!shape.IsBuiltin()) {
            imports.push_back(shape.Module());
            modules = files;
        }
        for (uint32_t part = 0; part < layout.PartCount(); ++part) {
            PartCode code;
            code.imports = imports;
            code.type = layout.type;
            if (layout.parts) {
                code.eval = "evalPart";
                code.partArgument = std::format("{}u, ", part);
                code.bounds = std::format("{}.partBounds({}u, loadParams())", layout.type, part);
            } else {
                code.eval = "eval";
                code.bounds = std::format("{}.bounds(loadParams())", layout.type);
            }
            add(code, layout, modules, shape.Path(), !layout.Volumes().empty());
        }
        if (layout.shadow) {
            PartCode code;
            code.imports = imports;
            code.type = layout.type;
            code.bounds = std::format("{}.shadowBounds(loadParams())", layout.type);
            code.shadow = true;
            add(code, layout, modules, shape.Path(), false);
        }
    }
    // A procedural material: its module, named by its text, which nothing else imports, so that a shape's edit leaves it
    // compiled, and its edit compiles it alone. Materials of the same code share it.
    for (const Material& material : scene.materials) {
        if (material.code.empty()) {
            plan.materialSlots.push_back(kInvalidIndex);
            continue;
        }
        plan.materialSlots.push_back((uint32_t)plan.slotUnits.size());
        std::string module = std::format("material_{:016x}", Fnv1a(material.code));
        std::string origin = material.file.empty() ? material.name : material.file;
        addSource(MaterialCallableSource(material, module), false, {{module, material.code, std::format("{} ({})", origin, module)}}, origin);
    }
    return plan;
}

ShapeCalls::Prepared ShapeCalls::Prepare(Plan plan) const {
    Prepared prepared;
    std::vector<ShaderCompiler::LibraryJob> jobs;
    for (const Unit& unit : plan.units) {
        std::string name = ExportName(unit);
        if (m_exports.contains(name)) continue;
        jobs.push_back({unit.modules, unit.modules.back().name, name});
        prepared.added.push_back(name);
    }
    prepared.stateObject = m_stateObject;
    if (!jobs.empty()) {
        auto start = std::chrono::steady_clock::now();
        std::vector<std::vector<uint8_t>> codes = m_compiler->CompileLibraries(jobs);
        double compiled = SecondsSince(start);
        prepared.stateObject = Grow(m_stateObject.Get(), jobs, codes);
        printf("Shapes: %zu of %zu parts compiled in %.2f s, added in %.2f s\n", jobs.size(), plan.units.size(), compiled,
               SecondsSince(start) - compiled);
    }
    prepared.plan = std::move(plan);
    return prepared;
}

void ShapeCalls::Adopt(Prepared prepared) {
    m_stateObject = std::move(prepared.stateObject);
    for (std::string& name : prepared.added) m_exports.insert(std::move(name));
    m_plan = std::move(prepared.plan);
    WriteTables();
}

ComPtr<ID3D12StateObject> ShapeCalls::Grow(ID3D12StateObject* parent, const std::vector<ShaderCompiler::LibraryJob>& jobs,
                                            const std::vector<std::vector<uint8_t>>& codes) const {
    std::vector<std::vector<std::wstring>> names(jobs.size());
    std::vector<std::vector<D3D12_EXPORT_DESC>> exports(jobs.size());
    std::vector<D3D12_DXIL_LIBRARY_DESC> libraries;
    for (size_t i = 0; i < jobs.size(); ++i) {
        names[i].push_back(Wide(jobs[i].entry));
        exports[i].push_back({names[i].back().c_str(), nullptr, D3D12_EXPORT_FLAG_NONE});
        libraries.push_back({{codes[i].data(), codes[i].size()}, 1, exports[i].data()});
    }
    std::vector<D3D12_STATE_SUBOBJECT> subobjects;
    for (D3D12_DXIL_LIBRARY_DESC& library : libraries) subobjects.push_back({D3D12_STATE_SUBOBJECT_TYPE_DXIL_LIBRARY, &library});
    // An addition repeats the state object's own configuration.
    D3D12_GLOBAL_ROOT_SIGNATURE root = {m_root.Get()};
    D3D12_RAYTRACING_SHADER_CONFIG shaderConfig = {512, 8};  // ShapeCall, with a surface call's input and values
    D3D12_RAYTRACING_PIPELINE_CONFIG pipelineConfig = {1};
    D3D12_STATE_OBJECT_CONFIG config = {D3D12_STATE_OBJECT_FLAG_ALLOW_STATE_OBJECT_ADDITIONS};
    subobjects.push_back({D3D12_STATE_SUBOBJECT_TYPE_GLOBAL_ROOT_SIGNATURE, &root});
    subobjects.push_back({D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_SHADER_CONFIG, &shaderConfig});
    subobjects.push_back({D3D12_STATE_SUBOBJECT_TYPE_RAYTRACING_PIPELINE_CONFIG, &pipelineConfig});
    subobjects.push_back({D3D12_STATE_SUBOBJECT_TYPE_STATE_OBJECT_CONFIG, &config});
    D3D12_STATE_OBJECT_DESC desc = {D3D12_STATE_OBJECT_TYPE_RAYTRACING_PIPELINE, (UINT)subobjects.size(), subobjects.data()};
    ComPtr<ID3D12StateObject> stateObject;
    HRESULT hr = S_OK;
    if (parent) {
        ComPtr<ID3D12Device7> device7;
        CHECK_HR(m_device.As(&device7));
        hr = device7->AddToStateObject(&desc, parent, IID_PPV_ARGS(&stateObject));
    } else {
        hr = m_device->CreateStateObject(&desc, IID_PPV_ARGS(&stateObject));
    }
    if (FAILED(hr)) throw ShaderError(std::format("the shape callables' state object could not be made (0x{:08X})", (unsigned)hr));
    return stateObject;
}

void ShapeCalls::WriteTables() {
    ComPtr<ID3D12StateObjectProperties> properties;
    CHECK_HR(m_stateObject.As(&properties));
    auto identifier = [&](const std::string& name) {
        void* id = properties->GetShaderIdentifier(Wide(name).c_str());
        if (!id) Fatal("the state object has no shader %s", name.c_str());
        return id;
    };

    uint8_t* data = nullptr;
    CHECK_HR(m_rayGenTable->Map(0, nullptr, (void**)&data));
    for (size_t i = 0; i < kPasses.size(); ++i) memcpy(data + i * kRayGenStride, identifier(kPasses[i].second), kRecord);
    m_rayGenTable->Unmap(0, nullptr);

    m_callableTableSize = (uint64_t)m_plan.slotUnits.size() * kRecord;
    if (m_callableTableSize == 0) return;
    if (!m_callableTable || m_callableTable->GetDesc().Width < m_callableTableSize)
        m_callableTable = CreateBuffer(m_device.Get(), m_callableTableSize, D3D12_HEAP_TYPE_UPLOAD);
    CHECK_HR(m_callableTable->Map(0, nullptr, (void**)&data));
    for (size_t slot = 0; slot < m_plan.slotUnits.size(); ++slot)
        memcpy(data + slot * kRecord, identifier(ExportName(m_plan.units[m_plan.slotUnits[slot]])), kRecord);
    m_callableTable->Unmap(0, nullptr);
}

void ShapeCalls::Dispatch(ID3D12GraphicsCommandList* cmd, Pass pass, uint32_t width, uint32_t height, uint32_t depth) const {
    if (width == 0 || height == 0 || depth == 0) return;
    ComPtr<ID3D12GraphicsCommandList4> list;
    CHECK_HR(cmd->QueryInterface(IID_PPV_ARGS(&list)));
    list->SetPipelineState1(m_stateObject.Get());
    D3D12_DISPATCH_RAYS_DESC desc = {};
    desc.RayGenerationShaderRecord = {m_rayGenTable->GetGPUVirtualAddress() + (uint64_t)pass * kRayGenStride, kRecord};
    if (m_callableTableSize) desc.CallableShaderTable = {m_callableTable->GetGPUVirtualAddress(), m_callableTableSize, kRecord};
    desc.Width = width;
    desc.Height = height;
    desc.Depth = depth;
    list->DispatchRays(&desc);
}
