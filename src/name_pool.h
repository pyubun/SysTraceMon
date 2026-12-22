// name_pool.h - Intern process names so each distinct name is stored once.
// ProcessInfo keeps a uint32_t id instead of a full std::string, cutting memory
// from millions of duplicated strings to a few bytes per entry.
#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <shared_mutex>
#include <cstdint>

class NamePool {
public:
    static NamePool& instance();

    // Return the stable id for a process name, inserting it on first use.
    uint32_t intern(const std::string& name);

    // Look up a name by id. Returns "" for unknown ids.
    std::string get(uint32_t id) const;

    // Whether new names were added since the last clear_dirty().
    bool dirty() const;
    void clear_dirty();

    // Snapshot all entries as (id, name) pairs, for persistence.
    std::vector<std::pair<uint32_t, std::string>> entries() const;

    // Replace the pool contents from persisted entries (used at recovery).
    void load(const std::vector<std::pair<uint32_t, std::string>>& items);

    size_t size() const;

private:
    NamePool() = default;
    mutable std::shared_mutex mutex_;
    std::unordered_map<std::string, uint32_t> name_to_id_;
    std::vector<std::string> id_to_name_;
    bool dirty_ = false;
};

// Convenience accessor.
inline NamePool& names() { return NamePool::instance(); }
