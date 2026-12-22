// icon_extractor.h - Extract small icons from executables and cache them as base64 PNG data URIs.
// Used by the process table to show a recognizable icon next to each process name.
#pragma once

#include <string>
#include <unordered_map>
#include <mutex>

class IconCache {
public:
    // Enable on-disk icon library: PNG files named by a safe hash of the process
    // name. Existing icons are loaded on first construction; newly extracted ones
    // are written back so future runs never need to re-extract.
    void set_library_dir(const std::string& dir);

    // Return a data URI ("data:image/png;base64,...") for the given executable.
    // full_path should be the complete path to the exe; when empty, falls back to
    // resolving `name` via the shell association. Returns "" if extraction fails.
    std::string get_icon(const std::string& name, const std::string& full_path);

    // Record the full exe path for a process name. Called from the collector thread;
    // must be cheap. The path is later used to extract the real icon on demand.
    void set_path(const std::string& name, const std::string& full_path);

    // Number of cached icons.
    size_t size() const;

private:
    static std::string extract_png_base64(const std::string& full_path, const std::string& name);
    static std::string base64_encode(const unsigned char* data, size_t len);

    mutable std::mutex mutex_;
    std::unordered_map<std::string, std::string> paths_;  // name -> full exe path
    std::unordered_map<std::string, std::string> cache_;  // name -> data URI
    std::string library_dir_;
    static constexpr size_t MAX_ICONS = 800;
    static constexpr size_t MAX_PATHS = 2000;
};
