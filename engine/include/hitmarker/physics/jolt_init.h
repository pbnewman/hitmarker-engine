#pragma once

namespace hitmarker {

// Call once at startup before creating any Jolt objects
void joltInit();

// Call once at shutdown
void joltShutdown();

} // namespace hitmarker
