#ifndef AFFICHEURTEXTE_H
#define AFFICHEURTEXTE_H

#include <ostream>

#include "Afficheur.h"
#include "Maquette.h"
#include "Semestre.h"
#include "UE.h"

/// Affiche une maquette de formation sous forme texte simple (sans alignement).
class AfficheurTexte : public Afficheur {
public:
    /// Écrit la maquette (intitulé, semestres, UE, ECUE, choix et totaux) en texte simple.
    void afficher(const Maquette& maquette, std::ostream& out) const override;

private:
    void afficherSemestre(const Semestre& semestre, std::ostream& out) const;
    void afficherUE(const UE& ue, std::ostream& out, int niveauIndentation) const;
};

#endif // AFFICHEURTEXTE_H
