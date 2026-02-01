cmake_minimum_required(VERSION 3.20)
project(Hitmarker VERSION 0.1.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for IDE support
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# After initial build, set this ON to skip re-downloading deps
option(FETCHCONTENT_UPDATES_DISCONNECTED "Skip FetchContent updates after initial download" OFF)

include(cmake/CompilerWarnings.cmake)
include(cmake/Dependencies.cmake)

add_subdirectory(engine)
add_subdirectory(game)
