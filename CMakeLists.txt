cmake_minimum_required(VERSION 3.25)
project(esp32_games C CXX)

set(CMAKE_CXX_STANDARD 17)

# Setting parameters for raylib
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE) # don't build the supplied examples
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE) # or games

if (NOT MSVC)
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wno-multichar")
endif()

add_subdirectory(third_party/raylib)

add_subdirectory(lib/game_lib)
add_subdirectory(lib/platform)
add_subdirectory(lib/platform_raylib)
add_subdirectory(game/orbitris)
