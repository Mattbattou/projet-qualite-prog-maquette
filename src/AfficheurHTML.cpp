#include "AfficheurHTML.h"

#include <cstddef>

#include "ECUE.h"
#include "Heures.h"
#include "UEChoix.h"
#include "UEComposee.h"

namespace {

// Structure fixe du tableau HTML : Code, Intitulé, CI, CM, TD, TP, Coeff., ECTS.
// Les valeurs de colspan sont dérivées de cette constante pour éviter toute désynchronisation.
constexpr int NOMBRE_COLONNES_TABLEAU {8};
constexpr int COLONNES_LABEL_TOTAL {2};
constexpr int COLONNES_TITRE_FORMATION {NOMBRE_COLONNES_TABLEAU - 1};
constexpr int COLONNES_VIDES_SEPARATEUR_OU {NOMBRE_COLONNES_TABLEAU - 2};

// Factorise l'écriture des 4 colonnes horaires afin de garantir un ordre identique
// (CI, CM, TD, TP) sur les lignes d'UE, d'ECUE et de totaux.
void ecrireCellulesHeures(const Heures& heures, std::ostream& out) {
    out << "      <td>" << heures.ci << "</td>\n"
        << "      <td>" << heures.cm << "</td>\n"
        << "      <td>" << heures.td << "</td>\n"
        << "      <td>" << heures.tp << "</td>\n";
}

// Le CSS est intégré directement dans le <head> afin que la page HTML générée soit
// autonome et directement lisible dans un navigateur sans fichier externe.
void ecrireEnteteDocument(const std::string& titreEchappe, std::ostream& out) {
    out << "<!DOCTYPE html>\n"
        << "<html lang=\"fr\">\n"
        << "<head>\n"
        << "  <meta charset=\"UTF-8\">\n"
        << "  <title>Maquette - " << titreEchappe << "</title>\n"
        << "  <!-- Styles inspirés de l'exemple de maquette du sujet -->\n"
        << "  <style>\n"
        << "    body { font-family: Arial, sans-serif; margin: 24px; }\n"
        << "    table { border-collapse: collapse; width: 100%; max-width: 1000px; margin-bottom: 24px; }\n"
        << "    th, td { border: 1px solid #333; padding: 6px 10px; text-align: center; }\n"
        << "    td.intitule { text-align: left; }\n"
        << "    .formation th { background-color: #f4b183; font-size: 1.15em; }\n"
        << "    .semestre th { background-color: #f8cbad; font-size: 1.05em; }\n"
        << "    .entete th { background-color: #f4b183; }\n"
        << "    .ue { font-weight: bold; background-color: #fff; }\n"
        << "    .ecue { background-color: #fafafa; }\n"
        << "    .ecue td.intitule { padding-left: 24px; }\n"
        << "    .ou { font-style: italic; background-color: #f2f2f2; }\n"
        << "    .total { font-weight: bold; background-color: #f4b183; }\n"
        << "  </style>\n"
        << "</head>\n"
        << "<body>\n";
}

// Reproduit le bandeau supérieur de l'exemple du sujet : libellé "Formation" en 1re colonne,
// puis intitulé étendu sur les 7 colonnes restantes.
void ecrireLigneFormation(const std::string& titreEchappe, std::ostream& out) {
    out << "    <!-- En-tête de la formation -->\n"
        << "    <tr class=\"formation\">\n"
        << "      <td>Formation</td>\n"
        << "      <th colspan=\"" << COLONNES_TITRE_FORMATION << "\">" << titreEchappe << "</th>\n"
        << "    </tr>\n";
}

// Chaque semestre répète les en-têtes de colonnes pour rester lisible si le tableau est long.
void ecrireEnteteSemestre(int numeroSemestre, std::ostream& out) {
    out << "    <!-- Début Semestre " << numeroSemestre << " -->\n"
        << "    <tr class=\"semestre\">\n"
        << "      <th colspan=\"" << NOMBRE_COLONNES_TABLEAU << "\">Semestre " << numeroSemestre << "</th>\n"
        << "    </tr>\n"
        << "    <tr class=\"entete\">\n"
        << "      <th>Code UE ou ECUE</th>\n"
        << "      <th>Intitulé précis de l'UE / ECUE</th>\n"
        << "      <th>Heures CI</th>\n"
        << "      <th>Heures CM</th>\n"
        << "      <th>Heures TD</th>\n"
        << "      <th>Heures TP</th>\n"
        << "      <th>Coeff.</th>\n"
        << "      <th>ECTS</th>\n"
        << "    </tr>\n";
}

void ecrireLigneTotalSemestre(const Semestre& semestre, std::ostream& out) {
    out << "    <!-- Totaux du Semestre " << semestre.numero() << " -->\n"
        << "    <tr class=\"total\">\n"
        << "      <td colspan=\"" << COLONNES_LABEL_TOTAL << "\" class=\"intitule\">Total Semestre "
        << semestre.numero() << "</td>\n";
    ecrireCellulesHeures(semestre.totalHeures(), out);
    out << "      <td>" << semestre.totalCoeff() << "</td>\n"
        << "      <td>" << semestre.totalEcts() << "</td>\n"
        << "    </tr>\n"
        << "    <!-- Fin Semestre " << semestre.numero() << " -->\n";
}

// La colonne Coeff. reste vide sur le total annuel : les coefficients sont propres à chaque semestre.
void ecrireLigneTotalFormation(const Maquette& maquette, std::ostream& out) {
    out << "    <!-- Total annuel de la formation -->\n"
        << "    <tr class=\"total\">\n"
        << "      <td colspan=\"" << COLONNES_LABEL_TOTAL << "\" class=\"intitule\">Total Formation</td>\n";
    ecrireCellulesHeures(maquette.totalHeures(), out);
    out << "      <td></td>\n"
        << "      <td>" << maquette.totalEcts() << "</td>\n"
        << "    </tr>\n";
}

// La colonne ECTS reste vide pour une ECUE car les crédits sont portés par l'UE composée parente.
void ecrireLigneECUE(const ECUE& ecue, std::ostream& out) {
    out << "    <tr class=\"ecue\">\n"
        << "      <td>" << AfficheurHTML::echapperHTML(ecue.code()) << "</td>\n"
        << "      <td class=\"intitule\">" << AfficheurHTML::echapperHTML(ecue.intitule()) << "</td>\n";
    ecrireCellulesHeures(ecue.heures(), out);
    out << "      <td>" << ecue.coeff() << "</td>\n"
        << "      <td></td>\n"
        << "    </tr>\n";
}

// Ligne visuelle de séparation entre deux alternatives d'une UE à choix (comme dans l'exemple du sujet).
void ecrireLigneSeparateurOU(std::ostream& out) {
    out << "    <tr class=\"ou\">\n"
        << "      <td></td>\n"
        << "      <td class=\"intitule\">OU</td>\n"
        << "      <td colspan=\"" << COLONNES_VIDES_SEPARATEUR_OU << "\"></td>\n"
        << "    </tr>\n";
}

} // namespace

void AfficheurHTML::afficher(const Maquette& maquette, std::ostream& out) const {
    const std::string titreEchappe = echapperHTML(maquette.intitule());

    ecrireEnteteDocument(titreEchappe, out);
    out << "  <!-- Tableau principal de la maquette de formation -->\n"
        << "  <table>\n";
    ecrireLigneFormation(titreEchappe, out);

    for (const Semestre& semestre : maquette.semestres()) {
        afficherSemestre(semestre, out);
    }

    ecrireLigneTotalFormation(maquette, out);
    out << "  </table>\n"
        << "</body>\n"
        << "</html>\n";
}

std::string AfficheurHTML::echapperHTML(const std::string& texte) {
    // Évite que des caractères spéciaux dans un intitulé cassent la structure HTML

    std::string resultat;
    resultat.reserve(texte.size());

    for (char caractere : texte) {
        switch (caractere) {
            case '&':
                resultat += "&amp;";
                break;
            case '<':
                resultat += "&lt;";
                break;
            case '>':
                resultat += "&gt;";
                break;
            case '"':
                resultat += "&quot;";
                break;
            default:
                resultat += caractere;
                break;
        }
    }
    return resultat;
}

void AfficheurHTML::afficherSemestre(const Semestre& semestre, std::ostream& out) const {
    ecrireEnteteSemestre(semestre.numero(), out);

    for (const auto& ue : semestre.ues()) {
        afficherUE(*ue, out);
    }

    ecrireLigneTotalSemestre(semestre, out);
}

void AfficheurHTML::afficherUE(const UE& ue, std::ostream& out) const {
    out << "    <!-- UE : " << echapperHTML(ue.code()) << " -->\n"
        << "    <tr class=\"ue\">\n"
        << "      <td>" << echapperHTML(ue.code()) << "</td>\n"
        << "      <td class=\"intitule\">" << echapperHTML(ue.intitule()) << "</td>\n";
    ecrireCellulesHeures(ue.heures(), out);
    out << "      <td>" << ue.coeff() << "</td>\n"
        << "      <td>" << ue.ects() << "</td>\n"
        << "    </tr>\n";

    // On identifie le sous-type concret ici afin de ne pas coupler les classes métier UE au HTML
    if (const auto* ueComposee = dynamic_cast<const UEComposee*>(&ue)) {
        out << "    <!-- ECUE composant l'UE " << echapperHTML(ue.code()) << " -->\n";
        for (const ECUE& ecue : ueComposee->ecues()) {
            ecrireLigneECUE(ecue, out);
        }
    } else if (const auto* ueChoix = dynamic_cast<const UEChoix*>(&ue)) {
        out << "    <!-- Alternatives de l'UE à choix " << echapperHTML(ue.code()) << " -->\n";
        const auto& alternatives = ueChoix->ues();
        for (std::size_t indice = 0; indice < alternatives.size(); ++indice) {
            if (indice > 0) {
                ecrireLigneSeparateurOU(out);
            }
            // Appel récursif : gère aussi une UE composée ou une autre UE à choix imbriquée.
            afficherUE(*alternatives[indice], out);
        }
    }
}
