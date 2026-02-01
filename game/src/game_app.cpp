#include "game_app.h"
#include "player/player_spawn.h"
#include "player/movement_system.h"
#include "level/test_level.h"

#include <hitmarker/ecs/systems.h>
#include <hitmarker/ecs/components.h>
#include <hitmarker/core/types.h>
#include <hitmarker/physics/debug_renderer.h>

#include <imgui.h>
#include <raylib.h>

#include <cstdio>

namespace game {

bool GameApp::init() {
    hitmarker::EngineConfig config;
    config.windowTitle = "Hitmarker Engine — FPS Prototype";
    config.windowWidth = 1920;
    config.windowHeight = 1080;

    if (!engine_.init(config)) {
        return false;
    }

    // Lock cursor for FPS mode
    DisableCursor();
    cursorLocked_ = true;

    // Init FPS camera
    fpsCamera_.init();

    // Build test level
    buildTestLevel(engine_.registry(), engine_.physics());

    // Spawn player
    spawnPlayer(engine_.registry(), engine_.physics(), { 0.0f, 1.0f, 0.0f });

    // Setup debug panels
    setupDebugPanels();

    return true;
}

void GameApp::run() {
    auto& time = engine_.time();
    auto& input = engine_.input();
    auto& physics = engine_.physics();
    auto& renderer = engine_.renderer();
    auto& debugUI = engine_.debugUI();
    auto& events = engine_.events();
    auto& reg = engine_.registry();

    hitmarker::PhysicsDebugRenderer physDebugRenderer;

    while (!engine_.shouldClose()) {
        float dt = GetFrameTime();
        time.beginFrame(dt);

        // --- 1. Poll input ---
        input.poll();

        // Toggle debug UI
        if (input.pressed(hitmarker::ActionId::ToggleDebugUI)) {
            debugUI.toggle();
        }

        // Toggle cursor lock
        if (input.pressed(hitmarker::ActionId::ToggleCursor)) {
            cursorLocked_ = !cursorLocked_;
            if (cursorLocked_) {
                DisableCursor();
            } else {
                EnableCursor();
            }
        }

        // --- 2. Player input system ---
        if (cursorLocked_ && !debugUI.wantCaptureMouse()) {
            fpsCamera_.updateLook(input.mouseDeltaX(), input.mouseDeltaY());
        }
        playerInputSystem(reg, input, fpsCamera_.yaw());

        // --- 3. Fixed timestep loop ---
        while (time.shouldStep()) {
            // a. Save previous transforms
            hitmarker::savePreviousTransforms(reg);

            // b. Player movement system
            playerMovementSystem(reg, physics, events, movementConfig_, time.fixedDt);

            // c. Jolt physics step (for rigid bodies)
            physics.step(time.fixedDt);

            // d. CharacterVirtual is updated inside playerMovementSystem

            // e. Sync physics → transforms
            hitmarker::physicsSyncSystem(reg);
        }

        // --- 4. Compute interpolation alpha ---
        time.computeAlpha();

        // --- 5. Player camera system ---
        playerCameraSystem(reg, fpsCamera_, movementConfig_, time.alpha, dt);

        // --- 6. Render ---
        renderer.beginFrame();
        renderer.begin3D(fpsCamera_.camera());

        renderTestLevel(reg);
        physDebugRenderer.drawBodies(physics);

        renderer.end3D();

        // HUD info (always visible)
        DrawFPS(10, 10);

        // Crosshair
        int cx = GetScreenWidth() / 2;
        int cy = GetScreenHeight() / 2;
        DrawLine(cx - 6, cy, cx + 6, cy, { 200, 200, 200, 180 });
        DrawLine(cx, cy - 6, cx, cy + 6, { 200, 200, 200, 180 });

        // --- 7. Debug UI ---
        debugUI.beginFrame();
        debugUI.drawPanels();
        debugUI.endFrame();

        renderer.endFrame();

        // Update deferred events
        events.update();
    }
}

void GameApp::shutdown() {
    engine_.shutdown();
}

void GameApp::setupDebugPanels() {
    auto& debugUI = engine_.debugUI();
    auto& reg = engine_.registry();
    auto& physics = engine_.physics();
    auto& time = engine_.time();
    auto& input = engine_.input();

    // --- Performance panel ---
    debugUI.addPanel("Performance", [&time]() {
        ImGui::Text("FPS: %d", GetFPS());
        ImGui::Text("Frame Time: %.2f ms", static_cast<double>(time.frameDt) * 1000.0);
        ImGui::Text("Physics Tick: %llu", time.tickCount);
        ImGui::Text("Alpha: %.3f", static_cast<double>(time.alpha));
        ImGui::Text("Fixed Dt: %.4f (%.0f Hz)", static_cast<double>(time.fixedDt),
                     static_cast<double>(1.0f / time.fixedDt));
    });

    // --- Player state panel ---
    debugUI.addPanel("Player State", [&reg, this]() {
        auto view = reg.view<hitmarker::PlayerStateComponent, hitmarker::TransformComponent,
                             hitmarker::PlayerTag>();
        for (auto entity : view) {
            auto& ps = view.get<hitmarker::PlayerStateComponent>(entity);
            auto& t = view.get<hitmarker::TransformComponent>(entity);

            const char* stateNames[] = { "Walking", "Sprinting", "Crouching" };
            ImGui::Text("State: %s", stateNames[static_cast<int>(ps.moveState)]);
            ImGui::Text("Grounded: %s", ps.grounded ? "Yes" : "No");
            ImGui::Text("Speed: %.2f m/s", static_cast<double>(ps.speed));
            ImGui::Text("Position: (%.2f, %.2f, %.2f)",
                        static_cast<double>(t.position.x),
                        static_cast<double>(t.position.y),
                        static_cast<double>(t.position.z));
            ImGui::Text("Eye Height: %.2f", static_cast<double>(ps.eyeHeightCurrent));
            ImGui::Text("Lean: %.2f", static_cast<double>(ps.leanAmount));
            ImGui::Text("Camera Yaw: %.1f deg", static_cast<double>(fpsCamera_.yaw() * RAD2DEG));
            ImGui::Text("Camera Pitch: %.1f deg", static_cast<double>(fpsCamera_.pitch() * RAD2DEG));
        }
    });

    // --- Movement tuning panel ---
    debugUI.addPanel("Movement Tuning", [this]() {
        auto& c = movementConfig_;
        ImGui::SliderFloat("Walk Speed", &c.walkSpeed, 1.0f, 10.0f);
        ImGui::SliderFloat("Sprint Speed", &c.sprintSpeed, 3.0f, 15.0f);
        ImGui::SliderFloat("Crouch Speed", &c.crouchSpeed, 0.5f, 5.0f);
        ImGui::Separator();
        ImGui::SliderFloat("Ground Accel", &c.groundAcceleration, 5.0f, 100.0f);
        ImGui::SliderFloat("Ground Decel", &c.groundDeceleration, 5.0f, 100.0f);
        ImGui::SliderFloat("Air Accel", &c.airAcceleration, 1.0f, 30.0f);
        ImGui::SliderFloat("Air Decel", &c.airDeceleration, 0.5f, 10.0f);
        ImGui::Separator();
        ImGui::SliderFloat("Jump Impulse", &c.jumpImpulse, 2.0f, 12.0f);
        ImGui::Separator();
        ImGui::SliderFloat("Stand Eye Height", &c.standingEyeHeight, 1.0f, 2.0f);
        ImGui::SliderFloat("Crouch Eye Height", &c.crouchingEyeHeight, 0.4f, 1.2f);
        ImGui::SliderFloat("Eye Lerp Speed", &c.eyeHeightLerpSpeed, 2.0f, 20.0f);
        ImGui::Separator();
        ImGui::SliderFloat("Lean Angle (deg)", &c.leanAngle, 0.0f, 25.0f);
        ImGui::SliderFloat("Lean Offset (m)", &c.leanOffset, 0.0f, 1.0f);
        ImGui::SliderFloat("Lean Speed", &c.leanSpeed, 2.0f, 20.0f);
        ImGui::Separator();
        ImGui::SliderFloat("Walk Bob Freq", &c.headBobFrequencyWalk, 2.0f, 16.0f);
        ImGui::SliderFloat("Sprint Bob Freq", &c.headBobFrequencySprint, 2.0f, 20.0f);
        ImGui::SliderFloat("Walk Bob Amp", &c.headBobAmplitudeWalk, 0.0f, 0.1f);
        ImGui::SliderFloat("Sprint Bob Amp", &c.headBobAmplitudeSprint, 0.0f, 0.1f);
        ImGui::SliderFloat("Crouch Bob Amp", &c.headBobAmplitudeCrouch, 0.0f, 0.1f);
        ImGui::Separator();
        ImGui::SliderFloat("Sprint FOV Boost", &c.sprintFOVBoost, 0.0f, 15.0f);
    });

    // --- Physics panel ---
    debugUI.addPanel("Physics", [&physics]() {
        ImGui::Text("Body Count: %u", physics.bodyCount());
        ImGui::Text("Step Count: %llu", physics.stepCount());
        ImGui::Text("Gravity: (0, -9.81, 0)");
    });

    // --- Input debug panel ---
    debugUI.addPanel("Input", [&input]() {
        ImGui::Text("UI Capturing: %s", input.isUICapturing() ? "Yes" : "No");
        ImGui::Text("Mouse Delta: (%.1f, %.1f)",
                     static_cast<double>(input.mouseDeltaX()),
                     static_cast<double>(input.mouseDeltaY()));
        ImGui::Separator();
        for (int i = 0; i < static_cast<int>(hitmarker::ActionId::COUNT); ++i) {
            auto id = static_cast<hitmarker::ActionId>(i);
            auto& state = input.action(id);
            ImGui::Text("%-15s  H:%d P:%d R:%d",
                         hitmarker::actionName(id),
                         state.held, state.pressed, state.released);
        }
    });

    // --- Entity panel ---
    debugUI.addPanel("Entities", [&reg]() {
        ImGui::Text("Total alive: %u", static_cast<uint32_t>(reg.alive()));
        ImGui::Separator();
        auto view = reg.view<hitmarker::NameComponent>();
        for (auto entity : view) {
            auto& name = view.get<hitmarker::NameComponent>(entity);
            ImGui::Text("[%u] %s", static_cast<uint32_t>(entity), name.name.c_str());
        }
    });
}

} // namespace game
