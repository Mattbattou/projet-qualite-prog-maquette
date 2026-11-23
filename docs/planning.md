# Planning et répartition des tâches — Projet Qualité de Programmation

- **Équipe** : Benjamin BOIL, Léon BOTTLAENDER, Clément GOUGÉ, Matthieu IMHOF
- **Rendu code source et rapport** : vendredi 8 janvier 2027
- **Soutenance** : semaine du 11 janvier 2027 (5 min par personne)

## Diagramme de Gantt prévisionnel

```mermaid
gantt
    title Calendrier du Projet - Gestion de la Maquette (Groupe de 4)
    dateFormat  YYYY-MM-DD
    axisFormat  %d/%m

    section Commun (Démarrage)
    UML, signatures .h et format fichier     :a1, 2026-11-23, 5d
    Mise en place Git, Doctest et CI         :a2, 2026-11-23, 4d

    section 1. Benjamin BOIL (UE & ECUE)
    Classes UE, ECUE, UESimple, UEComposee   :m1a, after a1, 7d
    Tests Doctest UE/ECUE & PR sur main      :m1b, after m1a, 4d
    Rapport (Outils + UML propre)            :m1c, after m1b, 14d

    section 2. Léon BOTTLAENDER (Choix, Semestre, Maquette)
    Classes UEChoix, Semestre, Maquette      :m2a, after m1b, 8d
    Tests Doctest Maquette & PR sur main     :m2b, after m2a, 4d
    Rapport (Tâches + Gantt prévu/réel)      :m2c, after m2b, 14d

    section 3. Clément GOUGÉ (Sauvegarde / Chargement)
    Format texte & prototypes flots          :m3a, after m1b, 6d
    Sérialisation / Désérialisation Maquette :m3b, after m2a, 7d
    Tests Doctest (stringstream) & PR        :m3c, after m3b, 5d
    Rapport (Difficultés & Refactoring)      :m3d, after m3c, 7d

    section 4. Matthieu IMHOF (Affichages & Menu)
    Interface Afficheur & gabarit HTML       :m4a, after m1b, 7d
    AfficheurTexte, AfficheurHTML & tests    :m4b, after m2b, 7d
    Menu console interactif (main.cpp)       :m4c, after m3c, 5d
    Rapport (Outils & Synthèse)              :m4d, after m4b, 8d

    section Intégration & Finalisation
    Intégration finale, gel code & refactor  :i1, after m4c, 2d
    Assemblage et relecture rapport (~15p)   :i2, 2027-01-04, 4d
    Rendu code source et rapport             :milestone, r1, 2027-01-08, 0d
    Préparation et répétition soutenance     :s1, 2027-01-08, 3d
    Soutenance (semaine du 11/01)            :milestone, s2, 2027-01-11, 0d
```

## Chaîne de dépendances (chemin critique)

1. **Commun (23–27 nov)** : UML + signatures `.h` + format du fichier texte.
2. **Benjamin (28 nov – 9 déc)** : développe et merge `UE`, `ECUE`, `UESimple`, `UEComposee` + tests Doctest → **débloque Léon**.
3. **Léon (9–21 déc)** : développe et merge `UEChoix`, `Semestre`, `Maquette` + tests Doctest → **débloque Clément et les affichages de Matthieu**.
   - *En parallèle* : Clément prépare le format texte / prototypes I/O, Matthieu prépare l'interface `Afficheur` et le gabarit HTML `<table>`.
4. **Clément (17–29 déc)** : branche la sauvegarde/chargement sur `Maquette` + tests `stringstream` → **débloque le menu complet de Matthieu**.
5. **Matthieu (21 déc – 3 janv)** : implémente `AfficheurTexte` et `AfficheurHTML` dès que `Maquette` est prête, puis assemble le menu console (`main.cpp`) dès que les entrées/sorties sont mergées.
6. **Finalisation commune (3–8 janv)** : intégration finale, 0 warning `-Weffc++`, relecture croisée du rapport, rendu le **8 janvier 2027**.

## Répartition détaillée des tâches

### 1. Benjamin BOIL — Hiérarchie des UE (`UE`, `ECUE`, `UESimple`, `UEComposee`)
- **Code C++** : classe mère `UE` (code, intitulé, ECTS, coeff, heures CI/CM/TD/TP), `ECUE`, `UESimple`, `UEComposee` (heures = somme des ECUE).
- **Tests** : tests unitaires Doctest (création, accesseurs, calcul des heures).
- **Rapport** : liste des outils utilisés (1 page max) et diagramme de classes UML au propre.

### 2. Léon BOTTLAENDER — UE à choix, Semestre et Maquette
- **Code C++** : `UEChoix` (ECTS communs, heures = max des UE contenues), `Semestre`, `Maquette` (2 semestres, ajout/suppression d'UE).
- **Tests** : tests unitaires Doctest sur `UEChoix`, `Semestre` et `Maquette`.
- **Rapport** : répartition des tâches, déroulement du projet et calendrier / diagramme de Gantt (prévu vs réel).

### 3. Clément GOUGÉ — Sauvegarde et chargement (Flots et fichiers texte)
- **Code C++** : sérialisation/désérialisation d'une maquette complète vers/depuis des flots (`std::ostream`/`std::istream`) et fichiers texte, avec gestion des erreurs de lecture.
- **Tests** : tests unitaires Doctest via `std::stringstream` vérifiant qu'une maquette sauvée puis relue est identique.
- **Rapport** : difficultés rencontrées, solutions apportées et remaniements (refactoring).

### 4. Matthieu IMHOF — Affichages (Texte & HTML) et Menu console
- **Code C++** : affichage texte simple, génération et sauvegarde de la page HTML (`<table>` inspiré de l'énoncé), menu console interactif (`main.cpp`).
- **Tests** : tests unitaires Doctest sur les sorties texte et HTML.
- **Rapport** : pertinence des outils enseignés (Git, TDD, POO) et synthèse globale.
