#pragma once

#include "hitmarker/input/input_action.h"
#include <raylib.h>
#include <vector>
#include <array>

namespace hitmarker {

struct KeyBinding {
    ActionId action;
    int key;  // raylib KeyboardKey
};

class InputMap {
public:
    InputMap();

    void bind(ActionId action, int key);
    void unbind(ActionId action, int key);

    // Get all keys bound to an action
    const std::vector<int>& keysFor(ActionId action) const;

    // Reset to default WASD bindings
    void resetDefaults();

private:
    std::array<std::vector<int>, static_cast<size_t>(ActionId::COUNT)> bindings_;
};

} // namespace hitmarker
