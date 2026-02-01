#pragma once

#include <raylib.h>

namespace hitmarker {

struct FPSCameraConfig {
    float mouseSensitivity = 0.002f;
    float pitchMin = -89.0f;
    float pitchMax = 89.0f;
    float defaultFOV = 90.0f;
    float sprintFOVBoost = 5.0f;
    float fovLerpSpeed = 8.0f;
    float headBobFrequency = 8.0f;
    float headBobAmplitude = 0.03f;
    float leanAngle = 10.0f;       // degrees
    float leanOffset = 0.4f;       // meters
    float leanSpeed = 8.0f;        // lerp speed
    float landingPunchAmount = 0.15f;
    float landingPunchRecovery = 6.0f;
};

class FPSCamera {
public:
    void init(const FPSCameraConfig& config = {});

    // Update with mouse deltas and player state
    void updateLook(float mouseDx, float mouseDy);
    void updatePosition(Vector3 position, float eyeHeight, float alpha);

    // State setters for effects
    void setTargetFOV(float fov);
    void setLeanAmount(float lean); // -1 left, 0 center, +1 right
    void setHeadBobPhase(float phase);
    void triggerLandingPunch();
    void setSprinting(bool sprinting);

    void update(float dt);

    Camera3D& camera() { return camera_; }
    const Camera3D& camera() const { return camera_; }

    float yaw() const { return yaw_; }
    float pitch() const { return pitch_; }
    float currentFOV() const { return currentFOV_; }

    FPSCameraConfig& config() { return config_; }
    const FPSCameraConfig& config() const { return config_; }

private:
    Camera3D camera_{};
    FPSCameraConfig config_;

    float yaw_ = 0.0f;
    float pitch_ = 0.0f;
    float currentFOV_ = 90.0f;
    float targetFOV_ = 90.0f;
    float currentLean_ = 0.0f;
    float targetLean_ = 0.0f;
    float headBobOffset_ = 0.0f;
    float headBobPhase_ = 0.0f;
    float landingPunch_ = 0.0f;
    bool sprinting_ = false;
};

} // namespace hitmarker
