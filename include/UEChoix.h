#ifndef UECHOIX_H
#define UECHOIX_H

#include <memory>
#include <string>
#include <vector>

#include "Heures.h"
#include "UE.h"

/// UE à choix contenant plusieurs UE alternatives de même nombre de crédits ECTS.
/// Ses heures sont les maximums, type par type, des UE contenues.
class UEChoix : public UE {
public:
    /// Crée une UE à choix sans UE contenue.
    UEChoix(const std::string& code, const std::string& intitule, int ects, double coeff);

    UEChoix(const UEChoix& autre);
    UEChoix& operator=(const UEChoix& autre);
    UEChoix(UEChoix&&) = default;
    UEChoix& operator=(UEChoix&&) = default;

    /// Maximum des heures des UE contenues, type par type (0 h si vide).
    Heures heures() const override;

    std::unique_ptr<UE> clone() const override;

    /// UE contenues dans l'ordre d'ajout.
    const std::vector<std::unique_ptr<UE>>& ues() const;

    void ajouterUE(std::unique_ptr<UE> ue);

    /// @return false si aucune UE contenue ne porte ce code.
    bool supprimerUE(const std::string& code);

    /// Accès à une UE contenue par son code.
    UE& ue(const std::string& code);
    const UE& ue(const std::string& code) const;

private:
    std::vector<std::unique_ptr<UE>> d_ues;
};

#endif // UECHOIX_H
