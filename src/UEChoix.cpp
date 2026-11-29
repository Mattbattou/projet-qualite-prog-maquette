#include "UEChoix.h"

#include <algorithm>
#include <stdexcept>
#include <utility>


std::vector<std::unique_ptr<UE>>::const_iterator chercherUE(const std::vector<std::unique_ptr<UE>>& ues, const std::string& code)
{
    for (auto it = ues.begin(); it != ues.end(); ++it)
    {
        if ((*it)->code() == code)
        {
            return it;
        }
    }
    return ues.end();
}


UEChoix::UEChoix(const std::string& code, const std::string& intitule, int ects, double coeff):
    UE{code, intitule, ects, coeff},    d_ues{}
{}


UEChoix::UEChoix(const UEChoix& autre) :
    UE{autre},  d_ues{}
{
    d_ues.reserve(autre.d_ues.size());
    for (const auto& ue : autre.d_ues)
    {
        d_ues.push_back(ue->clone());
    }
}


UEChoix& UEChoix::operator=(const UEChoix& autre)
{
    if (this == &autre)
    {
        return *this;
    }
    std::vector<std::unique_ptr<UE>> copie;
    copie.reserve(autre.d_ues.size());
    for (const auto& ue : autre.d_ues)
    {
        copie.push_back(ue->clone());
    }
    UE::operator=(autre);
    d_ues = std::move(copie);
    return *this;
}


Heures UEChoix::heures() const
{
    Heures maximum {};
    for (const auto& ue : d_ues)
    {
        Heures h {ue->heures()};
        maximum.ci = std::max(maximum.ci, h.ci);
        maximum.cm = std::max(maximum.cm, h.cm);
        maximum.td = std::max(maximum.td, h.td);
        maximum.tp = std::max(maximum.tp, h.tp);
    }
    return maximum;
}


std::unique_ptr<UE> UEChoix::clone() const
{
    return std::make_unique<UEChoix>(*this);
}


const std::vector<std::unique_ptr<UE>>& UEChoix::ues() const
{
    return d_ues;
}


void UEChoix::ajouterUE(std::unique_ptr<UE> ue)
{
    if (!ue)
    {
        throw std::invalid_argument{"Impossible d'ajouter une UE nulle à l'UE à choix " + code()};
    }
    if (ue->code() == code())
    {
        throw std::invalid_argument{"Une UE contenue ne peut pas avoir le même code que l'UE à choix " + code()};
    }
    if (chercherUE(d_ues, ue->code()) != d_ues.end())
    {
        throw std::invalid_argument{"L'UE à choix " + code() + " contient déjà une UE de code " + ue->code()};
    }
    if (ue->ects() != ects())
    {
        throw std::invalid_argument{"L'UE " + ue->code() + " doit avoir le même nombre d'ECTS que l'UE à choix " + code()};
    }
    d_ues.push_back(std::move(ue));
}


bool UEChoix::supprimerUE(const std::string& code)
{
    auto position {chercherUE(d_ues, code)};
    if (position == d_ues.end())
    {
        return false;
    }
    d_ues.erase(position);
    return true;
}


const UE& UEChoix::ue(const std::string& code) const
{
    auto position {chercherUE(d_ues, code)};
    if (position == d_ues.end())
    {
        throw std::out_of_range{"L'UE à choix " + this->code() + " ne contient aucune UE de code " + code};
    }
    return **position;
}


UE& UEChoix::ue(const std::string& code)
{
    return const_cast<UE&>(static_cast<const UEChoix&>(*this).ue(code));
}
