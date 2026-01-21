cmake_minimum_required(VERSION 3.20)
project(jungle_jobs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(jungle_jobs INTERFACE)
target_include_directories(jungle_jobs INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(spsc_ring_tests tests/spsc_ring_tests.cpp)
target_link_libraries(spsc_ring_tests PRIVATE jungle_jobs)
