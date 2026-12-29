#include "doctest.h"

#include <cstdio>
#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

#include "Afficheur.h"
#include "AfficheurHTML.h"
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

    // Semestre 5 : UE simple + UE composée
    maquette.semestre(0).ajouterUE(std::make_unique<UESimple>(
        "INF5A", "Algorithmique", 6, 2.0, Heures{4, 12, 18, 10}));

    auto ueComposee = std::make_unique<UEComposee>(
        "INF5B", "Developpement internet", 8, 3.0);
    ueComposee->ajouterECUE(ECUE{"EC5B1", "Reseaux", 1.5, Heures{0, 9, 5, 0}});
    ueComposee->ajouterECUE(ECUE{"EC5B2", "Java", 1.5, Heures{0, 10, 0, 10}});
    maquette.semestre(0).ajouterUE(std::move(ueComposee));

    // Semestre 6 : UE à choix
    auto ueChoix = std::make_unique<UEChoix>("INF6C", "Communication", 4, 2.8);
    ueChoix->ajouterUE(std::make_unique<UESimple>(
        "INF6C1", "Allemand", 4, 1.0, Heures{0, 0, 20, 0}));
    ueChoix->ajouterUE(std::make_unique<UESimple>(
        "INF6C2", "Allemand debutant", 4, 1.0, Heures{0, 0, 20, 0}));
    maquette.semestre(1).ajouterUE(std::move(ueChoix));

    return maquette;
}

} // namespace

TEST_CASE("[AfficheurHTML] Échappement des caractères spéciaux HTML") {
    SUBCASE("Une chaîne simple n'est pas modifiée") {
        REQUIRE_EQ(AfficheurHTML::echapperHTML("Algorithmique 101"), "Algorithmique 101");
    }

    SUBCASE("Les caractères &, <, >, et guillemets sont échappés") {
        REQUIRE_EQ(AfficheurHTML::echapperHTML("C++ & <HTML> \"test\""),
                   "C++ &amp; &lt;HTML&gt; &quot;test&quot;");
    }
}

TEST_CASE("[AfficheurHTML] Structure du document HTML sur une maquette vide") {
    const Maquette maquette = creerMaquetteVide();
    const AfficheurHTML afficheur;
    const std::string html = afficheur.formater(maquette);

    SUBCASE("Produit un document HTML5 valide") {
        REQUIRE(contient(html, "<!DOCTYPE html>"));
        REQUIRE(contient(html, "<html"));
        REQUIRE(contient(html, "</html>"));
        REQUIRE(contient(html, "<head>"));
        REQUIRE(contient(html, "</head>"));
        REQUIRE(contient(html, "UTF-8"));
        REQUIRE(contient(html, "<body>"));
        REQUIRE(contient(html, "</body>"));
    }

    SUBCASE("Contient un tableau <table> avec la formation et les deux semestres") {
        REQUIRE(contient(html, "<table"));
        REQUIRE(contient(html, "</table>"));
        REQUIRE(contient(html, "Licence Informatique Parcours MIAGE"));
        REQUIRE(contient(html, "Semestre 5"));
        REQUIRE(contient(html, "Semestre 6"));
    }

    SUBCASE("Contient les en-têtes de colonnes attendus") {
        REQUIRE(contient(html, "<th"));
        REQUIRE(contient(html, "CI"));
        REQUIRE(contient(html, "CM"));
        REQUIRE(contient(html, "TD"));
        REQUIRE(contient(html, "TP"));
        REQUIRE(contient(html, "Coeff"));
        REQUIRE(contient(html, "ECTS"));
    }
}

TEST_CASE("[AfficheurHTML] Rendu d'une maquette complète (UE simple, composée et à choix)") {
    const Maquette maquette = creerMaquetteComplete();
    const AfficheurHTML afficheur;
    const std::string html = afficheur.formater(maquette);

    SUBCASE("Contient l'UE simple dans des cellules <td>") {
        REQUIRE(contient(html, "<td"));
        REQUIRE(contient(html, "INF5A"));
        REQUIRE(contient(html, "Algorithmique"));
    }

    SUBCASE("Contient l'UE composée et ses ECUE") {
        REQUIRE(contient(html, "INF5B"));
        REQUIRE(contient(html, "Developpement internet"));
        REQUIRE(contient(html, "EC5B1"));
        REQUIRE(contient(html, "Reseaux"));
        REQUIRE(contient(html, "EC5B2"));
        REQUIRE(contient(html, "Java"));
    }

    SUBCASE("Contient l'UE à choix, ses alternatives et le séparateur OU") {
        REQUIRE(contient(html, "INF6C"));
        REQUIRE(contient(html, "Communication"));
        REQUIRE(contient(html, "INF6C1"));
        REQUIRE(contient(html, "Allemand"));
        REQUIRE(contient(html, "INF6C2"));
        REQUIRE(contient(html, "Allemand debutant"));
        REQUIRE(contient(html, "OU"));
    }

    SUBCASE("Contient les totaux du semestre 5 (31h CM, 14 ECTS)") {
        // S5 CM = 12 + (9 + 10) = 31 ; S5 ECTS = 6 + 8 = 14
        REQUIRE(contient(html, "31"));
        REQUIRE(contient(html, "14"));
    }
}

TEST_CASE("[AfficheurHTML] Sécurité HTML : échappement des intitulés dans le tableau") {
    Maquette maquette{"Licence <Info> & \"MIAGE\"", 5};
    maquette.semestre(0).ajouterUE(std::make_unique<UESimple>(
        "UE1", "C++ & <Templates>", 5, 2.0, Heures{0, 10, 10, 10}));

    const AfficheurHTML afficheur;
    const std::string html = afficheur.formater(maquette);

    REQUIRE(contient(html, "Licence &lt;Info&gt; &amp; &quot;MIAGE&quot;"));
    REQUIRE(contient(html, "C++ &amp; &lt;Templates&gt;"));
    REQUIRE_FALSE(contient(html, "<Templates>"));
}

TEST_CASE("[AfficheurHTML] Sauvegarde d'une page HTML dans un fichier") {
    const Maquette maquette = creerMaquetteComplete();
    const AfficheurHTML afficheurConcret;
    const Afficheur& afficheur = afficheurConcret;

    const std::string chemin = "test_sortie_afficheur_html.html";
    afficheur.sauvegarderDansFichier(maquette, chemin);

    std::ifstream fichier(chemin);
    REQUIRE(fichier.is_open());
    std::ostringstream contenu;
    contenu << fichier.rdbuf();
    fichier.close();
    std::remove(chemin.c_str());

    REQUIRE_EQ(contenu.str(), afficheur.formater(maquette));
    REQUIRE(contient(contenu.str(), "<!DOCTYPE html>"));
}
