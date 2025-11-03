cmake_minimum_required(VERSION 3.15)
project(VectorDB)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(vector_db
    src/main.cpp
    src/vector_database.cpp
)

target_include_directories(vector_db PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

set_target_properties(vector_db PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)



