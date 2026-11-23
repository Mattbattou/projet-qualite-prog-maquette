# Planning et répartition des tâches — Projet Qualité de Programmation

- **Équipe** : Benjamin BOIL, Léon BOTTLAENDER, Matthieu IMHOF, Clément GOUGÉ
- **Rendu code source et rapport** : vendredi 8 janvier 2027
- **Soutenance** : semaine du 11 janvier 2027 (5 min par personne)

## Diagramme de Gantt prévisionnel

```mermaid
gantt
    title Calendrier du Projet - Gestion de la Maquette (Groupe de 4)
    dateFormat  YYYY-MM-DD
    axisFormat  %d/%m

    section Commun (Démarrage)
    UML, interfaces .h et format fichier   :a1, 2026-11-23, 5d
    Mise en place Git, Doctest et CI       :a2, 2026-11-23, 4d

    section Benjamin BOIL (UE & ECUE)
    Classes UE, ECUE, UESimple, UEComposee :m1a, after a1, 10d
    Tests Doctest UE/ECUE & PR             :m1b, after m1a, 5d
    Rapport (Outils + UML propre)          :m1c, 2026-12-14, 18d

    section Léon BOTTLAENDER (Choix, Semestre, Maquette)
    Classes UEChoix, Semestre, Maquette    :m2a, after a1, 12d
    Tests Doctest Maquette & PR            :m2b, after m2a, 5d
    Rapport (Tâches + Gantt prévu/réel)    :m2c, 2026-12-14, 18d

    section Matthieu IMHOF (Sauvegarde / Chargement)
    Sérialisation / Désérialisation flots  :m3a, after a1, 14d
    Tests Doctest (stringstream) & PR      :m3b, after m3a, 5d
    Rapport (Difficultés & Refactoring)    :m3c, 2026-12-16, 16d

    section Clément GOUGÉ (Affichages & Menu)
    Afficheur Texte et HTML (table)        :m4a, after a1, 12d
    Menu console interactif (main.cpp)     :m4b, after m2a, 8d
    Tests Doctest Affichages & PR          :m4c, after m4a, 6d
    Rapport (Outils & Synthèse)            :m4d, 2026-12-18, 15d

    section Intégration & Finalisation
    Intégration complète et refactoring    :i1, 2026-12-21, 12d
    Gel du code et tests finaux            :i2, 2027-01-02, 3d
    Relecture croisée du rapport (~15p)    :i3, 2027-01-04, 4d
    Rendu code source et rapport           :milestone, r1, 2027-01-08, 0d
    Préparation et répétition soutenance   :s1, 2027-01-09, 3d
    Soutenance (semaine du 11/01)          :milestone, s2, 2027-01-11, 0d
```

## Jalons par semaine

| Période | Objectif principal | Point de vigilance |
| :--- | :--- | :--- |
| **S1 (23–27 nov)** | **Conception commune** : UML, signatures `.h`, format du fichier texte, setup Git/Doctest. | Figer les `.h` de `UE`/`ECUE`/`Maquette` pour coder en parallèle sans se bloquer. |
| **S2–S3 (28 nov – 13 déc)** | **Développement en parallèle** des 4 blocs + tests unitaires `doctest`. | Benjamin merge la hiérarchie `UE`/`ECUE` en priorité. |
| **S4 (14–20 déc)** | **Intégration** (menu relié à `Maquette`, I/O et affichages) + début de rédaction du rapport. | Viser une version complète qui compile et tourne avant les vacances. |
| **S5 (21 déc – 1er janv)** | **Période des fêtes (rythme allégé)** : refactoring (0 warning `-Weffc++`), cas limites, rédaction. | Éviter de laisser des fonctionnalités critiques pour janvier. |
| **S6 (2–8 janv)** | **2–4 janv** : gel du code & tests finaux. **5–7 janv** : assemblage & relecture du rapport + Gantt réel. **8 janv** : **Rendu**. | Ne plus modifier le code après le 4–5 janvier. |
| **S7 (9–15 janv)** | **Slides + répétition** (5 min chacun) puis **Soutenance**. | Préparer un jeu de données exemple (`.txt` + `.html`) pour la démo. |

## Répartition détaillée des tâches

### 1. Benjamin BOIL — Hiérarchie des UE (`UE`, `ECUE`, `UESimple`, `UEComposee`)
- **Code C++** : classe mère `UE` (code, intitulé, ECTS, coeff, heures CI/CM/TD/TP), `ECUE`, `UESimple`, `UEComposee` (heures = somme des ECUE).
- **Tests** : tests unitaires Doctest (création, accesseurs, calcul des heures).
- **Rapport** : liste des outils utilisés (1 page max) et diagramme de classes UML au propre.

### 2. Léon BOTTLAENDER — UE à choix, Semestre et Maquette
- **Code C++** : `UEChoix` (ECTS communs, heures = max des UE contenues), `Semestre`, `Maquette` (2 semestres, ajout/suppression d'UE).
- **Tests** : tests unitaires Doctest sur `UEChoix`, `Semestre` et `Maquette`.
- **Rapport** : répartition des tâches, déroulement du projet et calendrier / diagramme de Gantt (prévu vs réel).

### 3. Matthieu IMHOF — Sauvegarde et chargement (Flots et fichiers texte)
- **Code C++** : sérialisation/désérialisation d'une maquette complète vers/depuis des flots (`std::ostream`/`std::istream`) et fichiers texte, avec gestion des erreurs de lecture.
- **Tests** : tests unitaires Doctest via `std::stringstream` vérifiant qu'une maquette sauvée puis relue est identique.
- **Rapport** : difficultés rencontrées, solutions apportées et remaniements (refactoring).

### 4. Clément GOUGÉ — Affichages (Texte & HTML) et Menu console
- **Code C++** : affichage texte simple, génération et sauvegarde de la page HTML (`<table>` inspiré de l'énoncé), menu console interactif (`main.cpp`).
- **Tests** : tests unitaires Doctest sur les sorties texte et HTML.
- **Rapport** : pertinence des outils enseignés (Git, TDD, POO) et synthèse globale.
