cmake_minimum_required(VERSION 4.1)
project(jungle_jobs)

set(CMAKE_CXX_STANDARD 20)

add_library(jungle_jobs STATIC library.cpp
        include/jungle_jobs/spsc_ring.h)