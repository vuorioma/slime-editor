#pragma once

// Notices when files change, by their last write time, each time it is asked. Cheap enough to ask a few times a
// second for a handful of files.

#include <filesystem>
#include <string>
#include <utility>
#include <vector>

class FileWatcher {
public:
    // Watches these files from now on, as they are now.
    void Watch(const std::vector<std::string>& paths);

    // The watched files written since they were last seen. A file that is missing (an editor may delete and
    // rewrite it) is not reported until it is back.
    std::vector<std::string> Changed();

private:
    std::vector<std::pair<std::string, std::filesystem::file_time_type>> m_files;
};
