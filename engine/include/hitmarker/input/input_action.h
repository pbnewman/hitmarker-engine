#pragma once

#include <cstdint>

namespace hitmarker {

enum class ActionId : uint8_t {
    MoveForward,
    MoveBackward,
    MoveLeft,
    MoveRight,
    Sprint,
    Crouch,
    Jump,
    LeanLeft,
    LeanRight,
    ToggleDebugUI,
    ToggleCursor,
    COUNT
};

struct ActionState {
    bool held = false;      // Currently held down
    bool pressed = false;   // Just pressed this frame
    bool released = false;  // Just released this frame
};

// Human-readable names for debug UI
const char* actionName(ActionId id);

} // namespace hitmarker
