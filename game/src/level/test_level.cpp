#include "level/test_level.h"

#include <hitmarker/core/types.h>
#include <cmath>
#include <vector>

namespace game {

static void addBox(entt::registry& reg, hitmarker::PhysicsWorld& physics,
                   Vector3 pos, Vector3 halfExtents, Color color, const char* name) {
    auto entity = reg.create();

    auto& t = reg.emplace<hitmarker::TransformComponent>(entity);
    t.position = pos;
    t.prevPosition = pos;
    t.scale = { halfExtents.x * 2.0f, halfExtents.y * 2.0f, halfExtents.z * 2.0f };

    auto& col = reg.emplace<hitmarker::ColliderComponent>(entity);
    col.bodyId = physics.createStaticBox(pos, halfExtents);

    reg.emplace<hitmarker::NameComponent>(entity, hitmarker::NameComponent{ name });

    // Store color in a simple way using ModelComponent tint
    auto& model = reg.emplace<hitmarker::ModelComponent>(entity);
    model.tint = color;
    model.model = {}; // No model, we render procedurally
}

void buildTestLevel(entt::registry& reg, hitmarker::PhysicsWorld& physics) {
    // --- Floor ---
    physics.createStaticFloor(0.0f);
    {
        auto floor = reg.create();
        auto& t = reg.emplace<hitmarker::TransformComponent>(floor);
        t.position = { 0, -0.5f, 0 };
        t.prevPosition = t.position;
        t.scale = { 200.0f, 1.0f, 200.0f };
        reg.emplace<hitmarker::NameComponent>(floor, hitmarker::NameComponent{ "Floor" });
    }

    // --- Arena walls (perimeter) ---
    float arenaSize = 30.0f;
    float wallHeight = 4.0f;
    float wallThick = 0.5f;

    // North wall
    addBox(reg, physics, { 0, wallHeight / 2, arenaSize },
           { arenaSize + wallThick, wallHeight / 2, wallThick },
           { 80, 80, 90, 255 }, "Wall_North");
    // South wall
    addBox(reg, physics, { 0, wallHeight / 2, -arenaSize },
           { arenaSize + wallThick, wallHeight / 2, wallThick },
           { 80, 80, 90, 255 }, "Wall_South");
    // East wall
    addBox(reg, physics, { arenaSize, wallHeight / 2, 0 },
           { wallThick, wallHeight / 2, arenaSize },
           { 80, 80, 90, 255 }, "Wall_East");
    // West wall
    addBox(reg, physics, { -arenaSize, wallHeight / 2, 0 },
           { wallThick, wallHeight / 2, arenaSize },
           { 80, 80, 90, 255 }, "Wall_West");

    // --- Staircase (various step heights for stair-stepping validation) ---
    int numSteps = 8;
    float stepDepth = 0.4f;
    float stepHeight = 0.25f;
    float stepWidth = 2.0f;
    float stairStartX = 5.0f;
    float stairStartZ = 5.0f;

    for (int i = 0; i < numSteps; ++i) {
        float x = stairStartX;
        float y = stepHeight * static_cast<float>(i + 1) * 0.5f;
        float z = stairStartZ + stepDepth * static_cast<float>(i);
        Vector3 halfExt = { stepWidth / 2, stepHeight * static_cast<float>(i + 1) * 0.5f, stepDepth / 2 };
        addBox(reg, physics, { x, y, z }, halfExt, { 100, 180, 100, 255 }, "Stair");
    }

    // --- Walkable ramp (~30 degrees) ---
    // Approximated with a series of thin steps for Jolt collision
    {
        float rampLen = 6.0f;
        float rampHeight = rampLen * tanf(30.0f * DEG2RAD);
        int rampSteps = 20;
        float rampStepDepth = rampLen / static_cast<float>(rampSteps);
        float rampStepHeight = rampHeight / static_cast<float>(rampSteps);
        float rampStartX = -8.0f;
        float rampStartZ = 5.0f;

        for (int i = 0; i < rampSteps; ++i) {
            float fi = static_cast<float>(i);
            float y = rampStepHeight * (fi + 0.5f);
            float z = rampStartZ + rampStepDepth * fi;
            addBox(reg, physics,
                   { rampStartX, y / 2.0f, z },
                   { 1.5f, y / 2.0f + 0.01f, rampStepDepth / 2.0f },
                   { 80, 200, 80, 255 }, "Ramp_Walkable");
        }
    }

    // --- Steep ramp (~55 degrees, should reject player) ---
    {
        float rampLen = 3.0f;
        float rampHeight = rampLen * tanf(55.0f * DEG2RAD);
        int rampSteps = 15;
        float rampStepDepth = rampLen / static_cast<float>(rampSteps);
        float rampStepHeight = rampHeight / static_cast<float>(rampSteps);
        float rampStartX = -8.0f;
        float rampStartZ = -8.0f;

        for (int i = 0; i < rampSteps; ++i) {
            float fi = static_cast<float>(i);
            float y = rampStepHeight * (fi + 0.5f);
            float z = rampStartZ + rampStepDepth * fi;
            addBox(reg, physics,
                   { rampStartX, y / 2.0f, z },
                   { 1.5f, y / 2.0f + 0.01f, rampStepDepth / 2.0f },
                   { 200, 80, 80, 255 }, "Ramp_Steep");
        }
    }

    // --- Low ceiling section (requires crouch) ---
    {
        float ceilingHeight = 1.2f;
        float sectionLen = 4.0f;
        float sectionWidth = 3.0f;
        float cx = 12.0f;
        float cz = -5.0f;

        // Ceiling
        addBox(reg, physics, { cx, ceilingHeight, cz },
               { sectionWidth / 2, 0.15f, sectionLen / 2 },
               { 200, 200, 80, 255 }, "LowCeiling");

        // Side walls for the low section
        addBox(reg, physics, { cx - sectionWidth / 2 - 0.15f, ceilingHeight / 2, cz },
               { 0.15f, ceilingHeight / 2, sectionLen / 2 },
               { 150, 150, 60, 255 }, "LowCeiling_Wall_L");
        addBox(reg, physics, { cx + sectionWidth / 2 + 0.15f, ceilingHeight / 2, cz },
               { 0.15f, ceilingHeight / 2, sectionLen / 2 },
               { 150, 150, 60, 255 }, "LowCeiling_Wall_R");
    }

    // --- Raised platform with stairs ---
    {
        float platHeight = 2.0f;
        float platX = -15.0f;
        float platZ = -15.0f;
        float platSize = 5.0f;

        // Platform top
        addBox(reg, physics, { platX, platHeight, platZ },
               { platSize / 2, 0.2f, platSize / 2 },
               { 100, 100, 200, 255 }, "Platform");

        // Platform stairs
        int pSteps = 8;
        for (int i = 0; i < pSteps; ++i) {
            float fi = static_cast<float>(i);
            float sh = (platHeight / static_cast<float>(pSteps)) * (fi + 1);
            float sz = platZ - platSize / 2 - 0.4f * fi - 0.2f;
            addBox(reg, physics,
                   { platX, sh / 2, sz },
                   { 1.0f, sh / 2, 0.2f },
                   { 120, 120, 220, 255 }, "PlatformStair");
        }
    }

    // --- Scattered boxes at various heights ---
    struct BoxDef { Vector3 pos; Vector3 halfExt; Color color; const char* name; };
    BoxDef scatteredBoxes[] = {
        // 0.5m boxes (easy step-up)
        { { 3, 0.25f, -3 },  { 0.5f, 0.25f, 0.5f }, { 100, 200, 100, 255 }, "Box_0.5m_A" },
        { { 5, 0.25f, -4 },  { 0.5f, 0.25f, 0.5f }, { 100, 200, 100, 255 }, "Box_0.5m_B" },

        // 1.0m boxes (need jump or stairs)
        { { -3, 0.5f, -3 },  { 0.5f, 0.5f, 0.5f },  { 200, 200, 100, 255 }, "Box_1.0m_A" },
        { { -5, 0.5f, -5 },  { 0.5f, 0.5f, 0.5f },  { 200, 200, 100, 255 }, "Box_1.0m_B" },
        { { -3, 0.5f, -6 },  { 0.5f, 0.5f, 0.5f },  { 200, 200, 100, 255 }, "Box_1.0m_C" },

        // 1.5m boxes (tall obstacle)
        { { 8, 0.75f, -10 }, { 0.75f, 0.75f, 0.75f }, { 200, 100, 100, 255 }, "Box_1.5m_A" },
        { { 10, 0.75f, -8 }, { 0.75f, 0.75f, 0.75f }, { 200, 100, 100, 255 }, "Box_1.5m_B" },

        // Cover-like boxes
        { { 0, 0.6f, 10 },   { 2.0f, 0.6f, 0.3f }, { 120, 140, 160, 255 }, "Cover_A" },
        { { -6, 0.6f, 12 },  { 0.3f, 0.6f, 2.0f }, { 120, 140, 160, 255 }, "Cover_B" },
        { { 6, 0.6f, 14 },   { 2.0f, 0.6f, 0.3f }, { 120, 140, 160, 255 }, "Cover_C" },
    };

    for (const auto& box : scatteredBoxes) {
        addBox(reg, physics, box.pos, box.halfExt, box.color, box.name);
    }
}

void renderTestLevel(entt::registry& reg) {
    // Draw floor
    DrawPlane({ 0, 0, 0 }, { 200, 200 }, { 40, 45, 50, 255 });
    DrawGrid(60, 1.0f);

    // Draw all box-shaped level geometry
    auto view = reg.view<hitmarker::TransformComponent, hitmarker::ModelComponent>();
    for (auto entity : view) {
        auto& t = view.get<hitmarker::TransformComponent>(entity);
        auto& m = view.get<hitmarker::ModelComponent>(entity);

        // Skip floor entity (rendered as plane above)
        if (t.scale.x > 100.0f) continue;

        Vector3 size = t.scale;
        DrawCubeV(t.position, size, m.tint);

        // Slightly darker wireframe
        Color wire = {
            static_cast<unsigned char>(m.tint.r / 2),
            static_cast<unsigned char>(m.tint.g / 2),
            static_cast<unsigned char>(m.tint.b / 2),
            255
        };
        DrawCubeWiresV(t.position, size, wire);
    }
}

} // namespace game
