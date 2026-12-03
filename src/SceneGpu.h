#pragma once

#include "Common.h"
#include "DescriptorHeap.h"
#include "GpuProfiler.h"
#include "GpuResources.h"
#include "PipelineCache.h"
#include "ShaderCompiler.h"
#include "common/Shared.h"
#include "core/Scene.h"
#include "core/SkyMap.h"
#include "core/SunVisibility.h"

#include <d3d12.h>

#include <chrono>
#include <functional>
#include <string>
#include <thread>

// A Scene's data on the GPU: buffers of Objects, materials and point lights, with the base color textures the
// materials use, the values of the shapes' Params (laid out as layouts say, one per shape of the Scene: what
// reflection found in its file), and the Object BVH over the Objects' boxes, and the static Objects' sun visibility (cached in
// cacheDir). The shapes themselves are the generated `scene` Slang module, which the Renderer adds.
class SceneGpu {
public:
    // With validateBvh, each BVH build is copied back and checked on the CPU (CheckBvh). progress is
    // called before each step with what it is, for the loading screen.
    void Init(ID3D12Device* device, DescriptorHeap& heap, DescriptorHeap& samplerHeap, Uploader& uploader, PipelineCache& pipelines,
              const Scene& scene, const std::vector<ShapeLayout>& layouts, const std::string& textureDir, const std::string& cacheDir,
              bool validateBvh, const std::function<void(const std::string&)>& progress);

    static constexpr uint32_t kSpawnMaterialSlots = 8;

    // Fills the environment and scene fields of the frame constants.
    void FillFrameConstants(FrameConstants& constants) const;

    // The scene's fog (Environment::fogDensity), which the stats window changes while the scene runs.
    float& FogDensity() { return m_environment.fogDensity; }

    // Moves a dynamic Object of the scene to world, for the frame WriteMovedObjects records. Only dynamic Objects
    // move. Its motion vectors come from where it was last frame, unless it was hidden or not yet placed: then it
    // appears where it is, without motion.
    void PlaceObject(uint32_t sceneObject, const Transform& world);
    // Takes a dynamic Object out of the frame: it moves far away and no longer counts toward the scene bounds.
    void HideObject(uint32_t sceneObject);
    // Spawn slots for Objects added at run time: the next count Objects of the scene, after the ones it had at Init
    // and the slots before. Each is a dynamic entry, hidden, with room for kSpawnMaterialSlots materials and the
    // values of any shape. The buffers the entries size are made again, so the GPU must be done with the frames before.
    void AddSpawnSlots(uint32_t count);
    // Puts scene's Object in the spawn slot sceneObject on the GPU: its shape, materials, shadow tint and values. It
    // shows once placed. Until the GPU's box for it comes back, a few frames on, it is drawn within its colliders'.
    // Throws std::invalid_argument for a shape in parts or with a shadow shape, a rig, or too many materials, and
    // ShapeError when the values do not fit the shape's Params.
    void Spawn(const Scene& scene, uint32_t sceneObject);
    // Places a rigged Object as PlaceObject does, with its bones in pose (SamplePose in core/Rig.h). Call it
    // every frame: the pose before becomes last frame's, which the motion vectors are taken from.
    void PoseObject(uint32_t sceneObject, const Transform& world, Pose pose);
    // After the shape files changed: takes their new layouts, every Object's shape entry and values, and the static
    // Objects' new boxes, and with them the BVH's and the scene's. Dynamic Objects take theirs when next placed.
    // Where the layouts changed, the GPU must be done with the frames before.
    void UpdateShapes(const Scene& scene, const std::vector<ShapeLayout>& layouts, PipelineCache& pipelines);
    // The values of an Object's Params changed: they reach the next frame. Throws ShapeError when they do not fit
    // the shape's Params, and leaves the values from before.
    void SetParams(uint32_t sceneObject, const Object& object);
    // Keeps the object table and the Params' values as they were as last frame's, then copies the placed Objects
    // into the object table, the changed values into the params buffer and the posed Objects' bones into the poses
    // buffer, through the upload ring.
    void WriteMovedObjects(ID3D12GraphicsCommandList* cmd, UploadRing& ring);

    // The Objects' boxes come from the GPU, which calls each shape's bounds function (slang/accel/bounds.slang).
    // Every Object's, now: runs the pass, waits for it and reads the boxes back, then takes the static Objects'
    // into the BVH and the scene's bounds. Init does this; so must the frame after the values of a static Object's
    // Params changed (BoundsStale). The GPU must be done with the frames before.
    void ComputeBounds(PipelineCache& pipelines);
    bool BoundsStale() const { return m_boundsStale; }
    // The dynamic Objects', every frame: records the pass after WriteMovedObjects, so the frame's passes read boxes
    // for where the Objects are and what their Params and bones are now. frameSlot is the frame's index among the
    // frames in flight; once it has finished on the GPU, ReadDynamicBounds takes its boxes for the CPU, which
    // places the Objects with them from then on.
    void RecordDynamicBounds(ID3D12GraphicsCommandList* cmd, PipelineCache& pipelines, GpuProfiler& profiler, uint32_t frameSlot);
    void ReadDynamicBounds(uint32_t frameSlot);
    // The box around an Object in the world as the CPU has it: exact for a static Object, a little large and a
    // few frames late for a dynamic one. Empty for an Object that is not drawn.
    Aabb WorldBounds(uint32_t sceneObject) const;

    // Records the Object BVH builds (slang/accel/bvh.slang): the static Objects' if they changed since the last one
    // (the first frame always builds it), and the dynamic Objects' two every frame, over the boxes
    // RecordDynamicBounds gave them. The frame constants must be bound. Leaves the BVH nodes ready to read as a
    // non-pixel shader resource.
    void BuildBvh(ID3D12GraphicsCommandList* cmd, PipelineCache& pipelines, GpuProfiler& profiler);

    // A validated build was recorded: once its frame has finished on the GPU, call CheckBvh, which
    // checks the GPU's tree against the Object boxes and stops with an error if it is wrong.
    bool BvhCheckPending() const { return m_bvhCheckPending; }
    void CheckBvh();

    // Whether the sun visibility is still to be baked: Init found none cached. Frames shade with live
    // shadows and ambient occlusion until it is done.
    bool BakePending() const { return m_bake.pending; }
    // Whether that bake finds emitter patches (csFindEmitters): the scene has emissive static Objects.
    bool BakeFindsEmitters() const { return m_bake.pending && m_bake.emitters; }
    // Records the next part of a pending bake into the frame: the next brick slices to sort (csClassifyBakeBricks),
    // then the next bricks to bake (csBakeSunVisibility). The frame constants must be bound. True when it recorded the
    // last of either, with its copy back: call FinishBake once that frame has finished on the GPU.
    bool ContinueBake(ID3D12GraphicsCommandList* cmd, PipelineCache& pipelines, GpuProfiler& profiler);
    // After the sorting: makes the atlases for the bricks counted, or sorts again with coarser voxels when they would
    // take more than the budget. After the baking: puts the baked sun visibility to use, and caches it on a thread of
    // its own.
    void FinishBake();

    // Joins the cache writer and gives every descriptor back to the heap, for the scene loaded next. The GPU must be
    // done with the scene.
    ~SceneGpu();

    uint32_t ObjectCount() const { return m_drawnObjectCount; }  // the Objects drawn
    uint32_t EntryCount() const { return m_objectCount; }        // their entries: one per part of each one's shape
    // What reflection found in each shape file, as the entries are laid out by.
    const std::vector<ShapeLayout>& Layouts() const { return m_layouts; }
    uint32_t ShapeCount() const { return m_shapeCount; }
    uint32_t TextureCount() const { return (uint32_t)m_textures.size(); }
    uint64_t SunVisibilityBytes() const { return m_sunVisibilityBytes; }

private:
    // A structured buffer with an SRV; an empty array gets one zeroed element so the view is valid.
    template <class T>
    uint32_t CreateStructuredBuffer(const std::vector<T>& elements, ComPtr<ID3D12Resource>& buffer,
                                    D3D12_RESOURCE_FLAGS flags = D3D12_RESOURCE_FLAG_NONE);

    // A default-heap buffer with a structured UAV, for buffers the GPU writes.
    uint32_t CreateUavBuffer(uint32_t elementCount, uint32_t stride, ComPtr<ID3D12Resource>& buffer);

    // An Object BVH, its build's scratch buffers, and the build's constants.
    struct BvhTree {
        ComPtr<ID3D12Resource> nodes, keys, values, parents, counters;
        uint32_t nodesSrv = 0;
        BvhBuildConstants build = {};
    };
    // Makes tree's buffers for count leaves: the Objects listed in leavesSrv (a StructuredBuffer<uint>), or for
    // kInvalidIndex the first count of the object table.
    void CreateBvhTree(BvhTree& tree, uint32_t count, uint32_t leavesSrv);
    void CreateBvhBuffers();
    void FreeBvhTree(BvhTree& tree);
    // Records tree's build passes; its nodes are left as unordered access.
    void RecordBvhBuild(ID3D12GraphicsCommandList* cmd, PipelineCache& pipelines, BvhTree& tree);

    // Reads the static Objects' sun visibility from the cache, or sets up its bake over the first
    // frames (ContinueBake). progress is called before each of its steps.
    void InitSunVisibility(const Scene& scene, const std::string& cacheDir, const std::function<void(const std::string&)>& progress);
    // Creates the sun visibility's SRV, so shading reads it.
    void UseSunVisibility();

    uint32_t LoadTexture(const std::string& path);
    // Loads the sky texture with mips, and sets the sun and sky irradiance from it.
    void LoadSky(const std::string& path);

    ID3D12Device* m_device = nullptr;
    DescriptorHeap* m_heap = nullptr;
    Uploader* m_uploader = nullptr;

    ComPtr<ID3D12Resource> m_objects;
    ComPtr<ID3D12Resource> m_previousObjects;  // the object table as last frame had it, for motion vectors
    ComPtr<ID3D12Resource> m_objectMaterials;
    std::vector<uint32_t> m_objectMaterialsCpu;
    bool m_objectMaterialsChanged = false;  // by Spawn, since the last WriteMovedObjects
    ComPtr<ID3D12Resource> m_materials;
    ComPtr<ID3D12Resource> m_lights;  // the live point lights
    // The live directional lights, and the baked lights of either kind, which only the bake reads.
    ComPtr<ID3D12Resource> m_directionalLights, m_bakedPointLights, m_bakedDirectionalLights;
    uint32_t m_directionalLightsSrv = 0, m_bakedPointLightsSrv = 0, m_bakedDirectionalLightsSrv = 0;
    uint32_t m_directionalLightCount = 0, m_bakedPointLightCount = 0, m_bakedDirectionalLightCount = 0;
    std::vector<ComPtr<ID3D12Resource>> m_textures;
    std::vector<uint32_t> m_textureSrvs;  // per texture, the sky's among them

    uint32_t m_objectsSrv = 0;
    uint32_t m_previousObjectsSrv = 0;
    uint32_t m_objectMaterialsSrv = 0;
    uint32_t m_materialsSrv = 0;
    uint32_t m_lightsSrv = 0;
    uint32_t m_skySrv = 0;
    uint32_t m_objectCount = 0;  // entries of the object table
    uint32_t m_drawnObjectCount = 0;
    uint32_t m_bvhCount = 0;  // the static Objects' entries: the BVH leaves, the first m_bvhCount of the objects
    std::vector<uint32_t> m_gpuIndex;     // per scene Object, its first entry in the object table (kInvalidIndex: no shape)
    std::vector<uint32_t> m_partCount;    // per scene Object, its entries there: its shape's parts, then any shadow entry
    std::vector<GpuObject> m_objectsCpu; // the object table as uploaded, with the placements applied
    std::vector<Transform> m_world;      // per entry of the object table, where the Object is

    // The bounds pass: the object table as the pass writes it, each entry's box in its shape's space as the pass
    // gives it and as last read back, and the readbacks: one of every box for ComputeBounds, and per frame in
    // flight one of the dynamic Objects' boxes.
    void DispatchBounds(ID3D12GraphicsCommandList* cmd, ID3D12PipelineState* pipeline, uint32_t first, uint32_t count);
    void ReadLocalBounds(ID3D12Resource* readback, uint32_t first, uint32_t count);
    // The static Objects' boxes as the BVH has them, the scene's bounds and the Morton frame, from the object table.
    void RebuildStaticBounds();
    // The box around the static Objects' boxes that are finite; empty (min > max) for none.
    Aabb FiniteStaticBounds() const;
    uint32_t m_objectsUav = 0;
    ComPtr<ID3D12Resource> m_localBoundsBuffer;
    uint32_t m_localBoundsUav = 0;
    ComPtr<ID3D12Resource> m_localBoundsReadback;
    std::vector<Aabb> m_localBounds;
    struct DynamicReadback {
        ComPtr<ID3D12Resource> buffer;
        bool written = false;  // by a frame, and not read since
    };
    std::vector<DynamicReadback> m_dynamicReadback;
    bool m_boundsStale = false;
    std::vector<uint32_t> m_movedObjects;  // entries placed since the last WriteMovedObjects
    std::vector<uint32_t> m_appearedObjects;  // of those, the ones that were not placed: last frame's is this frame's
    // Entries whose Params' values changed since the last WriteMovedObjects, and the ones flagged in it before: their
    // paramsChanged is set for one frame.
    std::vector<uint32_t> m_paramsChangedObjects;
    std::vector<uint32_t> m_paramsChangedBefore;
    // Per dynamic Object: whether it is placed in the frame, and where. The scene bounds grow to hold them.
    std::vector<bool> m_placed;
    std::vector<Aabb> m_placedBounds;
    uint32_t m_lightCount = 0;
    uint32_t m_shapeCount = 0;

    // The values of the Objects' shapes' Params, each Object's in its shape's layout order (PackParams). Returns
    // whether the offsets differ from the ones m_params holds. Throws ShapeError for values that do not fit.
    bool LayOutParams(const Scene& scene);
    std::vector<ShapeLayout> m_layouts;  // per shape of the Scene
    ComPtr<ID3D12Resource> m_params;
    uint32_t m_paramsSrv = 0;
    ComPtr<ID3D12Resource> m_previousParams;  // the params buffer as last frame had it, for motion vectors
    uint32_t m_previousParamsSrv = 0;
    std::vector<uint32_t> m_paramsCpu;
    std::vector<uint32_t> m_paramsOffset;  // per scene Object, its first value (kInvalidIndex: none)
    uint32_t m_spawnFirst = 0;             // the first spawn slot among the scene's Objects
    uint32_t SpawnSlotSize() const;        // the values a spawn slot has room for: the most any shape has
    bool m_paramsChanged = false;          // since the last WriteMovedObjects

    // The rigged Objects' bones. Each has a span of the poses buffer: its joints' matrices for this frame, then
    // as many for last frame, then as many for the rest pose, which stay (GpuBoneMatrix in Shared.h).
    struct RigSpan {
        uint32_t offset = 0;      // into the poses buffer
        uint32_t jointCount = 0;
        bool posed = false;       // PoseObject has been called: pose holds the last call's
        bool changed = false;     // since the last WriteMovedObjects
        std::vector<Transform> pose;
        std::vector<GpuBoneMatrix> matrices;  // the span as uploaded
    };
    ComPtr<ID3D12Resource> m_poses;
    uint32_t m_posesSrv = 0;
    std::vector<RigSpan> m_rigs;
    std::vector<uint32_t> m_rigIndex;  // per scene Object, its entry in m_rigs (kInvalidIndex: no rig)

    // The static Objects' BVH. Leaf boxes are kept for checking the GPU's tree.
    BvhTree m_bvh;
    ComPtr<ID3D12Resource> m_bvhReadback;
    std::vector<Aabb> m_leafBounds;
    // The dynamic Objects' BVHs, over the dynamic list and the shadow list.
    BvhTree m_dynamicBvh;
    BvhTree m_shadowBvh;
    bool m_bvhDirty = true;
    bool m_validateBvh = false;
    bool m_bvhCheckPending = false;

    DescriptorHeap* m_samplerHeap = nullptr;
    ComPtr<ID3D12Resource> m_staticObjects;
    ComPtr<ID3D12Resource> m_dynamicObjects;
    uint32_t m_staticObjectsSrv = 0;
    uint32_t m_dynamicObjectsSrv = 0;
    uint32_t m_staticObjectCount = 0;
    uint32_t m_dynamicObjectCount = 0;
    std::vector<uint32_t> m_dynamicObjectsCpu, m_shadowObjectsCpu;  // as uploaded
    // What the dynamic Objects cast shadows and occlusion with (FrameConstants::shadowObjectsIndex).
    ComPtr<ID3D12Resource> m_shadowObjects;
    uint32_t m_shadowObjectsSrv = 0;
    uint32_t m_shadowObjectCount = 0;

    // The bake (core/SunVisibility.h): its grid, the brick map, and an atlas per channel: the sun's, the point light
    // channel's for a scene with shadowing point lights, the tint channel's for one with transparent static Objects.
    SunVisibilityGrid m_bakeGrid;
    ComPtr<ID3D12Resource> m_bakeMap;
    uint32_t m_bakeMapSrv = kInvalidIndex;
    ComPtr<ID3D12Resource> m_sunVisibility;
    uint32_t m_sunVisibilitySrv = kInvalidIndex;
    ComPtr<ID3D12Resource> m_tintVisibility, m_pointVisibility, m_directionalVisibility;
    uint32_t m_tintVisibilitySrv = kInvalidIndex, m_pointVisibilitySrv = kInvalidIndex, m_directionalVisibilitySrv = kInvalidIndex;
    // The light channel's atlases, color and direction, for a scene with baked lights or emissive static Objects.
    ComPtr<ID3D12Resource> m_bakedLight, m_bakedDirection;
    uint32_t m_bakedLightSrv = kInvalidIndex, m_bakedDirectionSrv = kInvalidIndex;
    uint64_t m_sunVisibilityBytes = 0;
    // The emitter patches and their groups (GpuEmitter, GpuEmitterGroup), while a bake that has them is under way.
    ComPtr<ID3D12Resource> m_emitters, m_emitterGroups;
    uint32_t m_emittersSrv = kInvalidIndex, m_emitterGroupsSrv = kInvalidIndex;
    uint32_t m_emitterCount = 0, m_emitterGroupCount = 0;

    // A texture's copy back from the GPU, for the cache.
    struct BakeReadback {
        ComPtr<ID3D12Resource> buffer;  // set once the last slices are recorded
        D3D12_PLACED_SUBRESOURCE_FOOTPRINT footprint = {};
        UINT rows = 0;
        UINT64 bytes = 0;
    };
    // Records texture's copy into a new readback, and leaves texture ready to read.
    void RecordBakeReadback(ID3D12GraphicsCommandList* cmd, ID3D12Resource* texture, BakeReadback& readback);
    // The texels of a readback of a size texels texture, bytesPerTexel each, rows packed.
    static std::vector<uint8_t> ReadBakeReadback(const BakeReadback& readback, uint3 size, uint32_t bytesPerTexel);

    // A bake under way: its grid, how far it has got, and where it is cached once read back. It first sorts the bricks
    // into the map and the bricks list, then finds the emissive static Objects' patches in the listed bricks, when the
    // scene has any, then bakes the listed bricks into the atlases.
    enum class BakePhase { Classify, FindEmitters, Bake };
    struct Bake {
        bool pending = false;
        BakePhase phase = BakePhase::Classify;
        bool waiting = false;  // ContinueBake recorded a copy back, for FinishBake
        BakeChannels channels;
        bool emitters = false;  // whether it finds emitter patches for the light channel
        Aabb bounds;  // the static Objects', which the grid covers
        uint32_t next = 0;  // the next brick slice to sort, or the next atlas slot to bake
        uint32_t mapUav = kInvalidIndex;
        uint32_t uav = kInvalidIndex;
        uint32_t tintUav = kInvalidIndex;   // the tint channel's, when it is baked
        uint32_t pointVisibilityUav = kInvalidIndex, directionalVisibilityUav = kInvalidIndex;  // likewise
        uint32_t bakedLightUav = kInvalidIndex, bakedDirectionUav = kInvalidIndex;  // the light channel's, likewise
        ComPtr<ID3D12Resource> count, bricks;  // MarchConstants::bakeCountIndex and bakeBricksIndex
        uint32_t countUav = kInvalidIndex, bricksUav = kInvalidIndex;
        ComPtr<ID3D12Resource> countReadback;
        ComPtr<ID3D12Resource> foundEmitters, emittersReadback;  // csFindEmitters' list (emittersUavIndex), and its copy
        uint32_t foundEmittersUav = kInvalidIndex;
        uint64_t key = 0;
        std::string cacheDir;
        std::string path;
        std::chrono::steady_clock::time_point start;
        BakeReadback mapReadback;
        BakeReadback readback;
        BakeReadback tintReadback;
        BakeReadback pointVisibilityReadback;
        BakeReadback directionalVisibilityReadback;
        BakeReadback bakedLightReadback;
        BakeReadback bakedDirectionReadback;
    };
    // Starts sorting grid's bricks, in place of any earlier sorting.
    void StartBakeClassify(const SunVisibilityGrid& grid);
    // Groups the patches csFindEmitters found, read back, and uploads them and their groups for the bake.
    void UseFoundEmitters();
    // Gives the bake's descriptors back to the heap.
    void FreeBakeDescriptors();
    Bake m_bake;
    std::thread m_cacheWriter;

    Aabb m_bounds;
    float3 m_sunDirection = {0, 1, 0};
    float3 m_sunColor;
    std::array<float3, 9> m_skyIrradiance = {};
    Environment m_environment;
};
