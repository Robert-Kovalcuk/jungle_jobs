cmake_minimum_required(VERSION 3.28)
project(jungle_jobs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Static library (real compiled code lives here)
add_library(jungle_jobs STATIC
        src/Job.cpp
)

target_include_directories(jungle_jobs PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Tests executable
add_executable(spsc_ring_tests
        tests/spsc_ring_tests.cpp
)

target_link_libraries(spsc_ring_tests PRIVATE jungle_jobs)
