#pragma once

namespace hitmarker {

struct TimeState {
    float fixedDt = 1.0f / 120.0f;  // 120 Hz physics
    float accumulator = 0.0f;
    float alpha = 0.0f;              // Interpolation factor [0,1]
    float frameDt = 0.0f;            // Time since last frame
    float totalTime = 0.0f;
    unsigned long long tickCount = 0;

    // Call at the start of each frame
    void beginFrame(float dt);

    // Returns true while there's a fixed step to consume
    bool shouldStep();

    // Call after all fixed steps to compute interpolation alpha
    void computeAlpha();
};

} // namespace hitmarker
