#include "hitmarker/ecs/systems.h"
#include "hitmarker/ecs/components.h"
#include "hitmarker/core/types.h"

namespace hitmarker {

void savePreviousTransforms(entt::registry& reg) {
    auto view = reg.view<TransformComponent>();
    for (auto entity : view) {
        auto& t = view.get<TransformComponent>(entity);
        t.prevPosition = t.position;
        t.prevRotation = t.rotation;
    }
}

void physicsSyncSystem(entt::registry& reg) {
    // Sync CharacterVirtual positions to TransformComponent
    auto view = reg.view<TransformComponent, CharacterControllerComponent>();
    for (auto entity : view) {
        auto& transform = view.get<TransformComponent>(entity);
        auto& cc = view.get<CharacterControllerComponent>(entity);
        transform.position = cc.controller.getPosition();
    }
}

} // namespace hitmarker
