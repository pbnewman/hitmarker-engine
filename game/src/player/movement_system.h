#pragma once

#include "player/movement_config.h"

#include <hitmarker/core/engine.h>
#include <hitmarker/rendering/fps_camera.h>
#include <entt/entt.hpp>

namespace game {

// Translates input actions → PlayerInputComponent wish direction
void playerInputSystem(entt::registry& reg, hitmarker::InputSystem& input, float cameraYaw);

// Core movement state machine: acceleration, state transitions, CharacterVirtual velocity
void playerMovementSystem(entt::registry& reg, hitmarker::PhysicsWorld& physics,
                          hitmarker::EventBus& events, const MovementConfig& config, float fixedDt);

// Update FPS camera from player state
void playerCameraSystem(entt::registry& reg, hitmarker::FPSCamera& camera,
                        const MovementConfig& config, float alpha, float dt);

} // namespace game
