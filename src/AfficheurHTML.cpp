#include "AfficheurHTML.h"

void AfficheurHTML::afficher(const Maquette& maquette, std::ostream& out) const {
    (void)maquette;
    (void)out;
}

std::string AfficheurHTML::echapperHTML(const std::string& texte) {
    (void)texte;
    return {};
}

void AfficheurHTML::afficherSemestre(const Semestre& semestre, std::ostream& out) const {
    (void)semestre;
    (void)out;
}

void AfficheurHTML::afficherUE(const UE& ue, std::ostream& out) const {
    (void)ue;
    (void)out;
}
