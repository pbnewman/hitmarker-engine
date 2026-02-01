#pragma once

#include <entt/entt.hpp>

namespace hitmarker {

class PhysicsWorld;
class FPSCamera;
class InputSystem;
struct TimeState;

// Save previous transforms before physics step (for interpolation)
void savePreviousTransforms(entt::registry& reg);

// Copy Jolt CharacterVirtual positions → TransformComponent
void physicsSyncSystem(entt::registry& reg);

} // namespace hitmarker
