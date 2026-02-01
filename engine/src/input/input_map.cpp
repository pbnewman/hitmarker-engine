#include "hitmarker/input/input_map.h"

#include <algorithm>

namespace hitmarker {

InputMap::InputMap() {
    resetDefaults();
}

void InputMap::bind(ActionId action, int key) {
    auto& keys = bindings_[static_cast<size_t>(action)];
    if (std::find(keys.begin(), keys.end(), key) == keys.end()) {
        keys.push_back(key);
    }
}

void InputMap::unbind(ActionId action, int key) {
    auto& keys = bindings_[static_cast<size_t>(action)];
    keys.erase(std::remove(keys.begin(), keys.end(), key), keys.end());
}

const std::vector<int>& InputMap::keysFor(ActionId action) const {
    return bindings_[static_cast<size_t>(action)];
}

void InputMap::resetDefaults() {
    for (auto& keys : bindings_) {
        keys.clear();
    }

    bind(ActionId::MoveForward,   KEY_W);
    bind(ActionId::MoveBackward,  KEY_S);
    bind(ActionId::MoveLeft,      KEY_A);
    bind(ActionId::MoveRight,     KEY_D);
    bind(ActionId::Sprint,        KEY_LEFT_SHIFT);
    bind(ActionId::Crouch,        KEY_LEFT_CONTROL);
    bind(ActionId::Jump,          KEY_SPACE);
    bind(ActionId::LeanLeft,      KEY_Q);
    bind(ActionId::LeanRight,     KEY_E);
    bind(ActionId::ToggleDebugUI, KEY_F1);
    bind(ActionId::ToggleCursor,  KEY_F2);
}

} // namespace hitmarker
