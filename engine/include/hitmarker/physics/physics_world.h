#pragma once

#include "hitmarker/physics/collision_layers.h"

#include <Jolt/Jolt.h>
#include <Jolt/Core/TempAllocator.h>
#include <Jolt/Core/JobSystemThreadPool.h>
#include <Jolt/Physics/PhysicsSystem.h>
#include <Jolt/Physics/Body/BodyID.h>

#include <raylib.h>
#include <memory>

namespace hitmarker {

class PhysicsWorld {
public:
    PhysicsWorld() = default;
    ~PhysicsWorld();

    bool init();
    void shutdown();
    void step(float fixedDt);

    // Helpers for static geometry
    JPH::BodyID createStaticFloor(float yPos = 0.0f);
    JPH::BodyID createStaticBox(Vector3 position, Vector3 halfExtents);

    JPH::PhysicsSystem& system() { return *physicsSystem_; }
    const JPH::PhysicsSystem& system() const { return *physicsSystem_; }
    JPH::BodyInterface& bodyInterface();
    JPH::TempAllocator* tempAllocator() { return tempAllocator_.get(); }

    uint32_t bodyCount() const;
    uint64_t stepCount() const { return stepCount_; }

private:
    std::unique_ptr<JPH::TempAllocatorImpl> tempAllocator_;
    std::unique_ptr<JPH::JobSystemThreadPool> jobSystem_;
    std::unique_ptr<JPH::PhysicsSystem> physicsSystem_;

    BPLayerInterfaceImpl bpLayerInterface_;
    ObjectVsBroadPhaseLayerFilterImpl objectVsBpFilter_;
    ObjectLayerPairFilterImpl objectLayerPairFilter_;

    uint64_t stepCount_ = 0;
    bool initialized_ = false;
};

} // namespace hitmarker
