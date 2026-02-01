#pragma once

#include <functional>
#include <string>
#include <vector>

namespace hitmarker {

using DebugPanelFn = std::function<void()>;

struct DebugPanel {
    std::string name;
    DebugPanelFn drawFn;
    bool open = true;
};

class DebugUI {
public:
    void init();
    void shutdown();
    void beginFrame();
    void endFrame();

    void toggle() { visible_ = !visible_; }
    bool isVisible() const { return visible_; }
    void setVisible(bool v) { visible_ = v; }

    // Register a named panel with a draw callback
    void addPanel(const std::string& name, DebugPanelFn fn);
    void drawPanels();

    bool wantCaptureMouse() const;
    bool wantCaptureKeyboard() const;

private:
    bool visible_ = false;
    bool initialized_ = false;
    std::vector<DebugPanel> panels_;
};

} // namespace hitmarker
