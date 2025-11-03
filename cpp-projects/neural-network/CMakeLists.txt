cmake_minimum_required(VERSION 3.15)
project(NeuralNetwork)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Eigen3 QUIET)

if(EIGEN3_FOUND)
    message(STATUS "Found Eigen3")
    include_directories(${EIGEN3_INCLUDE_DIR})
else()
    message(WARNING "Eigen3 not found. Install with: git clone https://gitlab.com/libeigen/eigen.git")
endif()

add_executable(neural_network
    src/main.cpp
    src/neural_network.cpp
    src/layer.cpp
)

target_include_directories(neural_network PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

set_target_properties(neural_network PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)



