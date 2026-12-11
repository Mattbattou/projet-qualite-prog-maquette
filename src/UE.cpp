#include "UE.h"

#include <stdexcept>
#include <utility>

namespace {

void verifierCode(const std::string& code) {
    if (code.empty()) {
        throw std::invalid_argument{"Le code d'une UE ne peut pas être vide"};
    }
}

void verifierEcts(const std::string& code, int ects) {
    if (ects < 0) {
        throw std::invalid_argument{"Les ECTS de l'UE " + code
                                    + " ne peuvent pas être négatifs"};
    }
}

void verifierCoeff(const std::string& code, double coeff) {
    if (coeff <= 0.0) {
        throw std::invalid_argument{"Le coefficient de l'UE " + code
                                    + " doit être strictement positif"};
    }
}

}  // namespace

UE::UE(std::string code, std::string intitule, int ects, double coeff)
    : d_code{std::move(code)}, d_intitule{std::move(intitule)}, d_ects{ects}, d_coeff{coeff}
{
    verifierCode(d_code);
    verifierEcts(d_code, d_ects);
    verifierCoeff(d_code, d_coeff);
}

const std::string& UE::code() const {
    return d_code;
}

const std::string& UE::intitule() const {
    return d_intitule;
}

int UE::ects() const {
    return d_ects;
}

double UE::coeff() const {
    return d_coeff;
}

void UE::setIntitule(const std::string& intitule) {
    d_intitule = intitule;
}

void UE::setEcts(int ects) {
    verifierEcts(d_code, ects);
    d_ects = ects;
}

void UE::setCoeff(double coeff) {
    verifierCoeff(d_code, coeff);
    d_coeff = coeff;
}
