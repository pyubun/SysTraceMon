// name_pool.cpp - Interning table for process names.
#include "name_pool.h"
#include <mutex>

NamePool& NamePool::instance() {
    static NamePool pool;
    return pool;
}

uint32_t NamePool::intern(const std::string& name) {
    {
        std::shared_lock<std::shared_mutex> lock(mutex_);
        auto it = name_to_id_.find(name);
        if (it != name_to_id_.end()) return it->second;
    }
    std::unique_lock<std::shared_mutex> lock(mutex_);
    // Double-check after acquiring the write lock.
    auto it = name_to_id_.find(name);
    if (it != name_to_id_.end()) return it->second;
    uint32_t id = static_cast<uint32_t>(id_to_name_.size());
    id_to_name_.push_back(name);
    name_to_id_[name] = id;
    dirty_ = true;
    return id;
}

std::string NamePool::get(uint32_t id) const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    if (id >= id_to_name_.size()) return "";
    return id_to_name_[id];
}

bool NamePool::dirty() const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    return dirty_;
}

void NamePool::clear_dirty() {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    dirty_ = false;
}

std::vector<std::pair<uint32_t, std::string>> NamePool::entries() const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    std::vector<std::pair<uint32_t, std::string>> out;
    out.reserve(id_to_name_.size());
    for (uint32_t i = 0; i < id_to_name_.size(); ++i) {
        out.emplace_back(i, id_to_name_[i]);
    }
    return out;
}

void NamePool::load(const std::vector<std::pair<uint32_t, std::string>>& items) {
    std::unique_lock<std::shared_mutex> lock(mutex_);
    name_to_id_.clear();
    id_to_name_.clear();
    id_to_name_.resize(items.size());
    for (const auto& kv : items) {
        uint32_t id = kv.first;
        if (id >= id_to_name_.size()) continue;
        id_to_name_[id] = kv.second;
        name_to_id_[kv.second] = id;
    }
    dirty_ = false;
}

size_t NamePool::size() const {
    std::shared_lock<std::shared_mutex> lock(mutex_);
    return id_to_name_.size();
}
