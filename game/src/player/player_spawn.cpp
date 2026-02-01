#include "player/player_spawn.h"

namespace game {

entt::entity spawnPlayer(entt::registry& reg, hitmarker::PhysicsWorld& physics, Vector3 position) {
    auto player = reg.create();

    // Transform
    auto& transform = reg.emplace<hitmarker::TransformComponent>(player);
    transform.position = position;
    transform.prevPosition = position;

    // Velocity
    reg.emplace<hitmarker::VelocityComponent>(player);

    // Character controller
    auto& cc = reg.emplace<hitmarker::CharacterControllerComponent>(player);
    hitmarker::CharacterConfig charConfig;
    cc.controller.init(physics, position, charConfig);

    // Player tag
    reg.emplace<hitmarker::PlayerTag>(player);

    // Player state
    auto& ps = reg.emplace<hitmarker::PlayerStateComponent>(player);
    ps.eyeHeightCurrent = 1.6f;
    ps.eyeHeightTarget = 1.6f;

    // Player input
    reg.emplace<hitmarker::PlayerInputComponent>(player);

    // FPS Camera component
    reg.emplace<hitmarker::FPSCameraComponent>(player);

    // Name
    reg.emplace<hitmarker::NameComponent>(player, hitmarker::NameComponent{ "Player" });

    return player;
}

} // namespace game
