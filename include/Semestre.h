#ifndef SEMESTRE_H
#define SEMESTRE_H

#include <memory>
#include <string>
#include <vector>

#include "Heures.h"
#include "UE.h"

/// Semestre d'une maquette de formation, compose d'Unites d'Enseignement (UE).
class Semestre {
public:
    /// Cree un semestre sans UE.
    explicit Semestre(int numero);

    Semestre(const Semestre& autre);
    Semestre& operator=(const Semestre& autre);
    Semestre(Semestre&&) noexcept = default;
    Semestre& operator=(Semestre&&) noexcept = default;
    ~Semestre() = default;

    int numero() const;

    /// UE du semestre dans l ordre d ajout.
    /// @return un tableau d UE
    const std::vector<std::unique_ptr<UE>>& ues() const;

    /// Somme des heures de toutes les UE du semestre (0 h si vide).
    /// @return la somme des heures type par type (CI, CM, TD, TP...)
    Heures totalHeures() const;

    /// Somme des credits ECTS de toutes les UE du semestre.
    /// @return le nombre de credits du semestre
    int totalEcts() const;

    /// Somme des coefficients de toutes les UE du semestre.
    double totalCoeff() const;

    /// @param une UE
    void ajouterUE(std::unique_ptr<UE> ue);

    /// @param le code de UE
    /// @return false si aucune UE ne porte ce code.
    bool supprimerUE(const std::string& code);

    /// Acces a une UE par son code.
    /// @param le code de UE
    /// @return l'adresse de l'UE
    UE& ue(const std::string& code);

    /// Acces a une UE par son code.
    /// @param le code de UE
    /// @return l'adresse de l'UE
    const UE& ue(const std::string& code) const;

private:
    int d_numero;
    std::vector<std::unique_ptr<UE>> d_ues;
};

#endif // SEMESTRE_H
