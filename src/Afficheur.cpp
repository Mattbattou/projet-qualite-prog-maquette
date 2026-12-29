#include "Afficheur.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

std::string Afficheur::formater(const Maquette& maquette) const {
    std::ostringstream fluxSortie;
    afficher(maquette, fluxSortie);
    return fluxSortie.str();
}

void Afficheur::sauvegarderDansFichier(const Maquette& maquette, const std::string& chemin) const {
    // RAII : std::ofstream ferme automatiquement le fichier même en cas d'exception.
    std::ofstream fichier(chemin);
    if (!fichier.is_open()) {
        throw std::runtime_error{"Impossible d'ouvrir le fichier en écriture : " + chemin};
    }

    afficher(maquette, fichier);

    if (!fichier) {
        throw std::runtime_error{"Erreur lors de l'écriture dans le fichier : " + chemin};
    }
}
