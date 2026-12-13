// ResourceManager.h - template that loads and owns resources (fonts, textures, sounds).
// Works with any SFML-style class exposing bool loadFromFile(const std::string&).
#pragma once
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "ResourceLoadException.h"

template <typename T>
class ResourceManager {
public:
    ResourceManager() = default;
    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;
    ~ResourceManager() = default;  // RAII: the unique_ptrs release every loaded resource

    const T& load(const std::string& id, const std::vector<std::string>& candidatePaths) {
        for (const auto& path : candidatePaths) {
            auto res = std::make_unique<T>();
            if (res->loadFromFile(path)) {
                auto& slot = items_[id];
                slot = std::move(res);
                return *slot;
            }
        }
        throw ResourceLoadException("Could not load resource '" + id + "'. Tried " +
                                    std::to_string(candidatePaths.size()) + " locations, first: " +
                                    (candidatePaths.empty() ? "<none>" : candidatePaths.front()));
    }
    bool has(const std::string& id) const { return items_.count(id) > 0; }
    T& edit(const std::string& id) {   // non-const access, e.g. to enable texture smoothing
        auto it = items_.find(id);
        if (it == items_.end()) throw ResourceLoadException("Resource not loaded: " + id);
        return *it->second;
    }
    const T& get(const std::string& id) const {
        auto it = items_.find(id);
        if (it == items_.end()) throw ResourceLoadException("Resource not loaded: " + id);
        return *it->second;
    }

private:
    std::map<std::string, std::unique_ptr<T>> items_;
};
