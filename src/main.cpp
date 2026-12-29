#include <cstddef>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

#include "Afficheur.h"
#include "AfficheurHTML.h"
#include "AfficheurTexte.h"
#include "ECUE.h"
#include "Heures.h"
#include "Maquette.h"
#include "UEChoix.h"
#include "UEComposee.h"
#include "UESimple.h"

namespace {

constexpr int CHOIX_QUITTER {0};
constexpr int CHOIX_AFFICHER_TEXTE {1};
constexpr int CHOIX_EXPORTER_HTML {2};
constexpr int CHOIX_AJOUTER_UE {3};
constexpr int CHOIX_SUPPRIMER_UE {4};

constexpr std::size_t INDICE_PREMIER_SEMESTRE {0};
constexpr std::size_t INDICE_SECOND_SEMESTRE {1};
constexpr int PREMIER_SEMESTRE_L3 {5};

void viderLigneEntree() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void remplirSemestre5Exemple(Semestre& semestre5) {
    semestre5.ajouterUE(std::make_unique<UESimple>(
        "INF5A", "Qualite de programmation", 6, 4.0, Heures{0, 12, 18, 18}));

    auto ueBDD = std::make_unique<UEComposee>("INF5B", "Bases de donnees et Systemes", 8, 6.0);
    ueBDD->ajouterECUE(ECUE{"EC5B1", "Bases de donnees avancees", 3.0, Heures{0, 12, 12, 12}});
    ueBDD->ajouterECUE(ECUE{"EC5B2", "Systemes d'exploitation", 3.0, Heures{0, 10, 10, 10}});
    semestre5.ajouterUE(std::move(ueBDD));
}

void remplirSemestre6Exemple(Semestre& semestre6) {
    auto ueDevWeb = std::make_unique<UEComposee>("INF6A", "UE Developpement internet", 8, 10.0);
    ueDevWeb->ajouterECUE(ECUE{"EC6A1", "Ecue Develop. de sites web dynamiques", 3.0, Heures{0, 12, 0, 18}});
    ueDevWeb->ajouterECUE(ECUE{"EC6A2", "Ecue Reseaux", 2.0, Heures{0, 9, 5, 0}});
    ueDevWeb->ajouterECUE(ECUE{"EC6A3", "Ecue Java", 3.0, Heures{0, 10, 0, 10}});
    ueDevWeb->ajouterECUE(ECUE{"EC6A4", "Ecue Programmation smartphone", 2.0, Heures{0, 0, 12, 8}});
    semestre6.ajouterUE(std::move(ueDevWeb));

    auto ueGraphes = std::make_unique<UEComposee>("INF6B", "UE Graphes", 5, 4.0);
    ueGraphes->ajouterECUE(ECUE{"EC6B1", "Ecue Graphes Algo", 3.0, Heures{0, 10, 20, 0}});
    ueGraphes->ajouterECUE(ECUE{"EC6B2", "Ecue Projet (suivi : 1h td/etudiant)", 1.0, Heures{0, 2, 0, 0}});
    semestre6.ajouterUE(std::move(ueGraphes));

    auto ueGestion = std::make_unique<UEComposee>("INF6C", "UE Gestion et organisation", 8, 6.5);
    ueGestion->ajouterECUE(ECUE{"EC6C1", "ECUE Techniques financieres et comptables", 2.5, Heures{0, 15, 15, 0}});
    ueGestion->ajouterECUE(ECUE{"EC6C2", "Ecue Theorie des organisations", 2.0, Heures{0, 30, 0, 0}});
    ueGestion->ajouterECUE(ECUE{"EC6C3", "Ecue Initiation au droit", 2.0, Heures{0, 16, 0, 0}});
    semestre6.ajouterUE(std::move(ueGestion));

    semestre6.ajouterUE(std::make_unique<UESimple>(
        "INF6D", "UE Stage", 7, 6.0, Heures{0, 0, 0, 0}));

    auto ueLangue = std::make_unique<UEChoix>("INF6E", "UE Communication (Allemand au choix)", 4, 2.8);
    ueLangue->ajouterUE(std::make_unique<UESimple>(
        "INF6E1", "Ecue Allemand", 4, 1.0, Heures{0, 0, 20, 0}));
    ueLangue->ajouterUE(std::make_unique<UESimple>(
        "INF6E2", "Ecue Allemand debutant", 4, 1.0, Heures{0, 0, 20, 0}));
    semestre6.ajouterUE(std::move(ueLangue));
}

Maquette creerMaquetteExemple() {
    Maquette maquette{"Licence Informatique Parcours MIAGE", PREMIER_SEMESTRE_L3};
    remplirSemestre5Exemple(maquette.semestre(INDICE_PREMIER_SEMESTRE));
    remplirSemestre6Exemple(maquette.semestre(INDICE_SECOND_SEMESTRE));
    return maquette;
}

std::size_t demanderIndiceSemestre(const Maquette& maquette) {
    std::cout << "Choisir le semestre (0 = Semestre "
              << maquette.semestre(INDICE_PREMIER_SEMESTRE).numero()
              << ", 1 = Semestre "
              << maquette.semestre(INDICE_SECOND_SEMESTRE).numero() << ") : ";
    std::size_t indiceSemestre = INDICE_PREMIER_SEMESTRE;
    std::cin >> indiceSemestre;
    viderLigneEntree();
    return indiceSemestre;
}

void exporterMaquetteHTML(const Maquette& maquette, const Afficheur& afficheurHTML) {
    std::string chemin;
    std::cout << "Chemin du fichier HTML (defaut: maquette.html) : ";
    std::getline(std::cin, chemin);
    if (chemin.empty()) {
        chemin = "maquette.html";
    }
    afficheurHTML.sauvegarderDansFichier(maquette, chemin);
    std::cout << "Page HTML enregistree dans : " << chemin << '\n';
}

void ajouterUESimpleInteractive(Maquette& maquette) {
    const std::size_t indiceSemestre = demanderIndiceSemestre(maquette);
    std::string code;
    std::string intitule;
    int ects = 0;
    double coeff = 1.0;
    Heures heures{};

    std::cout << "Code de l'UE : ";
    std::getline(std::cin, code);
    std::cout << "Intitule : ";
    std::getline(std::cin, intitule);
    std::cout << "ECTS : ";
    std::cin >> ects;
    std::cout << "Coefficient : ";
    std::cin >> coeff;
    std::cout << "Heures (CI CM TD TP) : ";
    std::cin >> heures.ci >> heures.cm >> heures.td >> heures.tp;
    viderLigneEntree();

    maquette.semestre(indiceSemestre).ajouterUE(
        std::make_unique<UESimple>(code, intitule, ects, coeff, heures));
    std::cout << "UE ajoutee avec succes.\n";
}

void supprimerUEInteractive(Maquette& maquette) {
    const std::size_t indiceSemestre = demanderIndiceSemestre(maquette);
    std::string code;
    std::cout << "Code de l'UE a supprimer : ";
    std::getline(std::cin, code);

    if (maquette.semestre(indiceSemestre).supprimerUE(code)) {
        std::cout << "UE supprimee.\n";
    } else {
        std::cout << "Aucune UE avec le code '" << code << "' dans ce semestre.\n";
    }
}

void executerActionMenu(int choix, Maquette& maquette,
                        const Afficheur& afficheurTexte,
                        const Afficheur& afficheurHTML) {
    switch (choix) {
        case CHOIX_AFFICHER_TEXTE:
            std::cout << '\n';
            afficheurTexte.afficher(maquette, std::cout);
            break;
        case CHOIX_EXPORTER_HTML:
            exporterMaquetteHTML(maquette, afficheurHTML);
            break;
        case CHOIX_AJOUTER_UE:
            ajouterUESimpleInteractive(maquette);
            break;
        case CHOIX_SUPPRIMER_UE:
            supprimerUEInteractive(maquette);
            break;
        case CHOIX_QUITTER:
            std::cout << "Au revoir.\n";
            break;
        default:
            std::cout << "Choix invalide.\n";
            break;
    }
}

// Séparation de la gestion des erreurs et du traitement métier (cours Qualité de programmation).
void traiterChoixAvecGestionErreurs(int choix, Maquette& maquette,
                                     const Afficheur& afficheurTexte,
                                     const Afficheur& afficheurHTML) {
    try {
        executerActionMenu(choix, maquette, afficheurTexte, afficheurHTML);
    } catch (const std::exception& erreur) {
        std::cerr << "Erreur : " << erreur.what() << '\n';
    }
}

void afficherMenu() {
    std::cout << "\n=== Gestion de la maquette d'une formation ===\n"
              << CHOIX_AFFICHER_TEXTE << ". Afficher la maquette (texte simple)\n"
              << CHOIX_EXPORTER_HTML << ". Exporter la maquette en HTML\n"
              << CHOIX_AJOUTER_UE << ". Ajouter une UE simple\n"
              << CHOIX_SUPPRIMER_UE << ". Supprimer une UE\n"
              << CHOIX_QUITTER << ". Quitter\n"
              << "Votre choix : ";
}

} // namespace

int main() {
    Maquette maquette = creerMaquetteExemple();
    const AfficheurTexte afficheurTexte;
    const AfficheurHTML afficheurHTML;

    int choix = -1;
    while (choix != CHOIX_QUITTER) {
        afficherMenu();
        if (!(std::cin >> choix)) {
            break;
        }
        viderLigneEntree();
        traiterChoixAvecGestionErreurs(choix, maquette, afficheurTexte, afficheurHTML);
    }

    return 0;
}
