#include "hitmarker/physics/physics_world.h"

#include <Jolt/Jolt.h>
#include <Jolt/Physics/Body/BodyCreationSettings.h>
#include <Jolt/Physics/Collision/Shape/BoxShape.h>
#include <Jolt/Physics/Body/BodyActivationListener.h>

#include <thread>

namespace hitmarker {

PhysicsWorld::~PhysicsWorld() {
    if (initialized_) {
        shutdown();
    }
}

bool PhysicsWorld::init() {
    const uint32_t maxBodies = 4096;
    const uint32_t numBodyMutexes = 0; // default
    const uint32_t maxBodyPairs = 4096;
    const uint32_t maxContactConstraints = 2048;

    tempAllocator_ = std::make_unique<JPH::TempAllocatorImpl>(10 * 1024 * 1024); // 10 MB
    jobSystem_ = std::make_unique<JPH::JobSystemThreadPool>(
        JPH::cMaxPhysicsJobs, JPH::cMaxPhysicsBarriers,
        static_cast<int>(std::thread::hardware_concurrency()) - 1
    );

    physicsSystem_ = std::make_unique<JPH::PhysicsSystem>();
    physicsSystem_->Init(
        maxBodies, numBodyMutexes, maxBodyPairs, maxContactConstraints,
        bpLayerInterface_, objectVsBpFilter_, objectLayerPairFilter_
    );

    physicsSystem_->SetGravity(JPH::Vec3(0.0f, -9.81f, 0.0f));

    initialized_ = true;
    return true;
}

void PhysicsWorld::shutdown() {
    if (!initialized_) return;
    physicsSystem_.reset();
    jobSystem_.reset();
    tempAllocator_.reset();
    initialized_ = false;
}

void PhysicsWorld::step(float fixedDt) {
    if (!initialized_) return;
    physicsSystem_->Update(fixedDt, 1, tempAllocator_.get(), jobSystem_.get());
    stepCount_++;
}

JPH::BodyID PhysicsWorld::createStaticFloor(float yPos) {
    auto& bi = bodyInterface();
    JPH::BoxShapeSettings floorShape(JPH::Vec3(100.0f, 0.5f, 100.0f));
    auto result = floorShape.Create();
    JPH::BodyCreationSettings floorSettings(
        result.Get(),
        JPH::RVec3(0.0, static_cast<double>(yPos) - 0.5, 0.0),
        JPH::Quat::sIdentity(),
        JPH::EMotionType::Static,
        Layers::NON_MOVING
    );
    JPH::BodyID floorId = bi.CreateAndAddBody(floorSettings, JPH::EActivation::DontActivate);
    return floorId;
}

JPH::BodyID PhysicsWorld::createStaticBox(Vector3 position, Vector3 halfExtents) {
    auto& bi = bodyInterface();
    JPH::BoxShapeSettings boxShape(JPH::Vec3(halfExtents.x, halfExtents.y, halfExtents.z));
    auto result = boxShape.Create();
    JPH::BodyCreationSettings boxSettings(
        result.Get(),
        JPH::RVec3(static_cast<double>(position.x),
                    static_cast<double>(position.y),
                    static_cast<double>(position.z)),
        JPH::Quat::sIdentity(),
        JPH::EMotionType::Static,
        Layers::NON_MOVING
    );
    JPH::BodyID bodyId = bi.CreateAndAddBody(boxSettings, JPH::EActivation::DontActivate);
    return bodyId;
}

JPH::BodyInterface& PhysicsWorld::bodyInterface() {
    return physicsSystem_->GetBodyInterface();
}

uint32_t PhysicsWorld::bodyCount() const {
    return physicsSystem_->GetNumBodies();
}

} // namespace hitmarker
