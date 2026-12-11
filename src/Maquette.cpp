#include "Maquette.h"

#include <stdexcept>
#include <utility>


void verifierIntitule(const std::string& intitule)
{
    if (intitule.empty())
    {
        throw std::invalid_argument{"L'intitulé d'une maquette ne peut pas être vide"};
    }
}



Maquette::Maquette(const std::string& intitule, int premierSemestre):
    d_intitule{std::move(intitule)},    d_semestres{Semestre{premierSemestre}, Semestre{premierSemestre + 1}}
{}

const std::string& Maquette::intitule() const
{
    return d_intitule;
}

void Maquette::setIntitule(const std::string& intitule)
{
    verifierIntitule(intitule);
    d_intitule = intitule;
}

const std::array<Semestre, Maquette::NOMBRE_SEMESTRES>& Maquette::semestres() const
{
    return d_semestres;
}

Semestre& Maquette::semestre(std::size_t index)
{
    return d_semestres.at(index);
}

const Semestre& Maquette::semestre(std::size_t index) const
{
    return d_semestres.at(index);
}

Heures Maquette::totalHeures() const
{
    Heures total {};
    for (const auto& semestre : d_semestres)
    {
        total += semestre.totalHeures();
    }
    return total;
}

int Maquette::totalEcts() const
{
    int total {0};
    for (const auto& semestre : d_semestres)
    {
        total += semestre.totalEcts();
    }
    return total;
}
