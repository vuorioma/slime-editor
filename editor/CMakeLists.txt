# The Slime editor (its manual is main.cpp's header comment): bin/editor.exe, lit by its sky (textures/sky.hdr).
add_program(editor "${CMAKE_CURRENT_SOURCE_DIR}")
# It colours Slime with its built-ins' names and docs (slime/src/slime/Builtins.h), simplifies exported meshes with
# meshoptimizer, and saves scenes as JSON (SceneFile.cpp).
target_link_libraries(editor PRIVATE imgui_textedit slime meshoptimizer)
target_include_directories(editor SYSTEM PRIVATE "${JSON_DIR}/single_include")
