# Projet Qualité de programmation — Gestion de la maquette d'une formation

Application C++ en mode texte permettant de gérer la maquette de formation d'une année universitaire (deux semestres, UE simples, UE composées d'ECUE, UE à choix).

## Structure du projet

```text
├── include/          # Fichiers d'en-tête (.h)
├── src/              # Implémentations (.cpp) et main.cpp
├── tests/            # Tests unitaires
├── data/             # Exemples de maquettes (.txt) et exports (.html)
└── CMakeLists.txt    # Configuration de compilation CMake
```

### Conventions de nommage

- **1 classe = 1 `.h` + 1 `.cpp`** portant exactement le nom de la classe en `PascalCase` (ex. `UEComposee.h` / `UEComposee.cpp`).
- Pas d'accents ni d'espaces dans les noms de fichiers.
- Gardes d'inclusion (`#pragma once` ou `#ifndef ...`) dans chaque `.h`.

## Compilation et exécution

```bash
cmake -B build
cmake --build build
./build/maquette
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
