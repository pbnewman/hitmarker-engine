#include "hitmarker/rendering/debug_ui.h"

#include <imgui.h>
#include <rlImGui.h>

namespace hitmarker {

void DebugUI::init() {
    rlImGuiSetup(true);
    initialized_ = true;
}

void DebugUI::shutdown() {
    if (!initialized_) return;
    rlImGuiShutdown();
    initialized_ = false;
}

void DebugUI::beginFrame() {
    if (!visible_ || !initialized_) return;
    rlImGuiBegin();
}

void DebugUI::endFrame() {
    if (!visible_ || !initialized_) return;
    rlImGuiEnd();
}

void DebugUI::addPanel(const std::string& name, DebugPanelFn fn) {
    panels_.push_back({ name, std::move(fn), true });
}

void DebugUI::drawPanels() {
    if (!visible_ || !initialized_) return;

    // Main menu bar with panel toggles
    if (ImGui::BeginMainMenuBar()) {
        if (ImGui::BeginMenu("Panels")) {
            for (auto& panel : panels_) {
                ImGui::MenuItem(panel.name.c_str(), nullptr, &panel.open);
            }
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }

    // Draw each open panel
    for (auto& panel : panels_) {
        if (panel.open) {
            if (ImGui::Begin(panel.name.c_str(), &panel.open)) {
                panel.drawFn();
            }
            ImGui::End();
        }
    }
}

bool DebugUI::wantCaptureMouse() const {
    if (!visible_ || !initialized_) return false;
    return ImGui::GetIO().WantCaptureMouse;
}

bool DebugUI::wantCaptureKeyboard() const {
    if (!visible_ || !initialized_) return false;
    return ImGui::GetIO().WantCaptureKeyboard;
}

} // namespace hitmarker
