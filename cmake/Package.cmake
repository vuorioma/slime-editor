# Makes the package of one program (the layout is in src/core/Paths.h), run as a script by its <name>_package
# target: cmake -DNAME= -DBIN_DIR= -DSOURCE_DIR= -DASSET_DIR= -DPACKAGE_DIR= -DRUNTIME_LIBS= -P Package.cmake.
# RUNTIME_LIBS is the MSVC runtime's DLLs, separated by |. The package is made afresh each time, then the program
# runs in it with --precompile, which fills its cache/ with the shaders of its scene alone.

file(REMOVE_RECURSE "${PACKAGE_DIR}")
file(MAKE_DIRECTORY "${PACKAGE_DIR}/D3D12")

# The program and its DLLs; the D3D12 debug layer stays behind.
string(REPLACE "|" ";" runtime_libs "${RUNTIME_LIBS}")
file(GLOB dlls "${BIN_DIR}/*.dll")
file(COPY "${BIN_DIR}/${NAME}.exe" ${dlls} ${runtime_libs} DESTINATION "${PACKAGE_DIR}")
file(COPY "${BIN_DIR}/D3D12/D3D12Core.dll" DESTINATION "${PACKAGE_DIR}/D3D12")

# The engine's shaders and loading screen, and the textures as the build compressed them.
file(COPY "${SOURCE_DIR}/slang/" DESTINATION "${PACKAGE_DIR}/shaders")
file(COPY "${SOURCE_DIR}/resources/splash.png" DESTINATION "${PACKAGE_DIR}/resources")
file(COPY "${SOURCE_DIR}/resources/fonts/ProggyClean.ttf" DESTINATION "${PACKAGE_DIR}/resources/fonts")
file(COPY "${ASSET_DIR}/${NAME}/textures/" DESTINATION "${PACKAGE_DIR}/textures")
if(EXISTS "${ASSET_DIR}/objects")
    file(COPY "${ASSET_DIR}/objects/" DESTINATION "${PACKAGE_DIR}/objects")
endif()

# Every shape file, material file, volume and rig, at their paths in the source tree: which ones a program loads is up to its
# code. Not a folder kept out of the build (content/_objects).
file(GLOB_RECURSE content RELATIVE "${SOURCE_DIR}" "${SOURCE_DIR}/content/*.slang" "${SOURCE_DIR}/content/*.slime" "${SOURCE_DIR}/content/*.glb"
     "${SOURCE_DIR}/content/volumes/*.dds" "${SOURCE_DIR}/examples/*/volumes/*.dds"
     "${SOURCE_DIR}/examples/*.slang" "${SOURCE_DIR}/examples/*.glb" "${SOURCE_DIR}/examples/*.slime" "${SOURCE_DIR}/examples/*.json"
     "${SOURCE_DIR}/editor/*.slime")
list(FILTER content EXCLUDE REGEX "(^|/)_[^/]*/")
foreach(file ${content})
    get_filename_component(dir "${file}" DIRECTORY)
    file(COPY "${SOURCE_DIR}/${file}" DESTINATION "${PACKAGE_DIR}/${dir}")
endforeach()

execute_process(COMMAND "${PACKAGE_DIR}/${NAME}.exe" --precompile --size 640x480
    WORKING_DIRECTORY "${PACKAGE_DIR}"
    RESULT_VARIABLE result)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "${NAME} --precompile failed in the package (${result})")
endif()
message(STATUS "Packaged ${NAME} in ${PACKAGE_DIR}")
