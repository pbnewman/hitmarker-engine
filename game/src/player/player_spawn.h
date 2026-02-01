#pragma once

#include <hitmarker/core/engine.h>
#include <hitmarker/ecs/components.h>
#include <entt/entt.hpp>
#include <raylib.h>

namespace game {

// Creates the player entity with all required components
entt::entity spawnPlayer(entt::registry& reg, hitmarker::PhysicsWorld& physics, Vector3 position);

} // namespace game
