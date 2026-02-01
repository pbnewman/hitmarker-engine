# Hitmarker Engine — First Prototype Plan

## Tech Stack
- **C++17**, **CMake** build system
- **Raylib** — rendering, windowing, input polling, audio (future)
- **Jolt Physics** — collision, gravity, character controller
- **EnTT** — entity component system
- **Dear ImGui** (via rlImGui bridge) — debug UI and real-time parameter tuning

## Project Structure

```
fps/
├── CMakeLists.txt                      # Root: project config, includes Dependencies.cmake
├── cmake/
│   ├── Dependencies.cmake              # All FetchContent declarations (raylib, Jolt, EnTT, ImGui, rlImGui)
│   └── CompilerWarnings.cmake
├── engine/                             # REUSABLE ENGINE (static lib: HitmarkerEngine)
│   ├── CMakeLists.txt
│   ├── include/hitmarker/
│   │   ├── core/
│   │   │   ├── engine.h                # Engine class — game loop, system orchestration
│   │   │   ├── time.h                  # TimeState (fixedDt, accumulator, alpha, frameDt)
│   │   │   └── types.h                 # Common aliases, Jolt↔raylib conversion helpers
│   │   ├── input/
│   │   │   ├── input_system.h          # Polls raylib, resolves action states
│   │   │   ├── input_action.h          # ActionId enum, ActionState struct
│   │   │   └── input_map.h            # Data-driven key→action bindings
│   │   ├── physics/
│   │   │   ├── physics_world.h         # Owns Jolt PhysicsSystem, temp allocator, job system
│   │   │   ├── jolt_init.h             # One-time Jolt factory/type registration
│   │   │   ├── collision_layers.h      # ObjectLayer / BroadPhaseLayer definitions
│   │   │   ├── character_controller.h  # Wraps Jolt CharacterVirtual
│   │   │   └── debug_renderer.h        # Jolt debug lines → raylib DrawLine3D
│   │   ├── rendering/
│   │   │   ├── renderer.h              # Wraps BeginDrawing/BeginMode3D/EndMode3D
│   │   │   ├── fps_camera.h            # Mouse look, FOV, head bob, lean tilt, interpolation
│   │   │   └── debug_ui.h             # rlImGui setup, ImGui panel management
│   │   ├── ecs/
│   │   │   ├── components.h            # All component structs
│   │   │   └── systems.h              # Engine-level system declarations
│   │   ├── events/
│   │   │   └── event_bus.h            # Wraps entt::dispatcher for pub/sub
│   │   └── resource/
│   │       └── resource_manager.h      # Load/cache models and textures
│   └── src/                            # Corresponding .cpp files mirror the include layout
├── game/                               # GAME-SPECIFIC CODE (executable: HitmarkerGame)
│   ├── CMakeLists.txt
│   └── src/
│       ├── main.cpp                    # Entry point
│       ├── game_app.h/cpp              # Game-specific setup, level loading
│       ├── player/
│       │   ├── player_spawn.h/cpp      # Creates player entity with all components
│       │   ├── movement_system.h/cpp   # Core movement state machine
│       │   └── movement_config.h       # All tunable movement parameters
│       └── level/
│           └── test_level.h/cpp        # Procedurally built test arena
├── .gitignore
└── PLAN.md
```

**Key boundary**: `engine/` is project-agnostic and reusable. `game/` is specific to this prototype. Future FPS projects link against the same engine library with their own `game/` directory.

## Architecture

### Game Loop (Fixed Timestep + Interpolation)

Physics runs at a fixed 120Hz. Rendering runs as fast as possible and interpolates between physics states for smooth visuals.

```
1. Poll input (every frame)
2. player_input_system — translate keys → PlayerInputComponent wish direction
3. Fixed timestep loop (while accumulator >= fixedDt):
   a. Save previous transforms (for interpolation)
   b. player_movement_system — state machine, acceleration, set CharacterVirtual velocity
   c. Jolt PhysicsSystem::Update (rigid bodies)
   d. CharacterVirtual::ExtendedUpdate (player collision/movement)
   e. physics_sync_system — copy Jolt positions → TransformComponent
4. Compute interpolation alpha
5. player_camera_system — update camera from interpolated position + player state
6. Render 3D scene
7. Render ImGui debug UI
```

### ECS Components

| Component | Purpose |
|---|---|
| `TransformComponent` | Position, rotation, scale + previous values for interpolation |
| `VelocityComponent` | Linear/angular velocity |
| `CharacterControllerComponent` | Owns Jolt CharacterVirtual + standing/crouching shapes |
| `PlayerTag` | Tag to identify the player entity |
| `PlayerStateComponent` | Move state (Walking/Sprinting/Crouching), grounded, lean amount |
| `PlayerInputComponent` | Wish direction, sprint/crouch/jump/lean requests |
| `FPSCameraComponent` | Yaw, pitch, FOV, head bob phase, lean tilt |
| `ColliderComponent` | Jolt BodyID for static/dynamic world objects |
| `ModelComponent` | Raylib Model + tint (for future model rendering) |
| `NameComponent` | Debug name string |

### Player Movement State Machine

Tactical/realistic movement with acceleration/deceleration curves:

- **Walk** (default) — 3.8 m/s
- **Sprint** (hold Shift, forward only, grounded) — 6.0 m/s, slight FOV boost
- **Crouch** (toggle/hold Ctrl, grounded) — 2.0 m/s, capsule shape swap, eye height transition
- **Jump** (Space, grounded only) — upward impulse, realistic arc
- **Lean** (Q/E) — camera roll + lateral offset, smooth transitions
- Air control is intentionally limited (reduced acceleration)

All parameters exposed as `MovementConfig` struct editable via ImGui sliders in real-time.

### Jolt CharacterVirtual

Using `CharacterVirtual` (not `Character` or custom kinematic) because:
- Game code has full control over velocity (not pushed by physics objects)
- `ExtendedUpdate` handles stair stepping, slope sliding, floor sticking out of the box
- `SetShape()` enables crouch/stand capsule swapping
- `InnerBodyShape` allows physics objects to detect the player
- Battle-tested (used in Horizon Forbidden West)

### Input System

Action-based (not hardcoded keys). Actions like `MoveForward`, `Sprint`, `Crouch`, `Jump`, `LeanLeft`, `LeanRight` mapped to keys via `InputMap`. Respects `ImGui::GetIO().WantCaptureMouse/Keyboard` to avoid input conflicts with debug UI.

### Event Bus

Wraps `entt::dispatcher` for decoupled communication. Events: `PlayerLandedEvent`, `PlayerJumpedEvent`, `PlayerSprintStarted/Stopped`, `PlayerCrouched`, `PlayerStoodUp`. Provides hooks for future audio, animation, and UI systems.

## Implementation Phases

### Phase 1: Skeleton + Window ✅ (code written, build not yet verified)
- Created directory structure and all CMakeLists.txt files
- `cmake/Dependencies.cmake` with FetchContent for all 5 libraries
- Minimal `main.cpp` — raylib window with FPS counter
- `.gitignore`
- **Status**: All source files written. CMake configures successfully and downloads all dependencies. Build fails on macOS due to Apple Clang 17 missing traditional C++ standard library headers (`<utility>` not found in modular headers layout). This is a macOS CommandLineTools/Xcode 17 environment issue — should build fine on Windows/Linux or with a properly configured macOS toolchain.

### Phase 2: ImGui Integration ✅ (code written)
- rlImGui wired up: `rlImGuiSetup`, `rlImGuiBegin/End`, `rlImGuiShutdown`
- F1 toggle for debug UI visibility
- Debug panel management system with named panels
- **Verify**: ImGui renders over raylib scene, F1 toggles it

### Phase 3: Jolt Physics World ✅ (code written)
- `jolt_init.cpp` — factory/type registration
- `PhysicsWorld` class — TempAllocator (10MB), JobSystemThreadPool, PhysicsSystem
- Collision layers: NON_MOVING, MOVING, PLAYER
- Helper methods: `createStaticFloor()`, `createStaticBox()`
- Step physics in game loop
- **Verify**: no crashes, physics initializes and steps

### Phase 4: Rendering Foundation ✅ (code written)
- `Renderer` class wrapping BeginDrawing/BeginMode3D/EndMode3D
- Test level rendered with `DrawPlane`, `DrawCubeV`, `DrawCubeWiresV`, `DrawGrid`
- Crosshair overlay
- **Verify**: see the test arena from a fixed camera

### Phase 5: Input System ✅ (code written)
- `InputMap` with default WASD/Shift/Ctrl/Space/Q/E bindings
- `InputSystem::poll()` — reads raylib key/mouse state, resolves action states
- ImGui panel showing live action states
- Respects `ImGui::GetIO().WantCaptureMouse/Keyboard`
- **Verify**: debug panel updates as keys are pressed

### Phase 6: ECS + Player Entity ✅ (code written)
- `entt::registry` in Engine
- All component structs defined in `components.h`
- `player_spawn.cpp` — creates player entity with all components
- Level entities with `TransformComponent` + `ColliderComponent`
- Entity debug panel
- **Verify**: entity count in debug UI, player entity exists

### Phase 7: Character Controller + Basic Movement ✅ (code written)
- `CharacterController` wrapper: standing/crouching capsule shapes, ExtendedUpdate settings
- `player_input_system` — translate actions → wish direction relative to camera yaw
- `player_movement_system` — acceleration/deceleration model, gravity, grounding
- `physics_sync_system` — copy CharacterVirtual position → TransformComponent
- **Verify**: WASD moves player, gravity works, collides with walls/boxes

### Phase 8: FPS Camera ✅ (code written)
- Mouse look (yaw/pitch), `DisableCursor()`
- Camera at interpolated player position + eye height
- Wish direction computed relative to camera yaw
- Fixed-timestep interpolation for smooth rendering
- **Verify**: full first-person view, smooth mouse look, movement relative to look direction

### Phase 9: Full Movement State Machine ✅ (code written)
- Sprint: increased speed, FOV boost
- Crouch: capsule shape swap, reduced speed, eye height transition, clearance check before standing
- Jump: impulse when grounded, realistic arc
- Lean: camera roll + lateral offset, smooth transitions
- Events fired through EventBus
- **Verify**: all states work, transitions feel smooth

### Phase 10: Debug Tuning Panels ✅ (code written)
- Player state panel: state, grounded, speed, position, lean, camera angles
- Movement tuning panel: `ImGui::SliderFloat` for every `MovementConfig` field
- Physics panel: body count, step count
- Performance panel: FPS, frame time, physics tick rate, alpha
- Input panel: live action states, mouse delta, UI capture status
- Entity panel: lists all named entities
- **Verify**: tweak parameters in real-time, immediately feel the difference

### Phase 11: Complete Test Level ✅ (code written)
- Staircase (8 steps, various heights for stair-stepping validation)
- Walkable ramp (~30 degrees, green) — 20-step approximation
- Steep ramp (~55 degrees, red) — should reject player
- Low ceiling section (1.2m, requires crouch to pass)
- Raised platform with stairs
- Scattered boxes at 0.5m, 1.0m, 1.5m heights
- Cover-like obstacles
- Arena walls (perimeter)
- Color-coded by type (green=walkable, red=steep, blue=platform, yellow=crouch)
- **Verify**: full arena navigation, all movement edge cases testable

### Phase 12: Polish ✅ (code written)
- Head bob (sinusoidal, proportional to speed, varies by movement state)
- Landing camera punch (brief dip on landing, proportional recovery)
- FOV boost when sprinting (smooth lerp)
- Lean camera tilt and offset (smooth transitions)
- Eye height smooth transition for crouch/stand
- **Verify**: movement feels polished, no jitter/stuck states

## Build Instructions

### Prerequisites
- C++17 compiler (GCC 9+, Clang 12+, MSVC 2019+)
- CMake 3.20+
- Git (for FetchContent dependency downloads)

### Build
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build -j$(nproc)    # Linux
cmake --build build -j%NUMBER_OF_PROCESSORS%  # Windows
```

### Run
```bash
./build/game/HitmarkerGame        # Linux/macOS
.\build\game\Debug\HitmarkerGame.exe  # Windows
```

### Controls
| Key | Action |
|-----|--------|
| WASD | Move |
| Mouse | Look |
| Shift | Sprint |
| Ctrl | Crouch |
| Space | Jump |
| Q/E | Lean left/right |
| F1 | Toggle debug UI |
| F2 | Toggle cursor lock |

## Known Build Issue: macOS Apple Clang 17

Apple Clang 17 (Xcode 17 / CommandLineTools) uses a modular C++ standard library header layout where traditional headers like `<utility>` are split into sub-headers under `__utility/`. This causes Jolt Physics' precompiled header compilation to fail with:

```
fatal error: 'utility' file not found
```

**Workarounds**:
1. Build on Windows or Linux (recommended for now)
2. Install an older Xcode/CommandLineTools version
3. Use Homebrew's LLVM: `brew install llvm` and set `CMAKE_CXX_COMPILER` to `/opt/homebrew/opt/llvm/bin/clang++`
4. Disable Jolt's precompiled headers (add `set(CMAKE_DISABLE_PRECOMPILE_HEADERS ON)` before Jolt)

## Explicitly Deferred (Out of Scope)

| Feature | Architecture Hook for Later |
|---|---|
| Weapons/guns | New components + systems; ADS extends movement state machine |
| Audio | raylib built-in audio + `AudioComponent` triggered by events |
| Networked multiplayer | Fixed timestep + interpolation is already netcode-friendly |
| Model loading | `ResourceManager` is sketched; add .obj/.glb loading later |
| Config file persistence | `InputMap` and `MovementConfig` designed for serialization |
| Gamepad support | `InputSystem` abstracts input source; add gamepad polling |
| Level editor | ImGui provides UI framework; add gizmos and entity spawning |
| Interactable environment | `InteractableComponent` + raycast from camera center |
| Save/load | EnTT snapshots + Jolt SaveState/RestoreState |
| Unit tests | Systems are free functions on registry — inherently testable |

## Dependency Versions

| Library | Version | Source |
|---------|---------|--------|
| raylib | 5.5 | https://github.com/raysan5/raylib |
| Jolt Physics | v5.2.0 | https://github.com/jrouwe/JoltPhysics |
| EnTT | v3.14.0 | https://github.com/skypjack/entt |
| Dear ImGui | v1.91.8 | https://github.com/ocornut/imgui |
| rlImGui | main | https://github.com/raylib-extras/rlImGui |
