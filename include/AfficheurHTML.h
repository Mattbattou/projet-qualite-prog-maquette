#ifndef AFFICHEURHTML_H
#define AFFICHEURHTML_H

#include <ostream>
#include <string>

#include "Afficheur.h"
#include "Maquette.h"
#include "Semestre.h"
#include "UE.h"

/// Génère une page HTML complète contenant la maquette de formation dans un tableau <table>.
class AfficheurHTML : public Afficheur {
public:
    /// Écrit le document HTML complet représentant la maquette dans le flot de sortie.
    void afficher(const Maquette& maquette, std::ostream& out) const override;

    /// Échappe les caractères spéciaux HTML (&, <, >, ").
    static std::string echapperHTML(const std::string& texte);

private:
    void afficherSemestre(const Semestre& semestre, std::ostream& out) const;
    void afficherUE(const UE& ue, std::ostream& out) const;
};

#endif // AFFICHEURHTML_H
