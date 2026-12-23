cmake_minimum_required(VERSION 3.25)
project(orbitris CXX)

set(CMAKE_CXX_STANDARD 17)

file(GLOB_RECURSE SRCS *.cpp)

add_executable(${PROJECT_NAME}
  ${SRCS}
)

target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(${PROJECT_NAME} PRIVATE game_lib platform_raylib)
