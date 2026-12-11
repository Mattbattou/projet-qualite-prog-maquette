#include "UESimple.h"

#include <stdexcept>
#include <utility>

namespace {

void verifierHeures(const std::string& code, const Heures& heures) {
    if (!heures.estValide()) {
        throw std::invalid_argument{"Les heures de l'UE " + code
                                    + " ne peuvent pas être négatives"};
    }
}

}  // namespace

UESimple::UESimple(std::string code, std::string intitule, int ects, double coeff,
                   const Heures& heures)
    : UE{std::move(code), std::move(intitule), ects, coeff}, d_heures{heures}
{
    verifierHeures(UE::code(), d_heures);
}

Heures UESimple::heures() const {
    return d_heures;
}

void UESimple::setHeures(const Heures& heures) {
    verifierHeures(code(), heures);
    d_heures = heures;
}

std::unique_ptr<UE> UESimple::clone() const {
    return std::make_unique<UESimple>(*this);
}
