#pragma once

#include <hitmarker/core/engine.h>
#include <hitmarker/ecs/components.h>
#include <entt/entt.hpp>

namespace game {

struct LevelGeometry {
    Vector3 position;
    Vector3 halfExtents;
    Color color;
    const char* name;
};

// Build the complete test arena with physics colliders and ECS entities
void buildTestLevel(entt::registry& reg, hitmarker::PhysicsWorld& physics);

// Render the test level geometry (called each frame in 3D mode)
void renderTestLevel(entt::registry& reg);

} // namespace game
