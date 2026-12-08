#ifndef MAQUETTE_H
#define MAQUETTE_H

#include <array>
#include <cstddef>
#include <string>

#include "Heures.h"
#include "Semestre.h"

/// Maquette de formation d'une annee, composee exactement de deux semestres.
class Maquette {
public:
    static constexpr std::size_t NOMBRE_SEMESTRES {2};
    static constexpr int PREMIER_SEMESTRE_PAR_DEFAUT {1};

    /// Cree une maquette vide pour une annee de formation.
    /// @param intitule Nom de la formation (ex. "Licence Informatique Parcours MIAGE")
    /// @param premierSemestre Numero du premier semestre (ex. 5 pour S5 et S6 en L3)
    explicit Maquette(const std::string& intitule, int premierSemestre = PREMIER_SEMESTRE_PAR_DEFAUT);

    /// @return l intitule de la Maquette
    const std::string& intitule() const;

    /// @param le nouvel intitule de la Maquette
    void setIntitule(const std::string& intitule);

    const std::array<Semestre, NOMBRE_SEMESTRES>& semestres() const;

    /// Acces a un semestre par son indice (0 pour le premier, 1 pour le second).
    /// @param l indice du semestre dans la maquette
    Semestre& semestre(std::size_t index);
    const Semestre& semestre(std::size_t index) const;

    /// @return la Somme des heures des deux semestres, type par type
    Heures totalHeures() const;

    /// @return la Somme des crédits ECTS des deux semestres
    int totalEcts() const;

private:
    std::string d_intitule;
    std::array<Semestre, NOMBRE_SEMESTRES> d_semestres;
};

#endif // MAQUETTE_H
