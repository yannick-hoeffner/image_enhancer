cmake_minimum_required(VERSION 3.10)

add_subdirectory(catch)

add_library(stb INTERFACE)
target_include_directories(stb INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/stb)
