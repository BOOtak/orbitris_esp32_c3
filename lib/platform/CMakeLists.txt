cmake_minimum_required(VERSION 3.25)
project(platform C CXX)

set(CMAKE_CXX_STANDARD 17)

add_library(platform INTERFACE)

target_include_directories(${PROJECT_NAME} INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)
