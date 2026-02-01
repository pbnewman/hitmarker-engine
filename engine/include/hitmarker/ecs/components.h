#pragma once

#include "hitmarker/physics/character_controller.h"

#include <Jolt/Jolt.h>
#include <Jolt/Physics/Body/BodyID.h>
#include <raylib.h>

#include <string>

namespace hitmarker {

struct TransformComponent {
    Vector3 position = { 0, 0, 0 };
    Vector3 prevPosition = { 0, 0, 0 };
    ::Quaternion rotation = QuaternionIdentity();
    ::Quaternion prevRotation = QuaternionIdentity();
    Vector3 scale = { 1, 1, 1 };

    // Get interpolated position for rendering
    Vector3 interpolated(float alpha) const {
        return {
            prevPosition.x + (position.x - prevPosition.x) * alpha,
            prevPosition.y + (position.y - prevPosition.y) * alpha,
            prevPosition.z + (position.z - prevPosition.z) * alpha
        };
    }
};

struct VelocityComponent {
    Vector3 linear = { 0, 0, 0 };
    Vector3 angular = { 0, 0, 0 };
};

struct CharacterControllerComponent {
    CharacterController controller;
};

struct PlayerTag {};

enum class MoveState : uint8_t {
    Walking,
    Sprinting,
    Crouching
};

struct PlayerStateComponent {
    MoveState moveState = MoveState::Walking;
    bool grounded = false;
    bool wasGrounded = false;
    float leanAmount = 0.0f;        // -1 left, 0 center, +1 right
    float eyeHeightCurrent = 1.6f;
    float eyeHeightTarget = 1.6f;
    float headBobPhase = 0.0f;
    float speed = 0.0f;
};

struct PlayerInputComponent {
    Vector3 wishDir = { 0, 0, 0 };  // Normalized world-space wish direction
    bool wantSprint = false;
    bool wantCrouch = false;
    bool wantJump = false;
    float wantLean = 0.0f;           // -1 left, 0 center, +1 right
};

struct FPSCameraComponent {
    float yaw = 0.0f;
    float pitch = 0.0f;
    float fov = 90.0f;
    float headBobPhase = 0.0f;
    float leanTilt = 0.0f;
};

struct ColliderComponent {
    JPH::BodyID bodyId;
};

struct ModelComponent {
    Model model;
    Color tint = WHITE;
};

struct NameComponent {
    std::string name;
};

} // namespace hitmarker
