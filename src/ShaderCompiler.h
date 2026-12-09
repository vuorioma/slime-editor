#pragma once

#include "Common.h"
#include "core/Shape.h"

#include <slang-com-ptr.h>
#include <slang.h>

#include <functional>
#include <future>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// A shader that does not compile: what holds Slang's diagnostics, with file, line and column.
class ShaderError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

// Compiles Slang modules from the shader directory to DXIL through the Slang C++ API. Every compile throws
// ShaderError when the code is wrong.
//
// With a cache directory, compiled code is kept there and reused while every input is the same:
// the shader directory's files, the source modules, the defines, the entry point and the Slang version. Any
// change to them compiles afresh.
class ShaderCompiler {
public:
    using Entries = std::vector<std::pair<std::string, std::string>>;  // (module, entry point)
    using Defines = std::vector<std::pair<std::string, std::string>>;  // (name, value): preprocessor macros of every module

    // A module whose source the program gives: generated at run time (the scene module), or a shape file it read.
    struct Module {
        std::string name;
        std::string source;
        std::string path;  // what diagnostics call it; name.slang when empty
    };
    using Modules = std::vector<Module>;

    struct Session {
        Slang::ComPtr<slang::IGlobalSession> global;
        Slang::ComPtr<slang::ISession> session;
    };

    ShaderCompiler();
    ~ShaderCompiler();

    // Without cacheDir, every Compile compiles.
    void Init(const char* shaderDir, const std::string& cacheDir = {}, const Defines& defines = {});

    // Adds a source module; other modules can then import it by name, so a module goes in after the ones it imports.
    void AddSourceModule(const std::string& moduleName, const std::string& source, const std::string& path = {});
    // Drops every source module, for another scene's: later compiles see only the shader directory until more are added.
    void ClearSourceModules();

    // What a shape's module declares: its struct and the fields of its Params (see IShape in
    // slang/sdf/core.slang). A shape file's module must have been added, and holds one shape; a module of the
    // shader directory, such as sdf.primitives, may hold several, and type picks one.
    ShapeLayout ReflectShape(const std::string& moduleName, const std::string& type = {}) const {
        return ReflectShape(m_main.session, moduleName, type);
    }
    // Runs reflect with the session that holds the source modules added so far, and returns what it does.
    template <class Reflect>
    auto ReflectScene(const Reflect& reflect) const {
        return reflect(m_main.session.get());
    }
    static ShapeLayout ReflectShape(slang::ISession* session, const std::string& moduleName, const std::string& type = {});
    static ShapeLayout ReflectShape(slang::ISession* session, const Shape& shape) { return ReflectShape(session, shape.Module(), shape.Type()); }
    // What reflection finds in each of shapes, in a session of its own that holds files: any thread.
    std::vector<ShapeLayout> ReflectShapes(const Modules& files, const std::vector<const Shape*>& shapes) const;

    // Returns DXIL bytecode for one entry point of a module (e.g. "march/march", "csMain").
    std::vector<uint8_t> Compile(const char* moduleName, const char* entryPoint);

    // Compile for several entry points (module, entry point) at once: those not cached each on a
    // thread of their own, with a Slang session of their own (a session is not thread-safe).
    std::vector<std::vector<uint8_t>> CompileAll(const Entries& entries);

    // A compile of entries with other source modules, for when the shapes change while the program runs: files,
    // and then the modules generate makes from a session that holds them (it reflects the files there; it runs on
    // the compile's thread). StartRebuild runs it on threads of its own and leaves the compiler as it was, so the
    // old code stays in use; Adopt then makes the new modules the compiler's, for every later compile. A rebuild
    // that failed has its error, which Adopt must not be given.
    using Generator = std::function<Modules(slang::ISession* session)>;
    struct Rebuilt {
        std::string error;  // empty when it compiled
        Modules modules;
        uint64_t inputsHash = 0;
        Session main;
        std::vector<std::vector<uint8_t>> codes;  // per entry
    };
    std::future<Rebuilt> StartRebuild(const Modules& files, const Generator& generate, const Entries& entries) const;
    void Adopt(Rebuilt rebuilt);

    // A DXIL library (lib_6_6) of one entry point, for a ray tracing pipeline: the entry's module, a source module of
    // modules or one of the shader directory, after modules (each after the ones it imports).
    struct LibraryJob {
        Modules modules;
        std::string module;
        std::string entry;
    };
    // Starts the threads CompileLibraries runs on, each with a session of its own that loads the shape library (sdf)
    // and the shape calls (march/shapes) as it starts, so that a library compiles without that setup.
    void StartLibraryWorkers();
    // Every job's library, from the cache or compiled on the library threads. Throws ShaderError, with the first
    // job's error, when one does not compile. One call at a time; any thread.
    std::vector<std::vector<uint8_t>> CompileLibraries(const std::vector<LibraryJob>& jobs);

    // With the environment variable ENGINE_SHADER_TIMING set, compiles skip the cache and run one at a time, and
    // each prints the time of every stage: module loading, linking, code generation and, within it, DXC.
    bool Timing() const { return m_timing; }

private:
    // A session over the shader directory, with these source modules, for profile (lib_6_6 for libraries).
    Session CreateSession(const Modules& modules, const char* profile = "sm_6_6") const;
    // Every entry, from the cache or compiled: the first missing one with main, the others each on a thread with a
    // session of its own (a session is not thread-safe).
    std::vector<std::vector<uint8_t>> CompileEntries(const Entries& entries, const Modules& modules, uint64_t inputsHash,
                                                     slang::ISession* main) const;
    uint64_t InputsHash(const Modules& modules) const;
    void LoadSourceModule(slang::ISession* session, const Module& module) const;
    std::vector<uint8_t> CompileWith(slang::ISession* session, const char* moduleName, const char* entryPoint) const;

    // Where an entry point's code is cached, for these inputs; empty without a cache.
    std::string CachePath(const char* moduleName, const char* entryPoint, uint64_t inputsHash) const;
    static bool ReadCached(const std::string& path, std::vector<uint8_t>& code);
    static void WriteCached(const std::string& path, const std::vector<uint8_t>& code);

    std::string m_shaderDir;
    Defines m_defines;
    Session m_main;
    Modules m_sourceModules;
    std::string m_cacheDir;
    uint64_t m_baseHash = 0;    // the shader directory, the defines and the Slang version
    uint64_t m_inputsHash = 0;  // and the source modules so far
    bool m_timing = false;

    struct LibraryPool;
    struct LibraryWorker;
    void RunLibraryWorker();
    std::vector<uint8_t> CompileLibrary(LibraryWorker& worker, const LibraryJob& job) const;
    std::unique_ptr<LibraryPool> m_pool;
};
