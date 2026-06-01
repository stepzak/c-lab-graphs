cmake_minimum_required(VERSION 3.30)
set(CMAKE_C_STANDARD_REQUIRED ON)
project(c_lab_graph C)

set(CMAKE_C_STANDARD 23)
add_subdirectory(external/indexmap)
add_subdirectory(external/c_cli_lib)

add_executable(c_lab_graph src/main.c
        include/graph.h
        src/graph.c)

target_link_libraries(c_lab_graph PRIVATE indexmap)
target_link_libraries(c_lab_graph PRIVATE c_cli_lib)