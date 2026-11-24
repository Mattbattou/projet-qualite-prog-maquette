#include "UEComposee.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace {

std::vector<ECUE>::const_iterator chercherECUE(const std::vector<ECUE>& ecues,
                                               const std::string& code) {
    for (auto it = ecues.begin(); it != ecues.end(); ++it) {
        if (it->code() == code) {
            return it;
        }
    }
    return ecues.end();
}

}  // namespace

UEComposee::UEComposee(std::string code, std::string intitule, int ects, double coeff)
    : UE{std::move(code), std::move(intitule), ects, coeff}, d_ecues{}
{}

Heures UEComposee::heures() const {
    Heures total {};
    for (const auto& ecue : d_ecues) {
        total += ecue.heures();
    }
    return total;
}

std::unique_ptr<UE> UEComposee::clone() const {
    return std::make_unique<UEComposee>(*this);
}

const std::vector<ECUE>& UEComposee::ecues() const {
    return d_ecues;
}

void UEComposee::ajouterECUE(const ECUE& ecue) {
    if (chercherECUE(d_ecues, ecue.code()) != d_ecues.end()) {
        throw std::invalid_argument{"L'UE " + code()
                                    + " contient déjà une ECUE de code "
                                    + ecue.code()};
    }
    d_ecues.push_back(ecue);
}

bool UEComposee::supprimerECUE(const std::string& code) {
    auto position {chercherECUE(d_ecues, code)};
    if (position == d_ecues.end()) {
        return false;
    }
    d_ecues.erase(position);
    return true;
}

const ECUE& UEComposee::ecue(const std::string& code) const {
    auto position {chercherECUE(d_ecues, code)};
    if (position == d_ecues.end()) {
        throw std::out_of_range{"L'UE " + this->code()
                                + " ne contient aucune ECUE de code "
                                + code};
    }
    return *position;
}

ECUE& UEComposee::ecue(const std::string& code) {
    // Réutilise la version const pour ne pas dupliquer la recherche (Effective C++, item 3).
    return const_cast<ECUE&>(static_cast<const UEComposee&>(*this).ecue(code));
}
