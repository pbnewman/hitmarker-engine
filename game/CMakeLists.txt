add_executable(HitmarkerGame
    src/main.cpp
    src/game_app.cpp
    src/player/player_spawn.cpp
    src/player/movement_system.cpp
    src/level/test_level.cpp
)

target_include_directories(HitmarkerGame PRIVATE src)
target_link_libraries(HitmarkerGame PRIVATE HitmarkerEngine)

# Suppress macOS OpenGL deprecation warnings
if(APPLE)
    target_compile_options(HitmarkerGame PRIVATE -Wno-deprecated-declarations)
endif()

set_project_warnings(HitmarkerGame)
