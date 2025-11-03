cmake_minimum_required(VERSION 3.15)
project(RayTracer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(ray_tracer
    src/main.cpp
    src/ray_tracer.cpp
)

target_include_directories(ray_tracer PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

set_target_properties(ray_tracer PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)



