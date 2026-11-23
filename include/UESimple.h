#ifndef UESIMPLE_H
#define UESIMPLE_H

#include <memory>
#include <string>

#include "Heures.h"
#include "UE.h"

/// UE sans sous-éléments : ses heures sont stockées directement.
class UESimple : public UE {
public:
    /// @throws std::invalid_argument (voir UE::UE) ou si une des heures est négative.
    UESimple(std::string code, std::string intitule, int ects, double coeff,
             const Heures& heures);

    Heures heures() const override;
    /// @throws std::invalid_argument si une des heures est négative
    void setHeures(const Heures& heures);

    std::unique_ptr<UE> clone() const override;

private:
    Heures d_heures;
};

#endif // UESIMPLE_H
