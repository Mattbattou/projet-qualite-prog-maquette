#ifndef HEURES_H
#define HEURES_H

/// Volume horaire d'un enseignement, réparti par type de cours.
/// Utilisé par ECUE, UESimple, UEComposee (somme) et UEChoix (max).
struct Heures {
    int ci = 0;  ///< Cours intégrés
    int cm = 0;  ///< Cours magistraux
    int td = 0;  ///< Travaux dirigés
    int tp = 0;  ///< Travaux pratiques

    /// Somme des quatre types d'heures.
    int total() const;

    /// Vrai si toutes les heures sont positives ou nulles.
    bool estValide() const;

    /// Ajoute les heures d'autre, type par type.
    Heures& operator+=(const Heures& autre);
};

Heures operator+(Heures gauche, const Heures& droite);
bool operator==(const Heures& gauche, const Heures& droite);
bool operator!=(const Heures& gauche, const Heures& droite);

#endif // HEURES_H
