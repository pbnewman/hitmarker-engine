#include "hitmarker/resource/resource_manager.h"

namespace hitmarker {

ResourceManager::~ResourceManager() {
    shutdown();
}

void ResourceManager::shutdown() {
    for (auto& [name, model] : models_) {
        UnloadModel(model);
    }
    models_.clear();

    for (auto& [name, texture] : textures_) {
        UnloadTexture(texture);
    }
    textures_.clear();
}

} // namespace hitmarker
