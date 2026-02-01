#include "hitmarker/core/engine.h"
#include "hitmarker/physics/jolt_init.h"

#include <raylib.h>

namespace hitmarker {

Engine::~Engine() {
    if (initialized_) {
        shutdown();
    }
}

bool Engine::init(const EngineConfig& config) {
    // raylib window
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    InitWindow(config.windowWidth, config.windowHeight, config.windowTitle.c_str());
    if (config.targetFPS > 0) {
        SetTargetFPS(config.targetFPS);
    }

    // Jolt physics global init
    joltInit();

    // Subsystems
    input_.init();
    if (!physics_.init()) {
        return false;
    }
    debugUI_.init();

    initialized_ = true;
    return true;
}

void Engine::shutdown() {
    if (!initialized_) return;

    debugUI_.shutdown();
    physics_.shutdown();
    joltShutdown();
    CloseWindow();

    initialized_ = false;
}

bool Engine::shouldClose() const {
    return WindowShouldClose();
}

} // namespace hitmarker
