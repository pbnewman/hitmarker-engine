#pragma once

#include <raylib.h>

namespace hitmarker {

class Renderer {
public:
    void beginFrame();
    void endFrame();

    void begin3D(const Camera3D& camera);
    void end3D();

    void setClearColor(Color color) { clearColor_ = color; }
    Color clearColor() const { return clearColor_; }

private:
    Color clearColor_ = { 20, 20, 30, 255 };
};

} // namespace hitmarker
