#include "Semestre.h"

#include <stdexcept>
#include <utility>


std::vector<std::unique_ptr<UE>>::const_iterator chercherUE(
    const std::vector<std::unique_ptr<UE>>& ues, const std::string& code) {
    for (auto it = ues.begin(); it != ues.end(); ++it) {
        if ((*it)->code() == code) {
            return it;
        }
    }
    return ues.end();
}

std::vector<std::unique_ptr<UE>> clonerUEs(const std::vector<std::unique_ptr<UE>>& ues) {
    std::vector<std::unique_ptr<UE>> copie {};
    copie.reserve(ues.size());
    for (const auto& ue : ues) {
        copie.push_back(ue->clone());
    }
    return copie;
}

void verifierUEAjoutable(const Semestre& semestre, const std::unique_ptr<UE>& ue) {
    if (!ue) {
        throw std::invalid_argument{"Impossible d'ajouter une UE nulle au semestre "
                                    + std::to_string(semestre.numero())};
    }
    if (chercherUE(semestre.ues(), ue->code()) != semestre.ues().end()) {
        throw std::invalid_argument{"Le semestre " + std::to_string(semestre.numero())
                                    + " contient déjà une UE de code "
                                    + ue->code()};
    }
}




Semestre::Semestre(int numero) : d_numero{numero}, d_ues{} {}

Semestre::Semestre(const Semestre& autre)
    : d_numero{autre.d_numero}, d_ues{clonerUEs(autre.d_ues)}
{}

Semestre& Semestre::operator=(const Semestre& autre) {
    if (this == &autre) {
        return *this;
    }
    auto copie {clonerUEs(autre.d_ues)};
    d_numero = autre.d_numero;
    d_ues = std::move(copie);
    return *this;
}

int Semestre::numero() const {
    return d_numero;
}

const std::vector<std::unique_ptr<UE>>& Semestre::ues() const {
    return d_ues;
}

Heures Semestre::totalHeures() const {
    Heures total {};
    for (const auto& ue : d_ues) {
        total += ue->heures();
    }
    return total;
}

int Semestre::totalEcts() const {
    int total {0};
    for (const auto& ue : d_ues) {
        total += ue->ects();
    }
    return total;
}

double Semestre::totalCoeff() const {
    double total {0.0};
    for (const auto& ue : d_ues) {
        total += ue->coeff();
    }
    return total;
}

void Semestre::ajouterUE(std::unique_ptr<UE> ue) {
    verifierUEAjoutable(*this, ue);
    d_ues.push_back(std::move(ue));
}

bool Semestre::supprimerUE(const std::string& code) {
    auto position {chercherUE(d_ues, code)};
    if (position == d_ues.end()) {
        return false;
    }
    d_ues.erase(position);
    return true;
}

const UE& Semestre::ue(const std::string& code) const {
    auto position {chercherUE(d_ues, code)};
    if (position == d_ues.end()) {
        throw std::out_of_range{"Le semestre " + std::to_string(d_numero)
                                + " ne contient aucune UE de code "
                                + code};
    }
    return **position;
}

UE& Semestre::ue(const std::string& code) {
    // Réutilise la version const pour ne pas dupliquer la recherche
    return const_cast<UE&>(static_cast<const Semestre&>(*this).ue(code));
}
