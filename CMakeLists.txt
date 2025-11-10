# Versión mínima de CMake
cmake_minimum_required(VERSION 3.15)

# Nombre del proyecto y lenguaje
project(MandelbrotProject VERSION 1.0 LANGUAGES CXX)

# Establecer estándar de C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Buscar la biblioteca SFML y sus componentes necesarios
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# Buscar todos los archivos fuente en src/
file(GLOB SOURCES "src/*.cpp")

# Crear el ejecutable
add_executable(mandelbrot ${SOURCES})

# 2. Enlazar nuestro ejecutable con las bibliotecas de SFML
target_link_libraries(mandelbrot PRIVATE sfml-graphics sfml-window sfml-system)

# Buena práctica: Añadir los directorios de inclusión al target
target_include_directories(mandelbrot PRIVATE src include)
