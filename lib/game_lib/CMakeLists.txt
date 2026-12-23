cmake_minimum_required(VERSION 3.25)
project(game_lib C CXX)

set(CMAKE_CXX_STANDARD 17)

add_library(${PROJECT_NAME} STATIC
  src/button.cpp
  src/button_grid_manager.cpp
  src/draw_mask.cpp
  src/draw.cpp
  src/game_utils.cpp
  src/game.cpp
  src/screen.cpp
  src/table_math.cpp
  src/transition.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
  ${CMAKE_CURRENT_SOURCE_DIR}/include/game_lib
)

target_include_directories(${PROJECT_NAME} PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(${PROJECT_NAME} platform)
