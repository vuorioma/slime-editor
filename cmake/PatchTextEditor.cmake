# Patches ImGuiColorTextEdit (FetchContent's PATCH_COMMAND): run as cmake -DFILE=<TextEditor.cpp> -P PatchTextEditor.cmake.
# The pinned commit calls ImGui::GetWindowContentRegionMax, which IMGUI_DISABLE_OBSOLETE_FUNCTIONS removes; the
# window's size stands in for it there, as the content region's far corner of a window without padding.
file(READ "${FILE}" text)
string(REPLACE "ImGui::GetWindowContentRegionMax()" "ImGui::GetWindowSize()" text "${text}")
file(WRITE "${FILE}" "${text}")
