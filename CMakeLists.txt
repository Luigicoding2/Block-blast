cmake_minimum_required(VERSION 3.11)
project(GeometryDashClone)

set(CMAKE_C_STANDARD 99)

include(FetchContent)
FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/5.0.tar.gz
)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES    OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(raylib)

add_executable(GeometryDashClone src/main.c)

target_link_libraries(GeometryDashClone PRIVATE raylib)
if (WIN32)
    target_link_libraries(GeometryDashClone PRIVATE winmm)
endif()
