#include "AfficheurTexte.h"

#include <cstddef>
#include <string>

#include "ECUE.h"
#include "Heures.h"
#include "UEChoix.h"
#include "UEComposee.h"

namespace {

constexpr std::size_t ESPACES_PAR_NIVEAU {2};
constexpr int NIVEAU_INITIAL_UE {1};

std::string indentationPourNiveau(int niveau) {
    return std::string(static_cast<std::size_t>(niveau) * ESPACES_PAR_NIVEAU, ' ');
}

void ecrireHeures(const Heures& heures, std::ostream& out) {
    out << "CI: " << heures.ci
        << " CM: " << heures.cm
        << " TD: " << heures.td
        << " TP: " << heures.tp;
}

void ecrireECUE(const ECUE& ecue, int niveauIndentation, std::ostream& out) {
    out << indentationPourNiveau(niveauIndentation)
        << "ECUE " << ecue.code() << " - " << ecue.intitule()
        << " | Coeff: " << ecue.coeff()
        << " | ";
    ecrireHeures(ecue.heures(), out);
    out << '\n';
}

} // namespace

void AfficheurTexte::afficher(const Maquette& maquette, std::ostream& out) const {
    out << "Formation : " << maquette.intitule() << '\n';

    for (const Semestre& semestre : maquette.semestres()) {
        out << '\n';
        afficherSemestre(semestre, out);
    }

    out << "\nTotal Formation : ECTS: " << maquette.totalEcts() << " | ";
    ecrireHeures(maquette.totalHeures(), out);
    out << '\n';
}

void AfficheurTexte::afficherSemestre(const Semestre& semestre, std::ostream& out) const {
    out << "Semestre " << semestre.numero() << '\n';

    if (semestre.ues().empty()) {
        out << indentationPourNiveau(NIVEAU_INITIAL_UE) << "(aucune UE)\n";
    } else {
        for (const auto& ue : semestre.ues()) {
            afficherUE(*ue, out, NIVEAU_INITIAL_UE);
        }
    }

    out << "Total Semestre " << semestre.numero()
        << " : ECTS: " << semestre.totalEcts()
        << " | Coeff: " << semestre.totalCoeff()
        << " | ";
    ecrireHeures(semestre.totalHeures(), out);
    out << '\n';
}

void AfficheurTexte::afficherUE(const UE& ue, std::ostream& out, int niveauIndentation) const {
    out << indentationPourNiveau(niveauIndentation)
        << ue.code() << " - " << ue.intitule()
        << " | ECTS: " << ue.ects()
        << " | Coeff: " << ue.coeff()
        << " | ";
    ecrireHeures(ue.heures(), out);
    out << '\n';

    // On identifie le sous-type concret ici afin de ne pas coupler les classes métier UE à l'affichage.
    const int niveauEnfant = niveauIndentation + 1;
    if (const auto* ueComposee = dynamic_cast<const UEComposee*>(&ue)) {
        for (const ECUE& ecue : ueComposee->ecues()) {
            ecrireECUE(ecue, niveauEnfant, out);
        }
    } else if (const auto* ueChoix = dynamic_cast<const UEChoix*>(&ue)) {
        const auto& alternatives = ueChoix->ues();
        for (std::size_t indice = 0; indice < alternatives.size(); ++indice) {
            if (indice > 0) {
                out << indentationPourNiveau(niveauEnfant) << "OU\n";
            }
            afficherUE(*alternatives[indice], out, niveauEnfant);
        }
    }
}
