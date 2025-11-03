cmake_minimum_required(VERSION 3.15)
project(ProtocolStack)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(protocol_stack
    src/main.cpp
    src/protocol_stack.cpp
)

target_include_directories(protocol_stack PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

set_target_properties(protocol_stack PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)



