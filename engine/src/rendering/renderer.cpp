#include "hitmarker/rendering/renderer.h"

namespace hitmarker {

void Renderer::beginFrame() {
    BeginDrawing();
    ClearBackground(clearColor_);
}

void Renderer::endFrame() {
    EndDrawing();
}

void Renderer::begin3D(const Camera3D& camera) {
    BeginMode3D(camera);
}

void Renderer::end3D() {
    EndMode3D();
}

} // namespace hitmarker
