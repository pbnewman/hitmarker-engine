#pragma once

#include "hitmarker/core/time.h"
#include "hitmarker/input/input_system.h"
#include "hitmarker/physics/physics_world.h"
#include "hitmarker/rendering/renderer.h"
#include "hitmarker/rendering/debug_ui.h"
#include "hitmarker/events/event_bus.h"

#include <entt/entt.hpp>
#include <string>

namespace hitmarker {

struct EngineConfig {
    int windowWidth = 1920;
    int windowHeight = 1080;
    std::string windowTitle = "Hitmarker Engine";
    bool startFullscreen = false;
    int targetFPS = 0; // 0 = unlimited
};

class Engine {
public:
    Engine() = default;
    ~Engine();

    // Non-copyable
    Engine(const Engine&) = delete;
    Engine& operator=(const Engine&) = delete;

    bool init(const EngineConfig& config);
    void shutdown();

    // Accessors
    entt::registry& registry() { return registry_; }
    TimeState& time() { return time_; }
    InputSystem& input() { return input_; }
    PhysicsWorld& physics() { return physics_; }
    Renderer& renderer() { return renderer_; }
    DebugUI& debugUI() { return debugUI_; }
    EventBus& events() { return events_; }

    bool shouldClose() const;
    float frameAlpha() const { return time_.alpha; }

private:
    entt::registry registry_;
    TimeState time_;
    InputSystem input_;
    PhysicsWorld physics_;
    Renderer renderer_;
    DebugUI debugUI_;
    EventBus events_;
    bool initialized_ = false;
};

} // namespace hitmarker
