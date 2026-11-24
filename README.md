# Projet Qualité de programmation — Gestion de la maquette d'une formation

Application C++ en mode texte permettant de gérer la maquette de formation d'une année universitaire (deux semestres, UE simples, UE composées d'ECUE, UE à choix).

## Structure du projet

```text
├── include/            # Fichiers d'en-tête (.h)
├── src/                # Implémentations (.cpp) et main.cpp
├── tests/              # Tests unitaires Doctest (*Test.cpp)
│   ├── external/       # doctest.h
│   └── testmain.cpp    # Point d'entrée Doctest
├── data/               # Exemples de maquettes (.txt) et exports (.html)
├── docs/               # Planning et documentation (planning.md)
├── .github/workflows/  # CI GitHub Actions (compilation + tests sur PR)
└── CMakeLists.txt      # Configuration de compilation CMake
```

### Conventions du projet

- **1 classe = 1 `.h` + 1 `.cpp`** portant exactement le nom de la classe en `PascalCase` (ex. `UEComposee.h` / `UEComposee.cpp`), sans accents ni espaces.
- **1 fichier de test par classe** dans `tests/` nommé `MaClasseTest.cpp` (ex. `UEComposeeTest.cpp`).
- Attributs privés préfixés par `d_`, utilisation de `const`, compilation sans avertissement (`-Wall -Wextra -Weffc++ -pedantic`).
- Gardes d'inclusion `#ifndef` dans chaque `.h`, nommées d'après le fichier en majuscules : `UEComposee.h` → `#ifndef UECOMPOSEE_H` / `#define UECOMPOSEE_H` / `#endif // UECOMPOSEE_H`.

## Compilation et tests

```bash
# Configurer et compiler le programme + les tests
cmake -B build
cmake --build build

# Lancer le programme
./build/maquette

# Lancer les tests unitaires (Doctest)
ctest --test-dir build --output-on-failure
```

## Workflow Git de l'équipe (4 membres)

```bash
# 1. Créer une branche pour sa fonctionnalité
git checkout -b nom-de-la-fonctionnalite

# 2. Enregistrer ses modifications
git add .
git commit -m "Description claire du changement"

# 3. Mettre à jour avec main si nécessaire
git fetch origin
git merge origin/main

# 4. Envoyer sa branche sur GitHub puis ouvrir une Pull Request
git push -u origin nom-de-la-fonctionnalite
```
