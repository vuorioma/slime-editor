# SEAL (docs/SEAL.md): the reader and evaluator as a library, seal.exe, which prints a file's evaluated output, and
# the tests. Builds as part of the engine (add_subdirectory) or on its own (cmake -S seal), which needs no GPU SDKs.
cmake_minimum_required(VERSION 3.28)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(seal LANGUAGES CXX)
    set(CMAKE_CXX_STANDARD 20)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)
    set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
    include(FetchContent)
    set(DOCTEST_VERSION 2.4.12)
    FetchContent_Declare(doctest
        URL "https://github.com/doctest/doctest/archive/refs/tags/v${DOCTEST_VERSION}.tar.gz"
        DOWNLOAD_EXTRACT_TIMESTAMP FALSE
        SOURCE_SUBDIR _none)
    FetchContent_MakeAvailable(doctest)
    enable_testing()
endif()

file(GLOB SEAL_SOURCES CONFIGURE_DEPENDS src/seal/*.cpp src/seal/*.h)
add_library(seal STATIC ${SEAL_SOURCES})
target_include_directories(seal PUBLIC src)
target_compile_options(seal PRIVATE /W4 /permissive- /utf-8 /Zc:__cplusplus)

add_executable(seal_cli cli/main.cpp)
set_target_properties(seal_cli PROPERTIES OUTPUT_NAME seal)
target_compile_options(seal_cli PRIVATE /W4 /permissive- /utf-8)
target_link_libraries(seal_cli PRIVATE seal)

file(GLOB SEAL_TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
add_executable(seal_tests ${SEAL_TEST_SOURCES})
target_include_directories(seal_tests SYSTEM PRIVATE "${doctest_SOURCE_DIR}")
# Include the standard headers instead of doctest's forward declarations, which newer MSVC rejects (C5285).
target_compile_definitions(seal_tests PRIVATE DOCTEST_CONFIG_USE_STD_HEADERS
    SEAL_SPEC="${CMAKE_CURRENT_SOURCE_DIR}/docs/SEAL.md" SEAL_OUTPUT_SPEC="${CMAKE_CURRENT_SOURCE_DIR}/docs/SEAL-OUTPUT.md")
target_compile_options(seal_tests PRIVATE /W4 /permissive- /utf-8)
target_link_libraries(seal_tests PRIVATE seal)
add_test(NAME seal_tests COMMAND seal_tests)

# The docs (docs/gen_docs.py) are generated from docs/spec.md and the built-ins seal.exe lists; this test fails when
# the committed ones are out of date.
find_package(Python3 COMPONENTS Interpreter)
if(Python3_FOUND)
    add_test(NAME seal_docs COMMAND Python3::Interpreter -I "${CMAKE_CURRENT_SOURCE_DIR}/docs/gen_docs.py" --check
        --seal $<TARGET_FILE:seal_cli>)
endif()
