cmake_minimum_required(VERSION 3.15)
project(Profiler)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(profiler
    src/main.cpp
    src/profiler.cpp
)

target_include_directories(profiler PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

set_target_properties(profiler PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)



