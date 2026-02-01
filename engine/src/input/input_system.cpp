#include "hitmarker/input/input_system.h"
#include <imgui.h>
#include <raylib.h>

namespace hitmarker {

const char* actionName(ActionId id) {
    switch (id) {
        case ActionId::MoveForward:   return "MoveForward";
        case ActionId::MoveBackward:  return "MoveBackward";
        case ActionId::MoveLeft:      return "MoveLeft";
        case ActionId::MoveRight:     return "MoveRight";
        case ActionId::Sprint:        return "Sprint";
        case ActionId::Crouch:        return "Crouch";
        case ActionId::Jump:          return "Jump";
        case ActionId::LeanLeft:      return "LeanLeft";
        case ActionId::LeanRight:     return "LeanRight";
        case ActionId::ToggleDebugUI: return "ToggleDebugUI";
        case ActionId::ToggleCursor:  return "ToggleCursor";
        default:                      return "Unknown";
    }
}

void InputSystem::init() {
    map_.resetDefaults();
}

void InputSystem::poll() {
    // Check if ImGui wants input
    ImGuiIO& io = ImGui::GetIO();
    uiCapturing_ = io.WantCaptureMouse || io.WantCaptureKeyboard;

    // Mouse deltas are always read (even when UI is capturing, for look updates when UI is closed)
    Vector2 md = GetMouseDelta();
    mouseDx_ = md.x;
    mouseDy_ = md.y;

    // Update action states
    for (int i = 0; i < static_cast<int>(ActionId::COUNT); ++i) {
        auto actionId = static_cast<ActionId>(i);
        ActionState& state = states_[static_cast<size_t>(i)];

        // Always allow ToggleDebugUI and ToggleCursor even when UI is capturing
        bool isUIAction = (actionId == ActionId::ToggleDebugUI || actionId == ActionId::ToggleCursor);

        if (uiCapturing_ && !isUIAction) {
            state.held = false;
            state.pressed = false;
            state.released = false;
            continue;
        }

        const auto& keys = map_.keysFor(actionId);
        bool anyHeld = false;
        bool anyPressed = false;
        bool anyReleased = false;

        for (int key : keys) {
            if (IsKeyDown(key)) anyHeld = true;
            if (IsKeyPressed(key)) anyPressed = true;
            if (IsKeyReleased(key)) anyReleased = true;
        }

        state.held = anyHeld;
        state.pressed = anyPressed;
        state.released = anyReleased;
    }
}

const ActionState& InputSystem::action(ActionId id) const {
    return states_[static_cast<size_t>(id)];
}

bool InputSystem::held(ActionId id) const {
    return states_[static_cast<size_t>(id)].held;
}

bool InputSystem::pressed(ActionId id) const {
    return states_[static_cast<size_t>(id)].pressed;
}

bool InputSystem::released(ActionId id) const {
    return states_[static_cast<size_t>(id)].released;
}

} // namespace hitmarker
