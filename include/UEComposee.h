#ifndef UECOMPOSEE_H
#define UECOMPOSEE_H

#include <memory>
#include <string>
#include <vector>

#include "ECUE.h"
#include "Heures.h"
#include "UE.h"

/// UE composée d'ECUE : ses heures sont la somme des heures de ses ECUE.
/// Les ECTS et le coefficient sont ceux de l'UE elle-même.
class UEComposee : public UE {
public:
    /// Crée une UE composée sans ECUE.
    /// @throws std::invalid_argument (voir UE::UE)
    UEComposee(std::string code, std::string intitule, int ects, double coeff);

    /// Somme des heures des ECUE, type par type (0 h s'il n'y a aucune ECUE).
    Heures heures() const override;

    std::unique_ptr<UE> clone() const override;

    /// ECUE dans l'ordre d'ajout.
    const std::vector<ECUE>& ecues() const;

    /// @throws std::invalid_argument si une ECUE de même code existe déjà.
    void ajouterECUE(const ECUE& ecue);

    /// @return false si aucune ECUE ne porte ce code.
    bool supprimerECUE(const std::string& code);

    /// Accès à une ECUE par son code, par exemple pour la modifier depuis le menu.
    /// @throws std::out_of_range si aucune ECUE ne porte ce code.
    ECUE& ecue(const std::string& code);
    const ECUE& ecue(const std::string& code) const;

private:
    std::vector<ECUE> d_ecues;
};

#endif // UECOMPOSEE_H
