#pragma once

// The editor with no window: --info, --export, and saving --preview's images.

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>

// The scene of each editor running, or of the scene file named, as a table. Returns the process's exit code.
int PrintInfo(const std::string& sceneFile);
// Writes a .slime file's mesh to glb. Returns the process's exit code.
int ExportFile(const std::string& path, const std::string& glb, float voxel, float keep, uint32_t triangles);
// Writes a scene file's Objects to glb, at the scene's export settings or the ones given. Returns the process's exit
// code.
int ExportScene(const std::string& path, const std::string& glb, std::optional<float> voxel, std::optional<float> keep,
                std::optional<uint32_t> triangles);
// An image the engine captured (a .bmp) written as a PNG.
bool SavePng(const std::filesystem::path& from, const std::filesystem::path& to);
