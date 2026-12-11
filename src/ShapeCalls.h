#pragma once

// The scene's shapes as callable shaders, and the passes that call them (slang/march/shapes.slang).
//
// Each part of each shape is a unit of its own: a callable shader that answers every kind of call (its distance, its
// material, its box and, with analytic normals, its gradient), reads the Object's Params and runs the part's code, so
// that a part goes through Slang, DXC and the driver once. A unit is named by a
// hash of its code, so a part an edit leaves alone keeps its compiled code, and parts with the same code share it. The
// passes that call shapes (the march, its tile depth, reflections and transparency, and the Objects' boxes) are ray
// generation shaders of one ray tracing state object, which holds no shape code: they compile once, and the units are
// added to the state object as they first appear (AddToStateObject), without compiling anything else again.
//
// A scene's Objects name their part's slot (GpuObject::callable): its shape's first slot (ShapeSlot) plus its part, or
// plus its part count for a shadow entry, which is its record in the callable shader table.
//
// A procedural material (a material file whose values depend on the point or its Params) is a unit of its own too,
// after the shapes': its callable gives the material's values at a hit (kCallSurface), and its slot is the material's
// (GpuMaterial::callable, MaterialSlot). Parts hold no material code, so a shape's edit compiles no material and a
// material's edit no shape.

#include "Common.h"
#include "ShaderCompiler.h"
#include "core/Scene.h"

#include <d3d12.h>

#include <cstdint>
#include <string>
#include <unordered_set>
#include <vector>

class ShapeCalls {
public:
    // The ray generation shaders, in the order of the ray generation table.
    enum class Pass : uint32_t { TileDepth, March, Reflect, Transmit, Bounds, Count };

    // Compiles the passes (or reads them from the compiler's cache) and makes the state object, with no shapes yet.
    // gradients: whether each part's analytic gradient is compiled too, for analytic normals; without, only the parts
    // that displace by a volume have theirs, as their distance has creases. Throws ShaderError, and when the device has
    // no ray tracing tier 1.1.
    void Init(ID3D12Device* device, ID3D12RootSignature* root, ShaderCompiler& compiler, bool gradients);

    // A unit: the modules its code needs, and the module of its callable, named by hash.
    struct Unit {
        std::string hash;
        ShaderCompiler::Modules modules;  // what the callables' module imports from source, then that module
        bool shadow = false;              // a shadow shape: no gradient
    };
    // What a scene's shapes and materials call: the first slot of each of Scene::shapes, the slot of each of
    // Scene::materials (kInvalidIndex for one that is not procedural), and each slot's unit.
    struct Plan {
        std::vector<uint32_t> shapeSlots;
        std::vector<uint32_t> materialSlots;
        std::vector<uint32_t> slotUnits;
        std::vector<Unit> units;
    };
    // layouts are the scene's shapes' (in the order of Scene::shapes).
    Plan MakePlan(const Scene& scene, const std::vector<ShapeLayout>& layouts) const;

    // The plan's units that the state object lacks, compiled and added to a new state object. Any thread, while the
    // old one is in use; one at a time. Throws ShaderError.
    struct Prepared {
        Plan plan;
        ComPtr<ID3D12StateObject> stateObject;
        std::vector<std::string> added;  // the exports added
    };
    Prepared Prepare(Plan plan) const;
    // Puts prepared in use: its state object, and the tables for its plan. The GPU must be done with the old ones.
    void Adopt(Prepared prepared);

    // The first slot of a shape of the plan in use.
    uint32_t ShapeSlot(uint32_t shape) const { return m_plan.shapeSlots[shape]; }
    const std::vector<uint32_t>& ShapeSlots() const { return m_plan.shapeSlots; }
    // The slot of each material of the plan in use, kInvalidIndex for one that is not procedural.
    const std::vector<uint32_t>& MaterialSlots() const { return m_plan.materialSlots; }

    // Runs pass over width x height x depth threads (DispatchRaysIndex), with the root signature and its arguments
    // as the command list has them.
    void Dispatch(ID3D12GraphicsCommandList* cmd, Pass pass, uint32_t width, uint32_t height = 1, uint32_t depth = 1) const;

private:
    // The libraries of jobs (codes, one per job) added to parent, or a new state object of them. Each exports only its
    // job's entry: the functions it calls are named alike in every unit's library, and stay its own.
    ComPtr<ID3D12StateObject> Grow(ID3D12StateObject* parent, const std::vector<ShaderCompiler::LibraryJob>& jobs,
                                   const std::vector<std::vector<uint8_t>>& codes) const;
    void WriteTables();

    ComPtr<ID3D12Device5> m_device;
    ComPtr<ID3D12RootSignature> m_root;
    ShaderCompiler* m_compiler = nullptr;
    bool m_gradients = false;
    ComPtr<ID3D12StateObject> m_stateObject;
    std::unordered_set<std::string> m_exports;  // the units' callables in the state object
    Plan m_plan;
    ComPtr<ID3D12Resource> m_rayGenTable;    // a record per Pass, each at a table's alignment
    ComPtr<ID3D12Resource> m_callableTable;  // a record per slot
    uint64_t m_callableTableSize = 0;        // in bytes, of the plan in use
};
