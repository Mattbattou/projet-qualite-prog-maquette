cmake_minimum_required(VERSION 3.16)
project(projet_qualite_prog_maquette LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Ajouter ici les nouveaux fichiers .cpp au fur et à mesure
set(SOURCES
    src/main.cpp
)

add_executable(maquette ${SOURCES})
target_include_directories(maquette PRIVATE include)

if (MSVC)
    target_compile_options(maquette PRIVATE /W4)
else()
    target_compile_options(maquette PRIVATE -Wall -Wextra -Wpedantic)
endif()
