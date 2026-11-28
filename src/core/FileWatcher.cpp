#include "core/FileWatcher.h"

namespace {

std::filesystem::file_time_type WriteTime(const std::string& path) {
    std::error_code error;
    std::filesystem::file_time_type time = std::filesystem::last_write_time(path, error);
    return error ? std::filesystem::file_time_type::min() : time;
}

}  // namespace

void FileWatcher::Watch(const std::vector<std::string>& paths) {
    m_files.clear();
    for (const std::string& path : paths) m_files.emplace_back(path, WriteTime(path));
}

std::vector<std::string> FileWatcher::Changed() {
    std::vector<std::string> changed;
    for (auto& [path, seen] : m_files) {
        std::filesystem::file_time_type time = WriteTime(path);
        if (time == std::filesystem::file_time_type::min() || time == seen) continue;
        seen = time;
        changed.push_back(path);
    }
    return changed;
}
