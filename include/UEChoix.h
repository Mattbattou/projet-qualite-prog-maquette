#ifndef UECHOIX_H
#define UECHOIX_H

#include <memory>
#include <string>
#include <vector>

#include "Heures.h"
#include "UE.h"

/// UE a choix contenant plusieurs UE alternatives de même nombre de crédits ECTS.
/// Ses heures sont les maximums, type par type (CI, CM, TD, TP...) , des UE contenues.
class UEChoix : public UE {
public:
    /// Crée une UE à choix sans UE contenue.
    UEChoix(const std::string& code, const std::string& intitule, int ects, double coeff);

    UEChoix(const UEChoix& autre);
    UEChoix& operator=(const UEChoix& autre);
    UEChoix(UEChoix&&) = default;
    UEChoix& operator=(UEChoix&&) = default;

    /// Maximum des heures des UE contenues, type par type(CI, CM, TD, TP...) (0 h si vide).
    Heures heures() const override;

    std::unique_ptr<UE> clone() const override;

    /// Retourne les UEs contenues dans l'ordre d'ajout.
    ///@return le tableau UEs
    const std::vector<std::unique_ptr<UE>>& ues() const;

    /// ajoute une UE
    /// @param une UE
    void ajouterUE(std::unique_ptr<UE> ue);

    /// suppression d une UE
    /// @param code de l UE
    /// @return false si aucune UE contenue ne porte ce code
    bool supprimerUE(const std::string& code);

    /// Accès à une UE contenue par son code
    /// @param code de l UE
    /// @return l adresse de l UE
    UE& ue(const std::string& code);

    /// Accès à une UE contenue par son code
    /// @param code de l UE
    /// @return l adresse de l UE
    const UE& ue(const std::string& code) const;

private:
    std::vector<std::unique_ptr<UE>> d_ues;
};

#endif // UECHOIX_H
