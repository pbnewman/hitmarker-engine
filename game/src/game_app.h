#pragma once

#include <hitmarker/core/engine.h>
#include <hitmarker/rendering/fps_camera.h>
#include "player/movement_config.h"

namespace game {

class GameApp {
public:
    bool init();
    void run();
    void shutdown();

private:
    void setupDebugPanels();

    hitmarker::Engine engine_;
    hitmarker::FPSCamera fpsCamera_;
    MovementConfig movementConfig_;
    bool cursorLocked_ = true;
};

} // namespace game
