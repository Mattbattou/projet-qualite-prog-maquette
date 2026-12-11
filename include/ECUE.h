#ifndef ECUE_H
#define ECUE_H

#include <string>

#include "Heures.h"

/// Élément constitutif d'une UE composée.
/// Le code est l'identifiant de l'ECUE : il n'est pas modifiable après la construction.
class ECUE {
public:
    /// @throws std::invalid_argument si le code est vide, si coeff <= 0
    ///         ou si une des heures est négative.
    ECUE(std::string code, std::string intitule, double coeff, const Heures& heures);

    const std::string& code() const;
    const std::string& intitule() const;
    double coeff() const;
    const Heures& heures() const;

    void setIntitule(const std::string& intitule);
    /// @throws std::invalid_argument si coeff <= 0
    void setCoeff(double coeff);
    /// @throws std::invalid_argument si une des heures est négative
    void setHeures(const Heures& heures);

private:
    std::string d_code;
    std::string d_intitule;
    double d_coeff;
    Heures d_heures;
};

#endif // ECUE_H
