#pragma once

#include "hitmarker/physics/physics_world.h"

#include <Jolt/Jolt.h>
#include <Jolt/Physics/Character/CharacterVirtual.h>
#include <Jolt/Physics/Collision/Shape/CapsuleShape.h>

#include <raylib.h>

namespace hitmarker {

struct CharacterConfig {
    float standingHeight = 1.8f;
    float standingRadius = 0.3f;
    float crouchingHeight = 1.0f;
    float crouchingRadius = 0.3f;
    float mass = 80.0f;
    float maxSlopeAngle = 50.0f * DEG2RAD;  // ~50 degrees
    float maxStrength = 100.0f;
    float predictiveContactDistance = 0.1f;
};

class CharacterController {
public:
    CharacterController() = default;
    ~CharacterController() = default;

    void init(PhysicsWorld& world, Vector3 startPos, const CharacterConfig& config = {});
    void update(PhysicsWorld& world, float dt);

    void setLinearVelocity(const JPH::Vec3& vel);
    JPH::Vec3 getLinearVelocity() const;

    Vector3 getPosition() const;
    void setPosition(const JPH::RVec3& pos);

    bool isGrounded() const;

    // Shape swapping for crouch/stand
    bool switchToStandingShape(PhysicsWorld& world);
    bool switchToCrouchingShape(PhysicsWorld& world);
    bool isCrouching() const { return isCrouching_; }

    float standingHeight() const { return config_.standingHeight; }
    float crouchingHeight() const { return config_.crouchingHeight; }
    float currentHeight() const { return isCrouching_ ? config_.crouchingHeight : config_.standingHeight; }

    JPH::CharacterVirtual* raw() { return character_.get(); }
    const JPH::CharacterVirtual* raw() const { return character_.get(); }

private:
    JPH::Ref<JPH::CharacterVirtual> character_;
    JPH::Ref<JPH::CapsuleShape> standingShape_;
    JPH::Ref<JPH::CapsuleShape> crouchingShape_;
    CharacterConfig config_;
    bool isCrouching_ = false;
};

} // namespace hitmarker
