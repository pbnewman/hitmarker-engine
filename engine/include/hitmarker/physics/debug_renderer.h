#pragma once

#include "hitmarker/physics/physics_world.h"
#include <raylib.h>

namespace hitmarker {

// Renders physics debug info using raylib primitives
class PhysicsDebugRenderer {
public:
    void drawBodies(const PhysicsWorld& world);
    void setEnabled(bool enabled) { enabled_ = enabled; }
    bool isEnabled() const { return enabled_; }

private:
    bool enabled_ = false;
};

} // namespace hitmarker
