#include "hitmarker/rendering/fps_camera.h"

#include <cmath>
#include <algorithm>

namespace hitmarker {

void FPSCamera::init(const FPSCameraConfig& config) {
    config_ = config;
    currentFOV_ = config.defaultFOV;
    targetFOV_ = config.defaultFOV;

    camera_.projection = CAMERA_PERSPECTIVE;
    camera_.fovy = config.defaultFOV;
    camera_.up = { 0.0f, 1.0f, 0.0f };
    camera_.position = { 0.0f, 1.6f, 0.0f };
    camera_.target = { 0.0f, 1.6f, -1.0f };
}

void FPSCamera::updateLook(float mouseDx, float mouseDy) {
    yaw_ -= mouseDx * config_.mouseSensitivity;
    pitch_ -= mouseDy * config_.mouseSensitivity;

    // Clamp pitch
    float minRad = config_.pitchMin * DEG2RAD;
    float maxRad = config_.pitchMax * DEG2RAD;
    pitch_ = std::clamp(pitch_, minRad, maxRad);
}

void FPSCamera::updatePosition(Vector3 position, float eyeHeight, float alpha) {
    (void)alpha; // Used externally for interpolation before calling this

    float effectiveEyeHeight = eyeHeight + headBobOffset_ + landingPunch_;

    // Apply lean offset
    float leanRad = currentLean_ * config_.leanAngle * DEG2RAD;
    float leanOffsetX = currentLean_ * config_.leanOffset;

    // Camera position: base position + eye height + lean
    float cosYaw = cosf(yaw_);
    float sinYaw = sinf(yaw_);

    // Lean is perpendicular to forward direction
    float rightX = -sinYaw;
    float rightZ = cosYaw;  // Fixed: perpendicular to forward

    camera_.position = {
        position.x + rightX * leanOffsetX,
        position.y + effectiveEyeHeight,
        position.z + rightZ * leanOffsetX
    };

    // Forward direction from yaw/pitch
    float cosPitch = cosf(pitch_);
    Vector3 forward = {
        cosYaw * cosPitch,
        sinf(pitch_),
        sinYaw * cosPitch
    };

    camera_.target = {
        camera_.position.x + forward.x,
        camera_.position.y + forward.y,
        camera_.position.z + forward.z
    };

    // Apply lean tilt to camera up vector
    camera_.up = {
        sinf(-leanRad),
        cosf(-leanRad),
        0.0f
    };

    camera_.fovy = currentFOV_;
}

void FPSCamera::setTargetFOV(float fov) {
    targetFOV_ = fov;
}

void FPSCamera::setLeanAmount(float lean) {
    targetLean_ = lean;
}

void FPSCamera::setHeadBobPhase(float phase) {
    headBobPhase_ = phase;
}

void FPSCamera::triggerLandingPunch() {
    landingPunch_ = -config_.landingPunchAmount;
}

void FPSCamera::setSprinting(bool sprinting) {
    sprinting_ = sprinting;
    targetFOV_ = sprinting ? (config_.defaultFOV + config_.sprintFOVBoost) : config_.defaultFOV;
}

void FPSCamera::update(float dt) {
    // Smooth FOV
    currentFOV_ += (targetFOV_ - currentFOV_) * std::min(1.0f, config_.fovLerpSpeed * dt);

    // Smooth lean
    currentLean_ += (targetLean_ - currentLean_) * std::min(1.0f, config_.leanSpeed * dt);

    // Head bob
    headBobOffset_ = sinf(headBobPhase_) * config_.headBobAmplitude;

    // Landing punch recovery
    if (landingPunch_ < 0.0f) {
        landingPunch_ += config_.landingPunchRecovery * dt;
        if (landingPunch_ > 0.0f) landingPunch_ = 0.0f;
    }
}

} // namespace hitmarker
