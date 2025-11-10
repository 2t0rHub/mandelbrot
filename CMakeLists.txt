# Minimum CMAKE version
cmake_minimum_required(VERSION 3.15)

# Project Name and Language
project(MandelbrotProject VERSION 1.0 LANGUAGES CXX)

# Establecer estándar de C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Look for SFML  and its necessary components
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
# Look for OpenMP
find_package(OpenMP REQUIRED)

# Create the executable
add_executable(mandelbrot 
src/main.cpp
src/engine.cpp)

# 2. Link the executable to the SFML libraries
target_link_libraries(mandelbrot PRIVATE 
    sfml-graphics 
    sfml-window 
    sfml-system
    OpenMP::OpenMP_CXX)

# Add inclusion directories to the Target
target_include_directories(mandelbrot PRIVATE src include)
