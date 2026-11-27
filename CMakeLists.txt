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

# --- Slang (prebuilt release) -------------------------------------------------
include(FetchContent)
set(SLANG_VERSION 2026.21)
FetchContent_Declare(slang
    URL "https://github.com/shader-slang/slang/releases/download/v${SLANG_VERSION}/slang-${SLANG_VERSION}-windows-x86_64.zip"
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(slang)

# --- Dear ImGui and doctest -----------------------------------------------------
# SOURCE_SUBDIR points at a directory without a CMakeLists.txt, so FetchContent only downloads them.
set(IMGUI_VERSION 1.92.1)
FetchContent_Declare(imgui
    URL "https://github.com/ocornut/imgui/archive/refs/tags/v${IMGUI_VERSION}.tar.gz"
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SOURCE_SUBDIR _none)
set(DOCTEST_VERSION 2.4.12)
FetchContent_Declare(doctest
    URL "https://github.com/doctest/doctest/archive/refs/tags/v${DOCTEST_VERSION}.tar.gz"
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SOURCE_SUBDIR _none)
FetchContent_MakeAvailable(imgui doctest)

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
# texconv (DirectXTex) compresses assets/textures/*.jpg to BC7 sRGB DDS files with mips.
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

set(ENGINE_ASSET_DIR "${CMAKE_BINARY_DIR}/assets")
file(GLOB TEXTURE_SOURCES CONFIGURE_DEPENDS assets/textures/*.jpg)
set(TEXTURE_OUTPUTS)
foreach(source ${TEXTURE_SOURCES})
    get_filename_component(stem "${source}" NAME_WE)
    set(output "${ENGINE_ASSET_DIR}/textures/${stem}.dds")
    add_custom_command(OUTPUT "${output}"
        COMMAND ${CMAKE_COMMAND} -E make_directory "${ENGINE_ASSET_DIR}/textures"
        COMMAND "${TEXCONV}" -nologo -y -dx10 -f BC7_UNORM_SRGB -srgb -m 0 -w 1024 -h 1024 -o "${ENGINE_ASSET_DIR}/textures" "${source}"
        DEPENDS "${source}"
        COMMENT "Compressing ${stem}"
        VERBATIM)
    list(APPEND TEXTURE_OUTPUTS "${output}")
endforeach()
# HDR skies are loaded as they are.
file(GLOB SKY_SOURCES CONFIGURE_DEPENDS assets/textures/*.hdr)
foreach(source ${SKY_SOURCES})
    get_filename_component(name "${source}" NAME)
    set(output "${ENGINE_ASSET_DIR}/textures/${name}")
    add_custom_command(OUTPUT "${output}"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${source}" "${output}"
        DEPENDS "${source}"
        COMMENT "Copying ${name}"
        VERBATIM)
    list(APPEND TEXTURE_OUTPUTS "${output}")
endforeach()
add_custom_target(textures ALL DEPENDS ${TEXTURE_OUTPUTS})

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
# core/: math, SdfTrees, scenes, Slang generation. content/: shapes, materials and maps.
file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS src/core/*.cpp src/core/*.h src/content/*.cpp src/content/*.h)
add_library(engine_core STATIC ${CORE_SOURCES})
target_include_directories(engine_core PUBLIC src shaders)
target_compile_options(engine_core PUBLIC /W4 /permissive- /utf-8 /Zc:__cplusplus)

# --- Engine -------------------------------------------------------------------
file(GLOB ENGINE_SOURCES CONFIGURE_DEPENDS src/*.cpp src/*.h)
file(GLOB_RECURSE ENGINE_SHADERS CONFIGURE_DEPENDS shaders/*.slang shaders/*.h)
set_source_files_properties(${ENGINE_SHADERS} PROPERTIES HEADER_FILE_ONLY ON)

add_executable(sdf_engine ${ENGINE_SOURCES} ${ENGINE_SHADERS})
add_dependencies(sdf_engine textures runtime_dlls)

# Agility SDK headers must come before the Windows SDK's d3d12.h.
target_include_directories(sdf_engine BEFORE PRIVATE "${AGILITY_SDK_DIR}/build/native/include")
target_include_directories(sdf_engine PRIVATE "${slang_SOURCE_DIR}/include")
target_include_directories(sdf_engine SYSTEM PRIVATE "${DLSS_DIR}/include" "${FFX_DIR}/ffx-api/include")

set(ENGINE_DEFINITIONS
    NOMINMAX
    WIN32_LEAN_AND_MEAN
    UNICODE _UNICODE
    ENGINE_SHADER_DIR="${CMAKE_SOURCE_DIR}/shaders"
    ENGINE_ASSET_DIR="${ENGINE_ASSET_DIR}"
    ENGINE_CACHE_DIR="${CMAKE_BINARY_DIR}/cache")
target_compile_definitions(sdf_engine PRIVATE ${ENGINE_DEFINITIONS} AGILITY_SDK_VERSION=${AGILITY_SDK_EXPORT_VERSION})

target_link_libraries(sdf_engine PRIVATE engine_core imgui d3d12 dxgi dxguid "${slang_SOURCE_DIR}/lib/slang.lib"
    "${DLSS_DIR}/lib/Windows_x86_64/x64/nvsdk_ngx_d$<$<CONFIG:Debug>:_dbg>.lib")

# --- Tests ----------------------------------------------------------------------
# CPU only. The shader compiler is included so the tests can check generated Slang compiles.
enable_testing()
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
add_executable(sdf_engine_tests ${TEST_SOURCES} src/ShaderCompiler.cpp)
add_dependencies(sdf_engine_tests runtime_dlls)
target_include_directories(sdf_engine_tests SYSTEM PRIVATE "${doctest_SOURCE_DIR}")
target_include_directories(sdf_engine_tests PRIVATE "${slang_SOURCE_DIR}/include")
# Include the standard headers instead of doctest's forward declarations, which newer MSVC rejects (C5285).
target_compile_definitions(sdf_engine_tests PRIVATE ${ENGINE_DEFINITIONS} DOCTEST_CONFIG_USE_STD_HEADERS)
target_link_libraries(sdf_engine_tests PRIVATE engine_core "${slang_SOURCE_DIR}/lib/slang.lib")
add_test(NAME sdf_engine_tests COMMAND sdf_engine_tests)
