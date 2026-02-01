#include "hitmarker/physics/jolt_init.h"

#include <Jolt/Jolt.h>
#include <Jolt/RegisterTypes.h>
#include <Jolt/Core/Factory.h>

#include <cstdarg>
#include <cstdio>

// Jolt requires a trace function
static void joltTraceImpl(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    printf("\n");
}

#ifdef JPH_ENABLE_ASSERTS
static bool joltAssertFailed(const char* expression, const char* message, const char* file, unsigned int line) {
    printf("Jolt assert failed: %s:%u: (%s) %s\n", file, line, expression, message ? message : "");
    return true; // break into debugger
}
#endif

namespace hitmarker {

void joltInit() {
    JPH::Trace = joltTraceImpl;
    JPH_IF_ENABLE_ASSERTS(JPH::AssertFailed = joltAssertFailed;)

    JPH::Factory::sInstance = new JPH::Factory();
    JPH::RegisterTypes();
}

void joltShutdown() {
    JPH::UnregisterTypes();
    delete JPH::Factory::sInstance;
    JPH::Factory::sInstance = nullptr;
}

} // namespace hitmarker
