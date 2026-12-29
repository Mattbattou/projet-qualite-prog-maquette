#ifndef AFFICHEUR_H
#define AFFICHEUR_H

#include <ostream>
#include <string>

#include "Maquette.h"

/// Interface abstraite pour afficher ou exporter une Maquette dans différents formats.
/// Classes dérivées : AfficheurTexte, AfficheurHTML.
class Afficheur {
public:
    virtual ~Afficheur() = default;

    /// Écrit la représentation de la maquette dans le flot de sortie donné.
    virtual void afficher(const Maquette& maquette, std::ostream& out) const = 0;

    /// Retourne la représentation de la maquette sous forme de chaîne de caractères.
    std::string formater(const Maquette& maquette) const;

    /// Enregistre la représentation de la maquette dans un fichier.
    /// @throws std::runtime_error si le fichier ne peut pas être ouvert en écriture.
    void sauvegarderDansFichier(const Maquette& maquette, const std::string& chemin) const;
};

#endif // AFFICHEUR_H
