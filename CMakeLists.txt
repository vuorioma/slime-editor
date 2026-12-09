cmake_minimum_required(VERSION 3.28)
project(sdf_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

# --- D3D12 Agility SDK + DXC (NuGet) -----------------------------------------
# Slang's DXIL backend loads dxcompiler.dll at runtime, so DXC ships next to the exe.
set(AGILITY_SDK_VERSION 1.620.2)
set(DXC_VERSION 1.9.2609.5)

include(cmake/NuGet.cmake)
nuget_fetch(Microsoft.Direct3D.D3D12 ${AGILITY_SDK_VERSION} AGILITY_SDK_DIR)
nuget_fetch(Microsoft.Direct3D.DXC ${DXC_VERSION} DXC_DIR)

# D3D12SDKVersion export is the minor version number (1.620.2 -> 620).
string(REGEX MATCH "^1\.([0-9]+)\." _ "${AGILITY_SDK_VERSION}")
set(AGILITY_SDK_EXPORT_VERSION ${CMAKE_MATCH_1})

# --- Upscalers: DLSS (NVIDIA NGX) and FSR 3.1 (AMD FidelityFX API) ------------------
# Only the headers, libraries and signed DLLs, fetched file by file from the tagged SDK repositories.
include(cmake/GitHubFiles.cmake)
set(DLSS_VERSION v310.9.16)
github_files(NVIDIA/DLSS ${DLSS_VERSION} DLSS_DIR
    LICENSE.txt
    include/nvsdk_ngx.h
    include/nvsdk_ngx_defs.h
    include/nvsdk_ngx_params.h
    include/nvsdk_ngx_helpers.h
    include/nvsdk_ngx_helpers_d3d.h
    include/nvsdk_ngx_defs_dlssd.h
    include/nvsdk_ngx_params_dlssd.h
    include/nvsdk_ngx_helpers_dlssd.h
    include/nvsdk_ngx_defs_dlssg.h
    include/nvsdk_ngx_params_dlssg.h
    include/nvsdk_ngx_helpers_dlssg.h
    lib/Windows_x86_64/x64/nvsdk_ngx_d.lib
    lib/Windows_x86_64/x64/nvsdk_ngx_d_dbg.lib
    lib/Windows_x86_64/rel/nvngx_dlss.dll)
# FidelityFX SDK 1.1.4: the last release whose upscaler is FSR 3.1, in one signed DLL, loaded at run time.
set(FFX_VERSION v1.1.4)
github_files(GPUOpen-LibrariesAndSDKs/FidelityFX-SDK ${FFX_VERSION} FFX_DIR
    LICENSE.txt
    ffx-api/include/ffx_api/ffx_api.h
    ffx-api/include/ffx_api/ffx_api.hpp
    ffx-api/include/ffx_api/ffx_api_types.h
    ffx-api/include/ffx_api/ffx_api_loader.h
    ffx-api/include/ffx_api/ffx_upscale.h
    ffx-api/include/ffx_api/ffx_upscale.hpp
    ffx-api/include/ffx_api/dx12/ffx_api_dx12.h
    ffx-api/include/ffx_api/dx12/ffx_api_dx12.hpp
    PrebuiltSignedDLL/amd_fidelityfx_dx12.dll)
# nlohmann/json reads and writes the editor's scene files (editor/SceneFile.cpp): one header.
set(JSON_VERSION v3.11.3)
github_files(nlohmann/json ${JSON_VERSION} JSON_DIR
    LICENSE.MIT
    single_include/nlohmann/json.hpp)

# --- Slang (prebuilt release) -------------------------------------------------
include(FetchContent)
set(SLANG_VERSION 2026.21)
FetchContent_Declare(slang
    URL "https://github.com/shader-slang/slang/releases/download/v${SLANG_VERSION}/slang-${SLANG_VERSION}-windows-x86_64.zip"
    DOWNLOAD_EXTRACT_TIMESTAMP FALSE)
FetchContent_MakeAvailable(slang)

# --- Dear ImGui and doctest -----------------------------------------------------
# SOURCE_SUBDIR points at a directory without a CMakeLists.txt, so FetchContent only downloads them.
set(IMGUI_VERSION 1.92.1)
FetchContent_Declare(imgui
    URL "https://github.com/ocornut/imgui/archive/refs/tags/v${IMGUI_VERSION}.tar.gz"
    DOWNLOAD_EXTRACT_TIMESTAMP FALSE
    SOURCE_SUBDIR _none)
set(DOCTEST_VERSION 2.4.12)
FetchContent_Declare(doctest
    URL "https://github.com/doctest/doctest/archive/refs/tags/v${DOCTEST_VERSION}.tar.gz"
    DOWNLOAD_EXTRACT_TIMESTAMP FALSE
    SOURCE_SUBDIR _none)
# cgltf reads the rigs (core/Rig.cpp): one header.
set(CGLTF_VERSION 1.15)
FetchContent_Declare(cgltf
    URL "https://github.com/jkuhlmann/cgltf/archive/refs/tags/v${CGLTF_VERSION}.tar.gz"
    DOWNLOAD_EXTRACT_TIMESTAMP FALSE
    SOURCE_SUBDIR _none)
# tinyexr reads OpenEXR skies (core/SkyMap.cpp): one header, with the bundled miniz for ZIP-compressed files.
set(TINYEXR_VERSION 1.0.13)
FetchContent_Declare(tinyexr
    URL "https://github.com/syoyo/tinyexr/archive/refs/tags/v${TINYEXR_VERSION}.tar.gz"
    DOWNLOAD_EXTRACT_TIMESTAMP FALSE
    SOURCE_SUBDIR _none)
# ImGuiColorTextEdit: the Slime editor's text editor (editor/), at a pinned commit (the repository has no tags),
# patched for an ImGui without its obsolete functions (cmake/PatchTextEditor.cmake).
set(TEXTEDIT_COMMIT ca2f9f1462e3b60e56351bc466acda448c5ea50d)
FetchContent_Declare(textedit
    URL "https://github.com/BalazsJako/ImGuiColorTextEdit/archive/${TEXTEDIT_COMMIT}.tar.gz"
    DOWNLOAD_EXTRACT_TIMESTAMP FALSE
    PATCH_COMMAND ${CMAKE_COMMAND} -DFILE=<SOURCE_DIR>/TextEditor.cpp -P "${CMAKE_SOURCE_DIR}/cmake/PatchTextEditor.cmake"
    SOURCE_SUBDIR _none)
FetchContent_MakeAvailable(imgui doctest cgltf tinyexr textedit)
# meshoptimizer: simplifies the meshes the editor exports (editor/Export.cpp).
set(MESHOPT_VERSION 0.22)
FetchContent_Declare(meshoptimizer
    URL "https://github.com/zeux/meshoptimizer/archive/refs/tags/v${MESHOPT_VERSION}.tar.gz"
    DOWNLOAD_EXTRACT_TIMESTAMP FALSE)
FetchContent_MakeAvailable(meshoptimizer)

add_library(imgui STATIC
    "${imgui_SOURCE_DIR}/imgui.cpp"
    "${imgui_SOURCE_DIR}/imgui_draw.cpp"
    "${imgui_SOURCE_DIR}/imgui_tables.cpp"
    "${imgui_SOURCE_DIR}/imgui_widgets.cpp"
    "${imgui_SOURCE_DIR}/backends/imgui_impl_win32.cpp"
    "${imgui_SOURCE_DIR}/backends/imgui_impl_dx12.cpp")
target_include_directories(imgui BEFORE PRIVATE "${AGILITY_SDK_DIR}/build/native/include")
target_include_directories(imgui PUBLIC "${imgui_SOURCE_DIR}" "${imgui_SOURCE_DIR}/backends")
target_compile_definitions(imgui PUBLIC IMGUI_DISABLE_OBSOLETE_FUNCTIONS)
target_link_libraries(imgui PUBLIC d3d12 dxgi)

add_library(imgui_textedit STATIC "${textedit_SOURCE_DIR}/TextEditor.cpp")
target_include_directories(imgui_textedit SYSTEM PUBLIC "${textedit_SOURCE_DIR}")
target_link_libraries(imgui_textedit PUBLIC imgui)

# --- Textures -------------------------------------------------------------------
# texconv (DirectXTex) compresses examples/*/textures/*.jpg to BC7 sRGB DDS files with mips.
set(TEXCONV_VERSION oct2025)
set(TEXCONV "${CMAKE_BINARY_DIR}/_tools/texconv-${TEXCONV_VERSION}.exe")
if(NOT EXISTS "${TEXCONV}")
    message(STATUS "Downloading texconv ${TEXCONV_VERSION}")
    file(DOWNLOAD "https://github.com/microsoft/DirectXTex/releases/download/${TEXCONV_VERSION}/texconv.exe" "${TEXCONV}.part"
         STATUS status TLS_VERIFY ON)
    list(GET status 0 code)
    if(NOT code EQUAL 0)
        list(GET status 1 message)
        message(FATAL_ERROR "Failed to download texconv: ${message}")
    endif()
    file(RENAME "${TEXCONV}.part" "${TEXCONV}")
endif()

# add_program_textures(name folder...): the images and skies in each folder to assets/<name>/textures/ in the build
# folder, as the target <name>_textures. A file whose stem an earlier folder already has is left out. JPGs and PNGs become DDS files; HDR skies are copied as they are (.hdr and .exr). Color
# maps are sRGB; ORM and normal maps (stems ending _ORM or _Normal) hold data, so they stay linear.
function(add_program_textures name)
    set(output_dir "${CMAKE_BINARY_DIR}/assets/${name}/textures")
    set(images)
    set(skies)
    set(seen)
    foreach(source_dir ${ARGN})
        file(GLOB source_files CONFIGURE_DEPENDS "${source_dir}/*.jpg" "${source_dir}/*.png" "${source_dir}/*.hdr" "${source_dir}/*.exr")
        foreach(source ${source_files})
            get_filename_component(file_name "${source}" NAME)
            get_filename_component(stem "${source}" NAME_WE)
            get_filename_component(extension "${source}" LAST_EXT)
            string(TOLOWER "${extension}" extension)
            if(extension STREQUAL ".hdr" OR extension STREQUAL ".exr")
                set(key "${file_name}")
            else()
                set(key "${stem}")
            endif()
            if(key IN_LIST seen)
                continue()
            endif()
            list(APPEND seen "${key}")
            if(key STREQUAL file_name)
                list(APPEND skies "${source}")
            else()
                list(APPEND images "${source}")
            endif()
        endforeach()
    endforeach()
    set(outputs)
    foreach(source ${images})
        get_filename_component(stem "${source}" NAME_WE)
        set(output "${output_dir}/${stem}.dds")
        if(stem MATCHES "_(ORM|Normal|Mask)$")
            set(format BC7_UNORM)
            set(srgb)
        else()
            set(format BC7_UNORM_SRGB)
            set(srgb -srgb)
        endif()
        add_custom_command(OUTPUT "${output}"
            COMMAND ${CMAKE_COMMAND} -E make_directory "${output_dir}"
            COMMAND "${TEXCONV}" -nologo -y -dx10 -f ${format} ${srgb} -m 0 -w 1024 -h 1024 -o "${output_dir}" "${source}"
            DEPENDS "${source}"
            COMMENT "Compressing ${name}/${stem}"
            VERBATIM)
        list(APPEND outputs "${output}")
    endforeach()
    foreach(source ${skies})
        get_filename_component(file_name "${source}" NAME)
        set(output "${output_dir}/${file_name}")
        add_custom_command(OUTPUT "${output}"
            COMMAND ${CMAKE_COMMAND} -E copy_if_different "${source}" "${output}"
            DEPENDS "${source}"
            COMMENT "Copying ${name}/${file_name}"
            VERBATIM)
        list(APPEND outputs "${output}")
    endforeach()
    add_custom_target(${name}_textures ALL DEPENDS ${outputs})
endfunction()

# The object library's textures: content/objects/<object>/textures/ to assets/objects/<object>/ in the build folder,
# compressed as add_program_textures does, as the target object_textures. A material names one by
# <object>/<stem> (Textured("Crate", "crate/CrateWood", ...)), and the renderer looks for it there when the
# example's own texture folder does not have it.
set(OBJECT_TEXTURE_DIR "${CMAKE_BINARY_DIR}/assets/objects")
# A scene's shapes (examples/<scene>/shapes/*.slime) name their textures the same way, <scene>/<stem>: every
# examples/<scene>/textures/, but not of a folder kept out of the build (examples/_viewer).
file(GLOB object_images CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/content/objects/*/textures/*.jpg" "${CMAKE_SOURCE_DIR}/content/objects/*/textures/*.png"
    "${CMAKE_SOURCE_DIR}/examples/*/textures/*.jpg" "${CMAKE_SOURCE_DIR}/examples/*/textures/*.png")
list(FILTER object_images EXCLUDE REGEX "/examples/_[^/]*/")
set(object_texture_outputs)
foreach(source ${object_images})
    get_filename_component(stem "${source}" NAME_WE)
    get_filename_component(textures "${source}" DIRECTORY)
    get_filename_component(object "${textures}" DIRECTORY)
    get_filename_component(object "${object}" NAME)
    set(output_dir "${OBJECT_TEXTURE_DIR}/${object}")
    set(output "${output_dir}/${stem}.dds")
    if(stem MATCHES "_(ORM|Normal|Mask)$")
        set(format BC7_UNORM)
        set(srgb)
    else()
        set(format BC7_UNORM_SRGB)
        set(srgb -srgb)
    endif()
    add_custom_command(OUTPUT "${output}"
        COMMAND ${CMAKE_COMMAND} -E make_directory "${output_dir}"
        COMMAND "${TEXCONV}" -nologo -y -dx10 -f ${format} ${srgb} -m 0 -w 1024 -h 1024 -o "${output_dir}" "${source}"
        DEPENDS "${source}"
        COMMENT "Compressing objects/${object}/${stem}"
        VERBATIM)
    list(APPEND object_texture_outputs "${output}")
endforeach()
add_custom_target(object_textures ALL DEPENDS ${object_texture_outputs})

# --- Runtime DLLs ------------------------------------------------------------------
# Layout: bin/D3D12/D3D12Core.dll (Agility SDK), bin/slang*.dll, bin/dxcompiler.dll (Slang's DXIL backend).
add_custom_target(runtime_dlls ALL
    COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/D3D12"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${AGILITY_SDK_DIR}/build/native/bin/x64/D3D12Core.dll"
        "${AGILITY_SDK_DIR}/build/native/bin/x64/d3d12SDKLayers.dll"
        "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/D3D12/"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${DXC_DIR}/build/native/bin/x64/dxcompiler.dll"
        "${DXC_DIR}/build/native/bin/x64/dxil.dll"
        "${slang_SOURCE_DIR}/bin/slang.dll"
        "${slang_SOURCE_DIR}/bin/slang-compiler.dll"
        "${DLSS_DIR}/lib/Windows_x86_64/rel/nvngx_dlss.dll"
        "${FFX_DIR}/PrebuiltSignedDLL/amd_fidelityfx_dx12.dll"
        "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/"
    VERBATIM)

# --- Engine core (no D3D12; shared by the engine and the tests) ------------------
# core/: math, scenes, shapes and the scene module's generation. content/: predefined materials and shapes.
file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS src/core/*.cpp src/core/*.h content/*.cpp content/*.h)
# content/_objects holds objects kept out of the library: not built.
list(FILTER CORE_SOURCES EXCLUDE REGEX "/content/_objects/")
add_library(engine_core STATIC ${CORE_SOURCES})
target_include_directories(engine_core PUBLIC src content slang)
target_compile_options(engine_core PUBLIC /W4 /permissive- /utf-8 /Zc:__cplusplus)
# Where a program run from the build finds its files (core/Paths.cpp); a package has them beside the executable.
set(ENGINE_DIRS
    ENGINE_SHADER_DIR="${CMAKE_SOURCE_DIR}/slang"
    ENGINE_RESOURCE_DIR="${CMAKE_SOURCE_DIR}/resources"
    ENGINE_ROOT_DIR="${CMAKE_SOURCE_DIR}"
    ENGINE_CACHE_DIR="${CMAKE_BINARY_DIR}/cache"
    ENGINE_OBJECT_TEXTURE_DIR="${OBJECT_TEXTURE_DIR}")
target_compile_definitions(engine_core PRIVATE ${ENGINE_DIRS})
# Slime turns .slime shape files into Slang ones (core/Shape.cpp).
target_link_libraries(engine_core PRIVATE slime)
target_include_directories(engine_core SYSTEM PRIVATE "${cgltf_SOURCE_DIR}" "${tinyexr_SOURCE_DIR}" "${tinyexr_SOURCE_DIR}/deps/nanozlib")

# --- Slime ---------------------------------------------------------------------
# The shape language (Slime.md): its reader and evaluator, slime.exe and its tests.
add_subdirectory(slime)

# --- Engine -------------------------------------------------------------------
# The renderer and the window and game loop behind RunApp (src/Engine.h), as a library that the
# programs in examples/ link.
file(GLOB ENGINE_SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.h)
file(GLOB_RECURSE ENGINE_SHADERS CONFIGURE_DEPENDS slang/*.slang slang/*.h)
set_source_files_properties(${ENGINE_SHADERS} PROPERTIES HEADER_FILE_ONLY ON)

add_library(sdf_engine STATIC ${ENGINE_SOURCES} ${ENGINE_SHADERS})
add_dependencies(sdf_engine runtime_dlls)

# Agility SDK headers must come before the Windows SDK's d3d12.h.
target_include_directories(sdf_engine BEFORE PRIVATE "${AGILITY_SDK_DIR}/build/native/include")
target_include_directories(sdf_engine PRIVATE "${slang_SOURCE_DIR}/include")
target_include_directories(sdf_engine SYSTEM PRIVATE "${DLSS_DIR}/include" "${FFX_DIR}/ffx-api/include")

set(ENGINE_DEFINITIONS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
    UNICODE _UNICODE)
target_compile_definitions(sdf_engine PRIVATE ${ENGINE_DEFINITIONS})

target_link_libraries(sdf_engine PUBLIC engine_core imgui PRIVATE d3d12 dxgi dxguid windowscodecs "${slang_SOURCE_DIR}/lib/slang.lib"
    "${DLSS_DIR}/lib/Windows_x86_64/x64/nvsdk_ngx_d$<$<CONFIG:Debug>:_dbg>.lib")

# add_program(name dir [texture_folder...]): a program built on the engine from dir/*.cpp, written to bin/<name>.exe,
# with its textures from each texture folder (default: dir/textures; see add_program_textures).
function(add_program name dir)
    file(GLOB sources CONFIGURE_DEPENDS "${dir}/*.cpp" "${dir}/*.h")
    add_executable(${name} ${sources} "${CMAKE_SOURCE_DIR}/src/entry/AgilitySdk.cpp" "${CMAKE_SOURCE_DIR}/src/entry/TextureDir.cpp")
    target_include_directories(${name} PRIVATE "${dir}")
    target_compile_definitions(${name} PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN AGILITY_SDK_VERSION=${AGILITY_SDK_EXPORT_VERSION}
        EXAMPLE_TEXTURE_DIR="${CMAKE_BINARY_DIR}/assets/${name}/textures")
    target_link_libraries(${name} PRIVATE sdf_engine)
    set(texture_folders ${ARGN})
    if(NOT texture_folders)
        set(texture_folders "${dir}/textures")
    endif()
    add_program_textures(${name} ${texture_folders})
    add_dependencies(${name} ${name}_textures object_textures)

    # <name>_package: the program in a folder of its own, package/<name>, that runs on another machine
    # (cmake/Package.cmake). Made afresh each time, with its shaders compiled in it.
    add_custom_target(${name}_package
        COMMAND ${CMAKE_COMMAND} -DNAME=${name} -DBIN_DIR=${CMAKE_RUNTIME_OUTPUT_DIRECTORY} -DSOURCE_DIR=${CMAKE_SOURCE_DIR}
            -DASSET_DIR=${CMAKE_BINARY_DIR}/assets -DPACKAGE_DIR=${CMAKE_BINARY_DIR}/package/${name}
            "-DRUNTIME_LIBS=${RUNTIME_LIBS}" -P "${CMAKE_SOURCE_DIR}/cmake/Package.cmake"
        JOB_POOL gpu
        COMMENT "Packaging ${name}"
        VERBATIM)
    add_dependencies(${name}_package ${name})
    add_dependencies(packages ${name}_package)
endfunction()

# add_example(name [texture_folder...]): the program in examples/<name>/ (add_program).
function(add_example name)
    add_program(${name} "${CMAKE_SOURCE_DIR}/examples/${name}" ${ARGN})
endfunction()

# Packaging runs one program at a time (each compiles on every core and holds a GPU device).
set_property(GLOBAL APPEND PROPERTY JOB_POOLS gpu=1)

# packages: every example's package. A package ships the MSVC runtime's DLLs, as the engine links it dynamically.
set(CMAKE_INSTALL_SYSTEM_RUNTIME_LIBS_SKIP TRUE)
include(InstallRequiredSystemLibraries)
set(runtime_libs ${CMAKE_INSTALL_SYSTEM_RUNTIME_LIBS})
if(NOT runtime_libs)
    # Build Tools without the redistributable folder: the same DLLs as the installed runtime has them, which the
    # program and the FSR DLL import.
    foreach(dll msvcp140 vcruntime140 vcruntime140_1)
        list(APPEND runtime_libs "$ENV{SystemRoot}/System32/${dll}.dll")
    endforeach()
endif()
string(REPLACE ";" "|" RUNTIME_LIBS "${runtime_libs}")
add_custom_target(packages)

add_subdirectory(examples)
# The Slime editor (EDITOR.md).
add_subdirectory(editor)

# --- Tests ----------------------------------------------------------------------
# The CPU tests, and the tests that ask the GPU what the shapes are (tests/GpuShapes.h): those need a D3D12 device,
# so the tests link the engine and carry the Agility SDK's exports like the examples.
enable_testing()
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp tests/*.h)
add_executable(sdf_engine_tests ${TEST_SOURCES} src/entry/AgilitySdk.cpp)
add_dependencies(sdf_engine_tests runtime_dlls)
target_include_directories(sdf_engine_tests BEFORE PRIVATE "${AGILITY_SDK_DIR}/build/native/include")
target_include_directories(sdf_engine_tests SYSTEM PRIVATE "${doctest_SOURCE_DIR}" "${tinyexr_SOURCE_DIR}")
target_include_directories(sdf_engine_tests PRIVATE "${slang_SOURCE_DIR}/include")
# Include the standard headers instead of doctest's forward declarations, which newer MSVC rejects (C5285).
target_compile_definitions(sdf_engine_tests PRIVATE ${ENGINE_DEFINITIONS} ${ENGINE_DIRS} DOCTEST_CONFIG_USE_STD_HEADERS AGILITY_SDK_VERSION=${AGILITY_SDK_EXPORT_VERSION})
target_link_libraries(sdf_engine_tests PRIVATE sdf_engine)
# The editor's scene files, read and written without a window (tests/SceneFileTests.cpp).
target_sources(sdf_engine_tests PRIVATE editor/SceneFile.cpp)
target_include_directories(sdf_engine_tests PRIVATE editor)
target_include_directories(sdf_engine_tests SYSTEM PRIVATE "${JSON_DIR}/single_include")
add_test(NAME sdf_engine_tests COMMAND sdf_engine_tests)

# --- Spike: Slime parts as DXR callable shaders (spike/CallableSpike.cpp) ---------------------------------------
add_executable(callable_spike spike/CallableSpike.cpp src/entry/AgilitySdk.cpp)
add_dependencies(callable_spike runtime_dlls)
target_include_directories(callable_spike BEFORE PRIVATE "${AGILITY_SDK_DIR}/build/native/include")
target_include_directories(callable_spike PRIVATE "${slang_SOURCE_DIR}/include")
target_compile_definitions(callable_spike PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN AGILITY_SDK_VERSION=${AGILITY_SDK_EXPORT_VERSION}
    ENGINE_SHADER_DIR="${CMAKE_SOURCE_DIR}/slang")
target_compile_options(callable_spike PRIVATE /utf-8 /Zc:__cplusplus)
target_link_libraries(callable_spike PRIVATE d3d12 dxgi dxguid "${slang_SOURCE_DIR}/lib/slang.lib")
