#pragma once

namespace game {

struct MovementConfig {
    // Speeds (m/s)
    float walkSpeed = 3.8f;
    float sprintSpeed = 6.0f;
    float crouchSpeed = 2.0f;

    // Acceleration / deceleration (m/s^2)
    float groundAcceleration = 50.0f;
    float groundDeceleration = 40.0f;
    float airAcceleration = 8.0f;
    float airDeceleration = 2.0f;

    // Jump
    float jumpImpulse = 5.5f;      // m/s upward

    // Eye heights (meters from character origin at feet)
    float standingEyeHeight = 1.6f;
    float crouchingEyeHeight = 0.8f;
    float eyeHeightLerpSpeed = 10.0f;

    // Lean
    float leanAngle = 10.0f;       // degrees
    float leanOffset = 0.4f;       // meters lateral
    float leanSpeed = 8.0f;        // lerp speed

    // Head bob
    float headBobFrequencyWalk = 8.0f;
    float headBobFrequencySprint = 11.0f;
    float headBobAmplitudeWalk = 0.025f;
    float headBobAmplitudeSprint = 0.04f;
    float headBobAmplitudeCrouch = 0.015f;

    // Sprint
    float sprintFOVBoost = 5.0f;

    // Gravity override (Jolt handles default gravity, this is for extra tweaking)
    float gravityScale = 1.0f;
};

} // namespace game
