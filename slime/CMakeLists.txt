# Slime: the reader, evaluator and docs as a library; slime.exe, which prints a file's evaluated output and writes the
# docs (docs/SKILL.md and docs/slime.html); and the tests. Builds as part of the engine (add_subdirectory) or on its own (cmake -S slime), which needs no GPU SDKs.
cmake_minimum_required(VERSION 3.28)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
    project(slime LANGUAGES CXX)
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

file(GLOB SLIME_SOURCES CONFIGURE_DEPENDS src/slime/*.cpp src/slime/*.h)
add_library(slime STATIC ${SLIME_SOURCES})
target_include_directories(slime PUBLIC src)
target_compile_options(slime PRIVATE /W4 /permissive- /utf-8 /Zc:__cplusplus)

add_executable(slime_cli cli/main.cpp)
# slime.exe; its import library is named for the target, or it would be written over the library, slime.lib.
set_target_properties(slime_cli PROPERTIES OUTPUT_NAME slime ARCHIVE_OUTPUT_NAME slime_cli)
target_compile_options(slime_cli PRIVATE /W4 /permissive- /utf-8)
target_link_libraries(slime_cli PRIVATE slime)

file(GLOB SLIME_TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
add_executable(slime_tests ${SLIME_TEST_SOURCES})
target_include_directories(slime_tests SYSTEM PRIVATE "${doctest_SOURCE_DIR}")
# Include the standard headers instead of doctest's forward declarations, which newer MSVC rejects (C5285).
target_compile_definitions(slime_tests PRIVATE DOCTEST_CONFIG_USE_STD_HEADERS)
target_compile_options(slime_tests PRIVATE /W4 /permissive- /utf-8)
target_link_libraries(slime_tests PRIVATE slime)
add_test(NAME slime_tests COMMAND slime_tests)

# The docs are written by slime --docs from the spec in src/slime/Docs.cpp; this test fails when the committed ones are
# out of date.
add_test(NAME slime_docs COMMAND slime_cli --docs "${CMAKE_CURRENT_SOURCE_DIR}/docs" --check)
