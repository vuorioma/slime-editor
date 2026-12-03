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
# stb_vorbis decodes the .ogg sounds (src/Audio.cpp): one file, at a pinned commit (stb has no tags).
set(STB_COMMIT 6b5799bae8a1fe3792691ef4b72ae26434c3e799)
github_files(nothings/stb ${STB_COMMIT} STB_DIR
    LICENSE
    stb_vorbis.c)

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
FetchContent_MakeAvailable(imgui doctest cgltf tinyexr)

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

# add_example_textures(name [source...]): examples/<source>/textures/ for each source (default: <name>) to
# assets/<name>/textures/ in the build folder, as the target <name>_textures. A file whose stem an earlier source
# already has is left out. JPGs and PNGs become DDS files; HDR skies are copied as they are (.hdr and .exr). Color
# maps are sRGB; ORM and normal maps (stems ending _ORM or _Normal) hold data, so they stay linear.
function(add_example_textures name)
    set(texture_sources ${ARGN})
    if(NOT texture_sources)
        set(texture_sources ${name})
    endif()
    set(output_dir "${CMAKE_BINARY_DIR}/assets/${name}/textures")
    set(images)
    set(skies)
    set(seen)
    foreach(texture_source ${texture_sources})
        set(source_dir "${CMAKE_SOURCE_DIR}/examples/${texture_source}/textures")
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
        if(stem MATCHES "_(ORM|Normal)$")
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
# compressed as add_example_textures does, as the target object_textures. A material names one by
# <object>/<stem> (Textured("Crate", "crate/CrateWood", ...)), and the renderer looks for it there when the
# example's own texture folder does not have it.
set(OBJECT_TEXTURE_DIR "${CMAKE_BINARY_DIR}/assets/objects")
file(GLOB object_images CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/content/objects/*/textures/*.jpg" "${CMAKE_SOURCE_DIR}/content/objects/*/textures/*.png")
set(object_texture_outputs)
foreach(source ${object_images})
    get_filename_component(stem "${source}" NAME_WE)
    get_filename_component(textures "${source}" DIRECTORY)
    get_filename_component(object "${textures}" DIRECTORY)
    get_filename_component(object "${object}" NAME)
    set(output_dir "${OBJECT_TEXTURE_DIR}/${object}")
    set(output "${output_dir}/${stem}.dds")
    if(stem MATCHES "_(ORM|Normal)$")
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

# --- Jolt Physics (rigid bodies and collision) ----------------------------------
# Built from the tagged source archive; its Build/ folder holds the CMakeLists.txt. The engine links the static
# library and uses the dynamic MSVC runtime like the rest of the build; the samples and tests are left out.
set(JOLT_VERSION 5.6.0)
set(USE_STATIC_MSVC_RUNTIME_LIBRARY OFF CACHE BOOL "" FORCE)
# Built with /fp:precise, which this option brings. With Jolt's default /fp:fast, MSVC builds a contact solver whose
# stacked bodies spin up from nothing until they topple (a box resting on a box, tests/PhysicsTests.cpp).
set(CROSS_PLATFORM_DETERMINISTIC ON CACHE BOOL "" FORCE)
set(TARGET_HELLO_WORLD OFF CACHE BOOL "" FORCE)
set(TARGET_SAMPLES OFF CACHE BOOL "" FORCE)
set(TARGET_UNIT_TESTS OFF CACHE BOOL "" FORCE)
set(TARGET_PERFORMANCE_TEST OFF CACHE BOOL "" FORCE)
set(TARGET_VIEWER OFF CACHE BOOL "" FORCE)
FetchContent_Declare(jolt
    URL "https://github.com/jrouwe/JoltPhysics/archive/refs/tags/v${JOLT_VERSION}.tar.gz"
    DOWNLOAD_EXTRACT_TIMESTAMP FALSE
    SOURCE_SUBDIR Build)
FetchContent_MakeAvailable(jolt)

# --- Engine core (no D3D12; shared by the engine and the tests) ------------------
# core/: math, scenes, shapes and the scene module's generation, collision. content/: predefined materials and shapes.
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
# Jolt's headers are only included by core/Physics.cpp, so they stay out of the public include path. SEAL turns .seal
# shape files into Slang ones (core/Shape.cpp).
target_link_libraries(engine_core PRIVATE Jolt seal)
target_include_directories(engine_core SYSTEM PRIVATE "${jolt_SOURCE_DIR}" "${cgltf_SOURCE_DIR}"
    "${tinyexr_SOURCE_DIR}" "${tinyexr_SOURCE_DIR}/deps/nanozlib")

# --- SEAL ---------------------------------------------------------------------
# The shape language (SEAL.md): its reader and evaluator, seal.exe and its tests.
add_subdirectory(seal)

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
target_include_directories(sdf_engine SYSTEM PRIVATE "${DLSS_DIR}/include" "${FFX_DIR}/ffx-api/include" "${STB_DIR}")

set(ENGINE_DEFINITIONS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
    UNICODE _UNICODE)
target_compile_definitions(sdf_engine PRIVATE ${ENGINE_DEFINITIONS})

target_link_libraries(sdf_engine PUBLIC engine_core imgui PRIVATE d3d12 dxgi dxguid windowscodecs xaudio2 "${slang_SOURCE_DIR}/lib/slang.lib"
    "${DLSS_DIR}/lib/Windows_x86_64/x64/nvsdk_ngx_d$<$<CONFIG:Debug>:_dbg>.lib")

# add_example(name [texture_source...]): a program built on the engine from examples/<name>/*.cpp, written to
# bin/<name>.exe, with its textures from examples/<texture_source>/textures/ of each source (default: <name>; see
# add_example_textures). Its sounds are read from examples/<name>/sounds/ as they are.
function(add_example name)
    file(GLOB sources CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/examples/${name}/*.cpp" "${CMAKE_SOURCE_DIR}/examples/${name}/*.h")
    add_executable(${name} ${sources} "${CMAKE_SOURCE_DIR}/src/entry/AgilitySdk.cpp" "${CMAKE_SOURCE_DIR}/src/entry/TextureDir.cpp"
        "${CMAKE_SOURCE_DIR}/src/entry/SoundDir.cpp")
    target_include_directories(${name} PRIVATE "${CMAKE_SOURCE_DIR}/examples/${name}")
    target_compile_definitions(${name} PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN AGILITY_SDK_VERSION=${AGILITY_SDK_EXPORT_VERSION}
        EXAMPLE_TEXTURE_DIR="${CMAKE_BINARY_DIR}/assets/${name}/textures"
        EXAMPLE_SOUND_DIR="${CMAKE_SOURCE_DIR}/examples/${name}/sounds")
    target_link_libraries(${name} PRIVATE sdf_engine)
    add_example_textures(${name} ${ARGN})
    add_dependencies(${name} ${name}_textures object_textures)

    # <name>_precompile runs the program with --precompile, which compiles its shaders into the shader cache
    # (build/<preset>/cache/shaders) and bakes its sun and point light visibility (cache/sun_*.vis), so its next
    # start reads both. It runs again when the program, the engine's
    # shaders or any shape file changes; which shape files a program loads is up to its code, so all of them count.
    set(stamp "${CMAKE_BINARY_DIR}/precompiled/${name}.stamp")
    add_custom_command(OUTPUT "${stamp}"
        COMMAND $<TARGET_FILE:${name}> --precompile --size 640x480
        COMMAND ${CMAKE_COMMAND} -E touch "${stamp}"
        DEPENDS ${name} ${ENGINE_SHADERS} ${SHAPE_FILES}
        WORKING_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
        JOB_POOL gpu
        COMMENT "Precompiling the shaders of ${name}"
        VERBATIM)
    add_custom_target(${name}_precompile DEPENDS "${stamp}")
    add_dependencies(precompile ${name}_precompile)

    # <name>_package: the program in a folder of its own, package/<name>, that runs on another machine
    # (cmake/Package.cmake). Made afresh each time, with its shaders compiled and its scene baked in it.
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

# precompile: every example's shaders, one program at a time (each compiles on every core and holds a GPU device).
set_property(GLOBAL APPEND PROPERTY JOB_POOLS gpu=1)
file(GLOB_RECURSE SHAPE_FILES CONFIGURE_DEPENDS examples/*.slang content/*.slang examples/*.seal content/*.seal)
list(FILTER SHAPE_FILES EXCLUDE REGEX "/content/_objects/")
add_custom_target(precompile)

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

# --- Tests ----------------------------------------------------------------------
# The CPU tests, and the tests that ask the GPU what the shapes are (tests/GpuShapes.h): those need a D3D12 device,
# so the tests link the engine and carry the Agility SDK's exports like the examples. The hall example's scene is
# included so they can build it.
enable_testing()
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp tests/*.h)
add_executable(sdf_engine_tests ${TEST_SOURCES} examples/hall/Hall.cpp src/entry/AgilitySdk.cpp)
add_dependencies(sdf_engine_tests runtime_dlls)
target_include_directories(sdf_engine_tests BEFORE PRIVATE "${AGILITY_SDK_DIR}/build/native/include")
target_include_directories(sdf_engine_tests SYSTEM PRIVATE "${doctest_SOURCE_DIR}" "${tinyexr_SOURCE_DIR}")
target_include_directories(sdf_engine_tests PRIVATE "${slang_SOURCE_DIR}/include" examples/hall)
# Include the standard headers instead of doctest's forward declarations, which newer MSVC rejects (C5285).
target_compile_definitions(sdf_engine_tests PRIVATE ${ENGINE_DEFINITIONS} ${ENGINE_DIRS} DOCTEST_CONFIG_USE_STD_HEADERS AGILITY_SDK_VERSION=${AGILITY_SDK_EXPORT_VERSION})
target_link_libraries(sdf_engine_tests PRIVATE sdf_engine)
add_test(NAME sdf_engine_tests COMMAND sdf_engine_tests)
