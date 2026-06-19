cmake_minimum_required(VERSION 3.20)
project(ShortestLatencySystem VERSION 1.0 LANGUAGES CXX)

# Use C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Compiler warnings
add_compile_options(-Wall -Wextra -O2)

# All source files (exclude main.cpp)
set(LIB_SOURCES
    src/Node.cpp
    src/Edge.cpp
    src/Client.cpp
    src/Server.cpp
    src/Graph.cpp
    src/LoadBalancer.cpp
    src/NetworkManager.cpp
)

# Core library (shared between simulation and tests)
add_library(sls_core ${LIB_SOURCES})
target_include_directories(sls_core PUBLIC include)

# Main simulation executable
add_executable(simulation simulation/main.cpp)
target_link_libraries(simulation PRIVATE sls_core)