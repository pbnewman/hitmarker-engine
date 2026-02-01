#include "hitmarker/physics/character_controller.h"
#include "hitmarker/physics/collision_layers.h"
#include "hitmarker/core/types.h"

#include <Jolt/Jolt.h>
#include <Jolt/Physics/Character/CharacterVirtual.h>
#include <Jolt/Physics/Collision/Shape/CapsuleShape.h>
#include <Jolt/Physics/Collision/Shape/RotatedTranslatedShape.h>

namespace hitmarker {

void CharacterController::init(PhysicsWorld& world, Vector3 startPos, const CharacterConfig& config) {
    config_ = config;

    // Create standing capsule: half-height is from center to tip (excluding caps)
    float standHalfHeight = (config.standingHeight - 2.0f * config.standingRadius) * 0.5f;
    standHalfHeight = std::max(standHalfHeight, 0.01f);
    standingShape_ = new JPH::CapsuleShape(standHalfHeight, config.standingRadius);

    // Create crouching capsule
    float crouchHalfHeight = (config.crouchingHeight - 2.0f * config.crouchingRadius) * 0.5f;
    crouchHalfHeight = std::max(crouchHalfHeight, 0.01f);
    crouchingShape_ = new JPH::CapsuleShape(crouchHalfHeight, config.crouchingRadius);

    // Wrap in RotatedTranslatedShape to shift origin to feet
    float standOffset = config.standingHeight * 0.5f;
    JPH::RotatedTranslatedShapeSettings standRTSettings(
        JPH::Vec3(0, standOffset, 0), JPH::Quat::sIdentity(), standingShape_
    );

    // CharacterVirtual settings
    JPH::CharacterVirtualSettings settings;
    settings.mShape = standRTSettings.Create().Get();
    settings.mMaxSlopeAngle = config.maxSlopeAngle;
    settings.mMass = config.mass;
    settings.mMaxStrength = config.maxStrength;
    settings.mPredictiveContactDistance = config.predictiveContactDistance;
    settings.mUp = JPH::Vec3::sAxisY();
    settings.mSupportingVolume = JPH::Plane(JPH::Vec3::sAxisY(), -config.standingRadius);

    character_ = new JPH::CharacterVirtual(
        &settings,
        toJoltR(startPos),
        JPH::Quat::sIdentity(),
        0,  // user data
        &world.system()
    );
}

void CharacterController::update(PhysicsWorld& world, float dt) {
    if (!character_) return;

    // ExtendedUpdate handles stair stepping, slope sliding, floor sticking
    JPH::CharacterVirtual::ExtendedUpdateSettings updateSettings;
    updateSettings.mStickToFloorStepDown = JPH::Vec3(0, -0.5f, 0);
    updateSettings.mWalkStairsStepUp = JPH::Vec3(0, 0.4f, 0);
    updateSettings.mWalkStairsMinStepForward = 0.02f;
    updateSettings.mWalkStairsStepForwardTest = 0.15f;

    auto& system = world.system();
    auto* tempAlloc = world.tempAllocator();

    character_->ExtendedUpdate(
        dt,
        system.GetGravity(),
        updateSettings,
        system.GetDefaultBroadPhaseLayerFilter(Layers::PLAYER),
        system.GetDefaultLayerFilter(Layers::PLAYER),
        {},  // body filter
        {},  // shape filter
        *tempAlloc
    );
}

void CharacterController::setLinearVelocity(const JPH::Vec3& vel) {
    if (character_) character_->SetLinearVelocity(vel);
}

JPH::Vec3 CharacterController::getLinearVelocity() const {
    if (!character_) return JPH::Vec3::sZero();
    return character_->GetLinearVelocity();
}

Vector3 CharacterController::getPosition() const {
    if (!character_) return { 0, 0, 0 };
    return toRaylib(character_->GetPosition());
}

void CharacterController::setPosition(const JPH::RVec3& pos) {
    if (character_) character_->SetPosition(pos);
}

bool CharacterController::isGrounded() const {
    if (!character_) return false;
    return character_->GetGroundState() == JPH::CharacterVirtual::EGroundState::OnGround;
}

bool CharacterController::switchToStandingShape(PhysicsWorld& world) {
    if (!character_ || !isCrouching_) return true;

    float standOffset = config_.standingHeight * 0.5f;
    JPH::RotatedTranslatedShapeSettings rtSettings(
        JPH::Vec3(0, standOffset, 0), JPH::Quat::sIdentity(), standingShape_
    );
    auto shape = rtSettings.Create().Get();

    auto& system = world.system();
    bool success = character_->SetShape(
        shape,
        1.5f * system.GetPhysicsSettings().mPenetrationSlop,
        system.GetDefaultBroadPhaseLayerFilter(Layers::PLAYER),
        system.GetDefaultLayerFilter(Layers::PLAYER),
        {},
        {},
        *world.tempAllocator()
    );

    if (success) {
        isCrouching_ = false;
    }
    return success;
}

bool CharacterController::switchToCrouchingShape(PhysicsWorld& world) {
    if (!character_ || isCrouching_) return true;

    float crouchOffset = config_.crouchingHeight * 0.5f;
    JPH::RotatedTranslatedShapeSettings rtSettings(
        JPH::Vec3(0, crouchOffset, 0), JPH::Quat::sIdentity(), crouchingShape_
    );
    auto shape = rtSettings.Create().Get();

    auto& system = world.system();
    character_->SetShape(
        shape,
        1.5f * system.GetPhysicsSettings().mPenetrationSlop,
        system.GetDefaultBroadPhaseLayerFilter(Layers::PLAYER),
        system.GetDefaultLayerFilter(Layers::PLAYER),
        {},
        {},
        *world.tempAllocator()
    );

    isCrouching_ = true;
    return true;
}

} // namespace hitmarker
