#include "ECUE.h"

#include <stdexcept>
#include <utility>

namespace {

void verifierCoeff(const std::string& code, double coeff) {
    if (coeff <= 0.0) {
        throw std::invalid_argument{"Le coefficient de l'ECUE " + code
                                    + " doit être strictement positif"};
    }
}

void verifierHeures(const std::string& code, const Heures& heures) {
    if (!heures.estValide()) {
        throw std::invalid_argument{"Les heures de l'ECUE " + code
                                    + " ne peuvent pas être négatives"};
    }
}

}  // namespace

ECUE::ECUE(std::string code, std::string intitule, double coeff, const Heures& heures)
    : d_code{std::move(code)}, d_intitule{std::move(intitule)}, d_coeff{coeff}, d_heures{heures}
{}

const std::string& ECUE::code() const {
    return d_code;
}

const std::string& ECUE::intitule() const {
    return d_intitule;
}

double ECUE::coeff() const {
    return d_coeff;
}

const Heures& ECUE::heures() const {
    return d_heures;
}

void ECUE::setIntitule(const std::string& intitule) {
    d_intitule = intitule;
}

void ECUE::setCoeff(double coeff) {
    verifierCoeff(d_code, coeff);
    d_coeff = coeff;
}

void ECUE::setHeures(const Heures& heures) {
    verifierHeures(d_code, heures);
    d_heures = heures;
}
