#pragma once

// Shapes: what an Object looks like. A shape is written in Slang (see README.md): one .slang file that declares a
// struct with Params, bounds and eval (IShape in slang/sdf/core.slang). Or it is written in Slime (slime/docs/SKILL.md):
// a .slime file, which loading evaluates and turns into such a Slang file, with its bounds worked out and its
// material slots named, and writes beside it as the .slang of the same name. C++ names the file, places Objects that show it, gives each slot its material and sets the
// values of Params per Object. Nothing here evaluates a shape: that only happens on the GPU.
//
// This is the part that needs no compiler: the file and the files it imports (ShapeModule), the values of an
// Object's Params and how they are packed for the params buffer (ShapeLayout, which Slang reflection fills in:
// ShaderCompiler::ReflectShape).

#include "core/Math.h"

#include <cstdint>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

struct Skeleton;

// A problem with a shape file or with the values an Object gives its Params.
class ShapeError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
    // A Slime file's error: where it is, line and column from 1; 0 when the error is not in the file's text.
    ShapeError(const std::string& message, uint32_t line, uint32_t column) : std::runtime_error(message), line(line), column(column) {}

    uint32_t line = 0;
    uint32_t column = 0;
};

// The value of one field of a shape's Params: up to four numbers.
struct ParamValue {
    float v[4] = {};
    uint32_t count = 1;

    ParamValue() = default;
    ParamValue(float x) : v{x} {}
    ParamValue(double x) : v{(float)x} {}
    ParamValue(int x) : v{(float)x} {}
    ParamValue(uint32_t x) : v{(float)x} {}
    ParamValue(float2 a) : v{a.x, a.y}, count(2) {}
    ParamValue(float3 a) : v{a.x, a.y, a.z}, count(3) {}
    ParamValue(float4 a) : v{a.x, a.y, a.z, a.w}, count(4) {}

    bool operator==(const ParamValue& o) const {
        return count == o.count && v[0] == o.v[0] && v[1] == o.v[1] && v[2] == o.v[2] && v[3] == o.v[3];
    }
};

// The values of a shape's Params for one Object, by field name.
using ShapeParams = std::map<std::string, ParamValue, std::less<>>;
// The joints an Object's Bone fields follow: field name to joint name in its rig's skeleton.
using BoneBindings = std::map<std::string, std::string, std::less<>>;

// A shape: a file, with its text as it was read, or one of the primitives built into the shader core
// (slang/sdf/primitives.slang). Copies share it.
class Shape {
public:
    // A .slang file with a .slime file beside it is the .slime file's: loading reads that, and writes the .slang again
    // when it is not what the .slime file makes. The shape's path is the .slime file's, which reloading watches. Throws
    // ShapeError when the file cannot be read or written, or a .slime file has an error.
    static Shape Load(const std::string& path);
    // The shape of a .slime file's text, as Load would make it from the file, but writing nothing: for text not saved
    // yet. path is the file's, which errors name. warnings, when given, gets what compiles but may not do what it
    // seems to, each a line of text. Throws ShapeError, with the line and column of the error in text.
    static Shape FromSlimeText(const std::string& path, const std::string& text, std::vector<std::string>* warnings = nullptr);
    // A shape from text; path is what errors call it and where its imports are looked for.
    static Shape FromSource(std::string path, std::string source);
    // The primitive of this struct in slang/sdf/primitives.slang, such as "Box" (see core/Primitives.h).
    static Shape Builtin(const std::string& type);

    // What tells shapes apart: a file's path, or builtin:<type>.
    const std::string& Path() const { return m_file->path; }
    const std::string& Source() const { return m_file->source; }  // empty for a built-in one
    bool IsBuiltin() const { return !m_file->type.empty(); }
    // The Slang module the shape is in: a file's name without the folder and the extension, or sdf.primitives.
    std::string Module() const;
    // The name of each material slot of a .slime file's shape, @wood or @rusty-iron/lid without the @, which the
    // scene binds to a material by name (Scene::Add, Object::materialNames): slot 0 is "default", the fallback that a
    // part inside no paint is painted with. Empty for a Slang one, whose slots are numbers.
    const std::vector<std::string>& MaterialSlots() const { return m_file->materials; }
    // Whether a .slime file's shape paints anything with the fallback, slot 0.
    bool PaintsFallback() const { return m_file->fallback; }
    // A .slime file's shape's parameters' defaults, which Scene::Add gives an Object for what it leaves out; empty for
    // a Slang shape, whose Objects give every value.
    const ShapeParams& ParamDefaults() const { return m_file->paramDefaults; }
    // A .slime file's shape's parameters, by field name, in the order its Params lists them, each with its Slang type:
    // float, int, float2 to float4, or uint for a bool. Empty for a Slang shape.
    const std::vector<std::pair<std::string, std::string>>& ParamTypes() const { return m_file->paramTypes; }
    // The struct that is the shape: empty for a file, which holds one.
    const std::string& Type() const { return m_file->type; }
    // A .slime file's shape's parts, each a module of its own (slime::SlangShape::partSources), which the renderer
    // compiles apart; one for a shape that is one. Empty for a Slang shape.
    const std::vector<std::string>& PartSources() const { return m_file->partSources; }
    // The volumes a .slime file's shape reads (its displaces'), by name ('-' as '_'): fields of its Params after its
    // parameters, a Volume named volume_<name> each. Empty for a Slang shape, whose Volume fields reflection finds.
    const std::vector<std::string>& Volumes() const { return m_file->volumes; }

private:
    struct File {
        std::string path;
        std::string source;
        std::string type;
        std::vector<std::string> materials;
        bool fallback = false;
        ShapeParams paramDefaults;
        std::vector<std::pair<std::string, std::string>> paramTypes;
        std::vector<std::string> partSources;
        std::vector<std::string> volumes;
    };
    std::shared_ptr<const File> m_file;
};

// One Slang module of a scene's shapes: a shape file, or a file one of them imports from its own folder.
struct ShapeModule {
    std::string name;
    std::string path;
    std::string source;
};

// The modules files need, each after the ones it imports: the files themselves and, read from disk, the files they
// import (import pointed_arch; is pointed_arch.slang beside the importing file, or else in one of libraryFolders).
// Imports found in neither are the engine's (import sdf;). Built-in shapes are the engine's and need none. Throws
// ShapeError when two files share a module name or a file imports itself through others.
std::vector<ShapeModule> CollectShapeModules(const std::vector<Shape>& files, const std::vector<std::string>& libraryFolders = {});

// The shape library's folders, content/shapes: the shape files there can be imported from any shape file by name
// (import fluted_column;).
const std::vector<std::string>& ShapeLibraryFolders();

// One field of a shape's Params.
struct ParamField {
    enum class Type { Float, Int, Uint, Bone, Volume };
    std::string name;
    Type type = Type::Float;
    uint32_t components = 1;  // 1 for a scalar or a Bone, 2 to 4 for a vector, 2 for a Volume (its texture and blocks)
    uint32_t offset = 0;      // of its first value in the Object's span of the params buffer
};

// What reflection finds in a shape file: its struct and the fields of its Params, in the order they are declared,
// which is the order of an Object's values in the params buffer (one 32-bit value per component).
struct ShapeLayout {
    std::string module;
    std::string type;
    std::vector<ParamField> fields;
    // The kParts of a shape in parts (IShapeParts in slang/sdf/core.slang); 0 for a shape that is one, its bounds
    // and eval.
    uint32_t parts = 0;
    // Whether it has a shadow shape (IShadowShape): shadowBounds and shadow.
    bool shadow = false;

    uint32_t PartCount() const { return parts == 0 ? 1 : parts; }
    uint32_t Size() const { return fields.empty() ? 0 : fields.back().offset + fields.back().components; }
    bool Rigged() const;  // has a Bone field
    // The names of the volumes its Volume fields read (VolumeOfField), in the order Params lists them.
    std::vector<std::string> Volumes() const;
    const ParamField* Find(std::string_view name) const;
};

// The layout of Params of these Slang types, by field name, in order (float, int, float2 to float4, uint for a bool, or
// Volume): a
// .slime file's shape's (Shape::ParamTypes) or a material file's (Material::paramTypes), as reflection would find it.
ShapeLayout LayoutOf(const std::vector<std::pair<std::string, std::string>>& types, const std::string& module, const std::string& type);

// A volume (slang/sdf/volume.slang) as the GPU has it: the descriptors of its texture and of its blocks' buffer.
struct VolumeRef {
    uint32_t texture = 0;
    uint32_t blocks = 0;
};
// The volume of each Volume field of a shape's Params, by the volume's name (VolumeOfField).
using VolumeBindings = std::map<std::string, VolumeRef, std::less<>>;

// The volume a Volume field reads: its name without volume_ (volume_rust_spread reads rust_spread).
std::string VolumeOfField(const std::string& field);

// The volume file named name (rust_spread.dds; '-' and '_' alike) in the first of the shape's folder's volumes/ (when
// shapeFolder is given), the scene's folder's volumes/ (when sceneFolder is) and the library's, content/volumes/; empty
// when none has it.
std::string FindVolume(const std::string& name, const std::string& shapeFolder, const std::string& sceneFolder);

// What a .slime file's shape declares, from its parameters and volumes: no compile needed. The callables call its parts
// as PartShape (ShapeCalls).
ShapeLayout SlimeLayout(const Shape& shape);

// An Object's values as they go into the params buffer: floats as their bits, a Bone as its joint's index in
// skeleton, a Volume as the volume volumes binds its name to. Throws ShapeError for a field without a value, a value for
// a field Params does not have, a value with the wrong number of components, a Bone field that is not bound, a joint
// the skeleton does not have, or a volume volumes does not have. Without volumes, Volume fields are left 0: for checking
// the values alone.
std::vector<uint32_t> PackParams(const ShapeLayout& layout, const ShapeParams& params, const BoneBindings& bones, const Skeleton* skeleton,
                                 const VolumeBindings* volumes = nullptr);
