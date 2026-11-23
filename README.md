# Projet Qualité de programmation — Gestion de la maquette d'une formation

Application C++ en mode texte permettant de gérer la maquette de formation d'une année universitaire (deux semestres, UE simples, UE composées d'ECUE, UE à choix).

## Fonctionnalités prévues

- Chargement et sauvegarde d'une maquette depuis/vers un fichier texte
- Modification d'une maquette (ajout et suppression d'UE)
- Affichage en mode texte simple
- Export / affichage au format HTML (`<table>`)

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
