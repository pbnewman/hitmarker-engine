#pragma once

#include "hitmarker/input/input_action.h"
#include "hitmarker/input/input_map.h"
#include <array>

namespace hitmarker {

class InputSystem {
public:
    void init();

    // Call once per frame before any game logic
    void poll();

    // Query action state
    const ActionState& action(ActionId id) const;
    bool held(ActionId id) const;
    bool pressed(ActionId id) const;
    bool released(ActionId id) const;

    // Mouse
    float mouseDeltaX() const { return mouseDx_; }
    float mouseDeltaY() const { return mouseDy_; }

    InputMap& map() { return map_; }
    const InputMap& map() const { return map_; }

    // When true, game input is suppressed (ImGui wants input)
    bool isUICapturing() const { return uiCapturing_; }

private:
    InputMap map_;
    std::array<ActionState, static_cast<size_t>(ActionId::COUNT)> states_{};
    float mouseDx_ = 0.0f;
    float mouseDy_ = 0.0f;
    bool uiCapturing_ = false;
};

} // namespace hitmarker
