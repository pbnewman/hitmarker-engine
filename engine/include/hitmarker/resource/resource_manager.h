#pragma once

#include <raylib.h>
#include <string>
#include <unordered_map>

namespace hitmarker {

class ResourceManager {
public:
    ~ResourceManager();

    // Future: model and texture loading/caching
    void shutdown();

private:
    std::unordered_map<std::string, Model> models_;
    std::unordered_map<std::string, Texture2D> textures_;
};

} // namespace hitmarker
