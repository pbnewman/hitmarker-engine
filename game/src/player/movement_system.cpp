#include "player/movement_system.h"

#include <hitmarker/ecs/components.h>
#include <hitmarker/core/types.h>
#include <hitmarker/events/event_bus.h>
#include <hitmarker/input/input_system.h>
#include <hitmarker/physics/physics_world.h>

#include <cmath>
#include <algorithm>

namespace game {

void playerInputSystem(entt::registry& reg, hitmarker::InputSystem& input, float cameraYaw) {
    auto view = reg.view<hitmarker::PlayerInputComponent, hitmarker::PlayerTag>();
    for (auto entity : view) {
        auto& pi = view.get<hitmarker::PlayerInputComponent>(entity);

        // Build local wish direction from WASD
        float wishX = 0.0f;
        float wishZ = 0.0f;

        if (input.held(hitmarker::ActionId::MoveForward))  wishZ += 1.0f;
        if (input.held(hitmarker::ActionId::MoveBackward)) wishZ -= 1.0f;
        if (input.held(hitmarker::ActionId::MoveLeft))     wishX -= 1.0f;
        if (input.held(hitmarker::ActionId::MoveRight))    wishX += 1.0f;

        // Rotate wish direction by camera yaw to get world-space direction
        float cosYaw = cosf(cameraYaw);
        float sinYaw = sinf(cameraYaw);

        Vector3 worldWish = {
            wishX * (-sinYaw) + wishZ * cosYaw,
            0.0f,
            wishX * cosYaw + wishZ * sinYaw
        };

        // Normalize if nonzero
        float len = sqrtf(worldWish.x * worldWish.x + worldWish.z * worldWish.z);
        if (len > 0.001f) {
            worldWish.x /= len;
            worldWish.z /= len;
        }

        pi.wishDir = worldWish;
        pi.wantSprint = input.held(hitmarker::ActionId::Sprint);
        pi.wantCrouch = input.held(hitmarker::ActionId::Crouch);
        pi.wantJump = input.pressed(hitmarker::ActionId::Jump);

        // Lean: -1 left, +1 right
        float lean = 0.0f;
        if (input.held(hitmarker::ActionId::LeanLeft))  lean -= 1.0f;
        if (input.held(hitmarker::ActionId::LeanRight)) lean += 1.0f;
        pi.wantLean = lean;
    }
}

void playerMovementSystem(entt::registry& reg, hitmarker::PhysicsWorld& physics,
                          hitmarker::EventBus& events, const MovementConfig& config, float fixedDt) {
    auto view = reg.view<hitmarker::PlayerInputComponent, hitmarker::PlayerStateComponent,
                         hitmarker::CharacterControllerComponent, hitmarker::PlayerTag>();

    for (auto entity : view) {
        auto& pi = view.get<hitmarker::PlayerInputComponent>(entity);
        auto& ps = view.get<hitmarker::PlayerStateComponent>(entity);
        auto& cc = view.get<hitmarker::CharacterControllerComponent>(entity);

        auto& controller = cc.controller;
        bool grounded = controller.isGrounded();

        // Track grounded state transitions
        ps.wasGrounded = ps.grounded;
        ps.grounded = grounded;

        // Landing event
        if (grounded && !ps.wasGrounded) {
            JPH::Vec3 vel = controller.getLinearVelocity();
            float impactSpeed = -vel.GetY();
            if (impactSpeed > 0.5f) {
                events.publish<hitmarker::PlayerLandedEvent>(impactSpeed);
            }
        }

        // --- State machine transitions ---
        hitmarker::MoveState prevState = ps.moveState;

        // Crouch (hold to crouch)
        if (pi.wantCrouch && grounded) {
            if (ps.moveState != hitmarker::MoveState::Crouching) {
                if (controller.switchToCrouchingShape(physics)) {
                    ps.moveState = hitmarker::MoveState::Crouching;
                    events.publish<hitmarker::PlayerCrouchedEvent>();
                }
            }
        } else if (ps.moveState == hitmarker::MoveState::Crouching) {
            // Try to stand up
            if (controller.switchToStandingShape(physics)) {
                ps.moveState = hitmarker::MoveState::Walking;
                events.publish<hitmarker::PlayerStoodUpEvent>();
            }
            // If can't stand (low ceiling), stay crouching
        }

        // Sprint (forward only, not crouching)
        if (pi.wantSprint && grounded && ps.moveState != hitmarker::MoveState::Crouching) {
            // Only sprint if moving forward (wishDir has positive Z component relative to facing)
            float wishLen = sqrtf(pi.wishDir.x * pi.wishDir.x + pi.wishDir.z * pi.wishDir.z);
            if (wishLen > 0.1f) {
                if (ps.moveState != hitmarker::MoveState::Sprinting) {
                    ps.moveState = hitmarker::MoveState::Sprinting;
                    events.publish<hitmarker::PlayerSprintStartedEvent>();
                }
            }
        } else if (ps.moveState == hitmarker::MoveState::Sprinting) {
            ps.moveState = hitmarker::MoveState::Walking;
            events.publish<hitmarker::PlayerSprintStoppedEvent>();
        }

        // --- Compute target speed based on state ---
        float targetSpeed = config.walkSpeed;
        switch (ps.moveState) {
            case hitmarker::MoveState::Walking:   targetSpeed = config.walkSpeed; break;
            case hitmarker::MoveState::Sprinting:  targetSpeed = config.sprintSpeed; break;
            case hitmarker::MoveState::Crouching:  targetSpeed = config.crouchSpeed; break;
        }

        // --- Acceleration model ---
        JPH::Vec3 currentVel = controller.getLinearVelocity();
        float currentY = currentVel.GetY(); // Preserve vertical velocity

        // Horizontal velocity
        JPH::Vec3 horizontalVel(currentVel.GetX(), 0.0f, currentVel.GetZ());
        JPH::Vec3 wishDirJolt(pi.wishDir.x, 0.0f, pi.wishDir.z);

        float accel = grounded ? config.groundAcceleration : config.airAcceleration;
        float decel = grounded ? config.groundDeceleration : config.airDeceleration;

        float wishLen = wishDirJolt.Length();

        if (wishLen > 0.001f) {
            // Accelerate toward wish direction
            JPH::Vec3 wishVel = wishDirJolt * targetSpeed;
            JPH::Vec3 delta = wishVel - horizontalVel;
            float deltaLen = delta.Length();
            if (deltaLen > 0.001f) {
                float step = accel * fixedDt;
                if (step > deltaLen) step = deltaLen;
                horizontalVel = horizontalVel + delta * (step / deltaLen);
            }
        } else {
            // Decelerate (friction)
            float speed = horizontalVel.Length();
            if (speed > 0.001f) {
                float drop = decel * fixedDt;
                float newSpeed = std::max(0.0f, speed - drop);
                horizontalVel = horizontalVel * (newSpeed / speed);
            }
        }

        // --- Jump ---
        float newY = currentY;
        if (pi.wantJump && grounded) {
            newY = config.jumpImpulse;
            events.publish<hitmarker::PlayerJumpedEvent>();
        }

        // Set final velocity
        JPH::Vec3 finalVel(horizontalVel.GetX(), newY, horizontalVel.GetZ());
        controller.setLinearVelocity(finalVel);

        // Update CharacterVirtual (gravity, stair stepping, etc.)
        controller.update(physics, fixedDt);

        // Record speed for debug/effects
        JPH::Vec3 postVel = controller.getLinearVelocity();
        ps.speed = JPH::Vec3(postVel.GetX(), 0.0f, postVel.GetZ()).Length();

        // --- Lean ---
        ps.leanAmount = pi.wantLean;

        // --- Eye height transition ---
        ps.eyeHeightTarget = (ps.moveState == hitmarker::MoveState::Crouching)
            ? config.crouchingEyeHeight : config.standingEyeHeight;
        float eyeDiff = ps.eyeHeightTarget - ps.eyeHeightCurrent;
        ps.eyeHeightCurrent += eyeDiff * std::min(1.0f, config.eyeHeightLerpSpeed * fixedDt);

        // --- Head bob phase ---
        if (grounded && ps.speed > 0.5f) {
            float freq = config.headBobFrequencyWalk;
            if (ps.moveState == hitmarker::MoveState::Sprinting) freq = config.headBobFrequencySprint;
            ps.headBobPhase += freq * fixedDt;
        } else {
            // Decay phase to 0
            ps.headBobPhase *= 0.9f;
        }

        (void)prevState;
    }
}

void playerCameraSystem(entt::registry& reg, hitmarker::FPSCamera& camera,
                        const MovementConfig& config, float alpha, float dt) {
    auto view = reg.view<hitmarker::TransformComponent, hitmarker::PlayerStateComponent,
                         hitmarker::PlayerTag>();

    for (auto entity : view) {
        auto& transform = view.get<hitmarker::TransformComponent>(entity);
        auto& ps = view.get<hitmarker::PlayerStateComponent>(entity);

        // Interpolated position for smooth rendering
        Vector3 interpPos = transform.interpolated(alpha);

        // Camera effects based on state
        camera.setSprinting(ps.moveState == hitmarker::MoveState::Sprinting);
        camera.setLeanAmount(ps.leanAmount);
        camera.setHeadBobPhase(ps.headBobPhase);

        // Head bob amplitude based on state
        float amplitude = config.headBobAmplitudeWalk;
        if (ps.moveState == hitmarker::MoveState::Sprinting) amplitude = config.headBobAmplitudeSprint;
        if (ps.moveState == hitmarker::MoveState::Crouching) amplitude = config.headBobAmplitudeCrouch;
        camera.config().headBobAmplitude = amplitude;

        // Landing punch
        if (ps.grounded && !ps.wasGrounded) {
            camera.triggerLandingPunch();
        }

        camera.update(dt);
        camera.updatePosition(interpPos, ps.eyeHeightCurrent, alpha);
    }
}

} // namespace game
