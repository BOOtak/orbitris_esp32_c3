cmake_minimum_required(VERSION 3.25)
project(platform_raylib CXX)

set(CMAKE_CXX_STANDARD 17)

add_library(${PROJECT_NAME} STATIC
  src/input_raylib.cpp
  src/lcd_raylib.cpp
  src/main.cpp
  src/persist_raylib.cpp
  src/trace_printf.cpp
)

target_link_libraries(${PROJECT_NAME} platform raylib)
