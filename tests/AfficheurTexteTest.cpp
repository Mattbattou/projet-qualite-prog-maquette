#include "doctest.h"

#include <cstdio>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Afficheur.h"
#include "AfficheurTexte.h"
#include "ECUE.h"
#include "Heures.h"
#include "Maquette.h"
#include "UEChoix.h"
#include "UEComposee.h"
#include "UESimple.h"

namespace {

bool contient(const std::string& texte, const std::string& motif) {
    return texte.find(motif) != std::string::npos;
}

Maquette creerMaquetteVide() {
    return Maquette{"Licence Informatique Parcours MIAGE", 5};
}

Maquette creerMaquetteComplete() {
    Maquette maquette{"Licence Informatique Parcours MIAGE", 5};

    // Semestre 5 : une UE simple et une UE composée
    maquette.semestre(0).ajouterUE(std::make_unique<UESimple>(
        "INF5A", "Algorithmique", 6, 2.0, Heures{4, 12, 18, 10}));

    auto ueComposee = std::make_unique<UEComposee>(
        "INF5B", "Developpement internet", 8, 3.0);
    ueComposee->ajouterECUE(ECUE{"EC5B1", "Reseaux", 1.5, Heures{0, 9, 5, 0}});
    ueComposee->ajouterECUE(ECUE{"EC5B2", "Java", 1.5, Heures{0, 10, 0, 10}});
    maquette.semestre(0).ajouterUE(std::move(ueComposee));

    // Semestre 6 : une UE à choix contenant deux UE alternatives
    auto ueChoix = std::make_unique<UEChoix>("INF6C", "Langue vivante", 4, 1.5);
    ueChoix->ajouterUE(std::make_unique<UESimple>(
        "INF6C1", "Allemand", 4, 1.5, Heures{0, 0, 20, 0}));
    ueChoix->ajouterUE(std::make_unique<UESimple>(
        "INF6C2", "Espagnol", 4, 1.5, Heures{2, 0, 16, 4}));
    maquette.semestre(1).ajouterUE(std::move(ueChoix));

    return maquette;
}

} // namespace

TEST_CASE("[AfficheurTexte] Affichage d'une maquette vide") {
    const Maquette maquette = creerMaquetteVide();
    const AfficheurTexte afficheur;
    const std::string resultat = afficheur.formater(maquette);

    SUBCASE("Contient l'intitulé de la formation") {
        REQUIRE(contient(resultat, "Licence Informatique Parcours MIAGE"));
    }

    SUBCASE("Contient les deux semestres") {
        REQUIRE(contient(resultat, "Semestre 5"));
        REQUIRE(contient(resultat, "Semestre 6"));
    }

    SUBCASE("La méthode afficher écrit le même contenu dans un flux") {
        std::ostringstream oss;
        afficheur.afficher(maquette, oss);
        REQUIRE_EQ(oss.str(), resultat);
    }
}

TEST_CASE("[AfficheurTexte] Affichage d'une UE simple") {
    Maquette maquette = creerMaquetteVide();
    maquette.semestre(0).ajouterUE(std::make_unique<UESimple>(
        "INF5A", "Algorithmique", 6, 2.5, Heures{4, 12, 18, 10}));

    const AfficheurTexte afficheur;
    const std::string resultat = afficheur.formater(maquette);

    SUBCASE("Affiche le code et l'intitulé de l'UE") {
        REQUIRE(contient(resultat, "INF5A"));
        REQUIRE(contient(resultat, "Algorithmique"));
    }

    SUBCASE("Affiche les ECTS et le coefficient") {
        REQUIRE(contient(resultat, "6"));
        REQUIRE(contient(resultat, "2.5"));
    }

    SUBCASE("Affiche les volumes horaires CI, CM, TD et TP") {
        REQUIRE(contient(resultat, "4"));
        REQUIRE(contient(resultat, "12"));
        REQUIRE(contient(resultat, "18"));
        REQUIRE(contient(resultat, "10"));
    }
}

TEST_CASE("[AfficheurTexte] Affichage d'une UE composée et de ses ECUE") {
    const Maquette maquette = creerMaquetteComplete();
    const AfficheurTexte afficheur;
    const std::string resultat = afficheur.formater(maquette);

    SUBCASE("Affiche l'UE composée et ses heures cumulées") {
        REQUIRE(contient(resultat, "INF5B"));
        REQUIRE(contient(resultat, "Developpement internet"));
        // Somme CM = 9 + 10 = 19
        REQUIRE(contient(resultat, "19"));
    }

    SUBCASE("Affiche chaque ECUE contenue") {
        REQUIRE(contient(resultat, "EC5B1"));
        REQUIRE(contient(resultat, "Reseaux"));
        REQUIRE(contient(resultat, "EC5B2"));
        REQUIRE(contient(resultat, "Java"));
    }
}

TEST_CASE("[AfficheurTexte] Affichage d'une UE à choix") {
    const Maquette maquette = creerMaquetteComplete();
    const AfficheurTexte afficheur;
    const std::string resultat = afficheur.formater(maquette);

    SUBCASE("Affiche l'UE à choix et ses UE alternatives") {
        REQUIRE(contient(resultat, "INF6C"));
        REQUIRE(contient(resultat, "Langue vivante"));
        REQUIRE(contient(resultat, "INF6C1"));
        REQUIRE(contient(resultat, "Allemand"));
        REQUIRE(contient(resultat, "INF6C2"));
        REQUIRE(contient(resultat, "Espagnol"));
    }

    SUBCASE("Indique la notion de choix (OU) entre les alternatives") {
        REQUIRE(contient(resultat, "OU"));
    }
}

TEST_CASE("[AfficheurTexte] Utilisation polymorphe via Afficheur et sauvegarde fichier") {
    const Maquette maquette = creerMaquetteComplete();
    const AfficheurTexte afficheurConcret;
    const Afficheur& afficheur = afficheurConcret;

    SUBCASE("L'appel polymorphe via Afficheur::formater fonctionne") {
        const std::string resultat = afficheur.formater(maquette);
        REQUIRE(contient(resultat, "Licence Informatique Parcours MIAGE"));
        REQUIRE(contient(resultat, "INF5A"));
        REQUIRE(contient(resultat, "INF6C"));
    }

    SUBCASE("La sauvegarde dans un fichier écrit le contenu exact") {
        const std::string chemin = "test_sortie_afficheur_texte.txt";
        afficheur.sauvegarderDansFichier(maquette, chemin);

        std::ifstream fichier(chemin);
        REQUIRE(fichier.is_open());
        std::ostringstream contenu;
        contenu << fichier.rdbuf();
        fichier.close();
        std::remove(chemin.c_str());

        REQUIRE_EQ(contenu.str(), afficheur.formater(maquette));
    }

    SUBCASE("La sauvegarde vers un chemin invalide lève une exception") {
        REQUIRE_THROWS_AS(
            afficheur.sauvegarderDansFichier(maquette, "/dossier_inexistant_xyz/maquette.txt"),
            std::runtime_error);
    }
}
