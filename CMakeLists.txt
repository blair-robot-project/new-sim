# Robotrix Simulation
cmake_minimum_required(VERSION 3.21)
project(Robotrix LANGUAGES CXX C)
set(CMAKE_BUILD_TYPE Release)

# Build Dependencies
add_subdirectory(dependencies)

# Include Shared Headers
include_directories(include)

# Build Robotrix Link
add_subdirectory(link)

# Build Robotrix Server
add_subdirectory(server)
