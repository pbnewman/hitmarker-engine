#include "hitmarker/physics/debug_renderer.h"
#include "hitmarker/core/types.h"

#include <Jolt/Jolt.h>
#include <Jolt/Physics/Body/BodyManager.h>
#include <Jolt/Physics/PhysicsSystem.h>

namespace hitmarker {

void PhysicsDebugRenderer::drawBodies(const PhysicsWorld& world) {
    if (!enabled_) return;

    // Draw AABBs of all active bodies as wireframe boxes
    JPH::BodyManager::DrawSettings settings;
    // We manually iterate bodies and draw simple wireframes
    auto& system = world.system();
    auto& bodyLockInterface = system.GetBodyLockInterface();

    // Simple visualization: draw all body AABBs
    JPH::BodyIDVector bodyIds;
    system.GetBodies(bodyIds);

    for (const auto& bodyId : bodyIds) {
        JPH::BodyLockRead lock(bodyLockInterface, bodyId);
        if (!lock.Succeeded()) continue;

        const JPH::Body& body = lock.GetBody();
        JPH::AABox bounds = body.GetWorldSpaceBounds();

        Vector3 min = toRaylib(bounds.mMin);
        Vector3 max = toRaylib(bounds.mMax);
        Vector3 center = {
            (min.x + max.x) * 0.5f,
            (min.y + max.y) * 0.5f,
            (min.z + max.z) * 0.5f
        };
        Vector3 size = {
            max.x - min.x,
            max.y - min.y,
            max.z - min.z
        };

        Color color = body.IsStatic() ? GREEN : (body.IsActive() ? YELLOW : RED);
        DrawCubeWiresV(center, size, color);
    }
}

} // namespace hitmarker
