add_library(HitmarkerEngine STATIC
    src/core/engine.cpp
    src/core/time.cpp
    src/input/input_system.cpp
    src/input/input_map.cpp
    src/physics/jolt_init.cpp
    src/physics/physics_world.cpp
    src/physics/character_controller.cpp
    src/physics/debug_renderer.cpp
    src/rendering/renderer.cpp
    src/rendering/fps_camera.cpp
    src/rendering/debug_ui.cpp
    src/ecs/systems.cpp
    src/events/event_bus.cpp
    src/resource/resource_manager.cpp
)

target_include_directories(HitmarkerEngine PUBLIC include)

target_link_libraries(HitmarkerEngine PUBLIC
    raylib
    Jolt
    EnTT::EnTT
    rlImGui
    imgui
)

# Suppress macOS OpenGL deprecation warnings on raylib usage
if(APPLE)
    target_compile_options(HitmarkerEngine PRIVATE -Wno-deprecated-declarations)
endif()

set_project_warnings(HitmarkerEngine)
