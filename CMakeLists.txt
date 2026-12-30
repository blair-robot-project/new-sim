# Robotrix Simulation
cmake_minimum_required(VERSION 3.21)
project(Robotrix LANGUAGES CXX C)
set(CMAKE_BUILD_TYPE Release)

# With C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Options
option(LINK "Build the NetworkTables link" ON)
option(SERVER "Build the simulation server" ON)
option(AVX "Use AVX to accelerate the simulation" ON)

# Build Dependencies
add_subdirectory(dependencies)

# Include Shared Headers
include_directories(include)

# Build Robotrix Link
add_subdirectory(link)

# Build Robotrix Server
add_subdirectory(server)
