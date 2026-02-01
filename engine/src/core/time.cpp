#include "hitmarker/core/time.h"

#include <algorithm>

namespace hitmarker {

void TimeState::beginFrame(float dt) {
    // Clamp dt to avoid spiral of death
    frameDt = std::min(dt, 0.1f);
    totalTime += frameDt;
    accumulator += frameDt;
}

bool TimeState::shouldStep() {
    if (accumulator >= fixedDt) {
        accumulator -= fixedDt;
        tickCount++;
        return true;
    }
    return false;
}

void TimeState::computeAlpha() {
    alpha = accumulator / fixedDt;
}

} // namespace hitmarker
