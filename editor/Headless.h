#pragma once

// The editor with no window: --info, --export, and saving --preview's images.

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

class Scene;

// The scene of each editor running, or of the scene file named, as a table. Returns the process's exit code.
int PrintInfo(const std::string& sceneFile);
// Writes a .slime file's mesh to glb. Returns the process's exit code.
int ExportFile(const std::string& path, const std::string& glb, float voxel, float keep, uint32_t triangles);
// Writes a scene file's Objects to glb, at the scene's export settings or the ones given. Returns the process's exit
// code.
int ExportScene(const std::string& path, const std::string& glb, std::optional<float> voxel, std::optional<float> keep,
                std::optional<uint32_t> triangles);
// The scene's slots, a line each, the Object named by names (in the scene's Object order): its material file, or the
// material guessed from its name; and the values its Objects give that their slots' materials lack. guessedOnly: the
// guessed slots alone.
std::vector<std::string> SlotLines(const Scene& scene, const std::vector<std::string>& names, bool guessedOnly);
// An image the engine captured (a .bmp) written as a PNG.
bool SavePng(const std::filesystem::path& from, const std::filesystem::path& to);
