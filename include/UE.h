#ifndef UE_H
#define UE_H

#include <memory>
#include <string>

#include "Heures.h"

/// Unité d'enseignement : classe de base abstraite.
/// Classes dérivées : UESimple, UEComposee, UEChoix.
/// Le code est l'identifiant de l'UE : il n'est pas modifiable après la construction.
class UE {
public:
    /// @throws std::invalid_argument si le code est vide, si ects < 0 ou si coeff <= 0.
    UE(std::string code, std::string intitule, int ects, double coeff);
    virtual ~UE() = default;

    const std::string& code() const;
    const std::string& intitule() const;
    int ects() const;
    double coeff() const;

    void setIntitule(const std::string& intitule);
    /// @throws std::invalid_argument si ects < 0
    void setEcts(int ects);
    /// @throws std::invalid_argument si coeff <= 0
    void setCoeff(double coeff);

    /// Volume horaire de l'UE. Il est stocké dans une UESimple et calculé
    /// dans les autres classes : il n'y a donc pas de setter d'heures ici.
    virtual Heures heures() const = 0;

    /// Copie polymorphe, utile pour copier un Semestre ou une Maquette
    /// qui contiennent des std::unique_ptr<UE>.
    virtual std::unique_ptr<UE> clone() const = 0;

protected:
    // Protégés pour empêcher le slicing (copier une UE à travers une référence UE&).
    UE(const UE&) = default;
    UE& operator=(const UE&) = default;

private:
    std::string d_code;
    std::string d_intitule;
    int d_ects;
    double d_coeff;
};

#endif // UE_H
