cmake_minimum_required(VERSION 3.16)
project(projet_qualite_prog_maquette LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Ajouter ici les fichiers .cpp des classes (tout sauf main.cpp)
set(LIB_SOURCES
    src/Heures.cpp
    src/ECUE.cpp
    src/UE.cpp
    src/UESimple.cpp
    src/UEComposee.cpp
    src/UEChoix.cpp
    src/Semestre.cpp
    src/Maquette.cpp
    src/Afficheur.cpp
    src/AfficheurTexte.cpp
    src/AfficheurHTML.cpp
)

# Ajouter ici les fichiers *Test.cpp
set(TEST_SOURCES
    tests/exempleTest.cpp
    tests/HeuresTest.cpp
    tests/ECUETest.cpp
    tests/UETest.cpp
    tests/UESimpleTest.cpp
    tests/UEComposeeTest.cpp
    tests/UEChoixTest.cpp
    tests/SemestreTest.cpp
    tests/MaquetteTest.cpp
    tests/AfficheurTexteTest.cpp
    tests/AfficheurHTMLTest.cpp
)

# --- Exécutable principal ---
add_executable(maquette src/main.cpp ${LIB_SOURCES})
target_include_directories(maquette PRIVATE include)

# --- Exécutable de tests (Doctest) ---
enable_testing()
add_executable(tests_maquette tests/testmain.cpp ${TEST_SOURCES} ${LIB_SOURCES})
target_include_directories(tests_maquette PRIVATE include)
target_include_directories(tests_maquette SYSTEM PRIVATE tests/external)

add_test(NAME tests_unitaires COMMAND tests_maquette)

# --- Avertissements stricts (cours Qualité de programmation) ---
if (MSVC)
    target_compile_options(maquette PRIVATE /W4)
    target_compile_options(tests_maquette PRIVATE /W4)
else()
    target_compile_options(maquette PRIVATE -Wall -Wextra -Weffc++ -pedantic)
    target_compile_options(tests_maquette PRIVATE -Wall -Wextra -Weffc++ -pedantic)
endif()
