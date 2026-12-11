#include "doctest.h"

#include <memory>
#include <stdexcept>
#include <string>

#include "ECUE.h"
#include "Heures.h"
#include "Semestre.h"
#include "UE.h"
#include "UEChoix.h"
#include "UEComposee.h"
#include "UESimple.h"


// Preparation des tests


const int NUMERO {5};
const int AUTRE_NUMERO {6};

const std::string CODE_SIMPLE {"INF5A"};
const std::string INTITULE_SIMPLE {"Algorithmique"};
const int ECTS_SIMPLE {6};
const double COEFF_SIMPLE {2.5};
const Heures HEURES_SIMPLE {0, 12, 18, 12};

const std::string CODE_COMPOSEE {"INF5B"};
const std::string INTITULE_COMPOSEE {"Développement web"};
const int ECTS_COMPOSEE {4};
const double COEFF_COMPOSEE {1.5};
const std::string CODE_ECUE_1 {"INF5B1"};
const std::string INTITULE_ECUE_1 {"HTML et CSS"};
const Heures HEURES_ECUE_1 {4, 6, 4, 0};
const std::string CODE_ECUE_2 {"INF5B2"};
const std::string INTITULE_ECUE_2 {"JavaScript"};
const Heures HEURES_ECUE_2 {0, 4, 4, 6};
const double COEFF_ECUE {1.0};

const std::string CODE_CHOIX {"INF5C"};
const std::string INTITULE_CHOIX {"Langue vivante"};
const int ECTS_CHOIX {2};
const double COEFF_CHOIX {1.0};
const std::string CODE_OPT_A {"INF5C1"};
const std::string INTITULE_OPT_A {"Allemand"};
const Heures HEURES_OPT_A {0, 0, 20, 0};
const std::string CODE_OPT_B {"INF5C2"};
const std::string INTITULE_OPT_B {"Espagnol"};
const Heures HEURES_OPT_B {0, 4, 16, 4};
const double COEFF_OPT {1.0};

const Heures HEURES_SIMPLE_ET_COMPOSEE {4, 22, 26, 18};
const Heures HEURES_TROIS_UE {4, 26, 46, 22};

const std::string CODE_ABSENT {"INF9Z9"};

std::unique_ptr<UE> uneUESimple() {
    return std::make_unique<UESimple>(CODE_SIMPLE, INTITULE_SIMPLE, ECTS_SIMPLE,
                                      COEFF_SIMPLE, HEURES_SIMPLE);
}

std::unique_ptr<UE> uneUEComposee() {
    auto ue {std::make_unique<UEComposee>(CODE_COMPOSEE, INTITULE_COMPOSEE,
                                          ECTS_COMPOSEE, COEFF_COMPOSEE)};
    ue->ajouterECUE(ECUE{CODE_ECUE_1, INTITULE_ECUE_1, COEFF_ECUE, HEURES_ECUE_1});
    ue->ajouterECUE(ECUE{CODE_ECUE_2, INTITULE_ECUE_2, COEFF_ECUE, HEURES_ECUE_2});
    return ue;
}

std::unique_ptr<UE> uneUEChoix() {
    auto ue {std::make_unique<UEChoix>(CODE_CHOIX, INTITULE_CHOIX,
                                       ECTS_CHOIX, COEFF_CHOIX)};
    ue->ajouterUE(std::make_unique<UESimple>(CODE_OPT_A, INTITULE_OPT_A, ECTS_CHOIX,
                                             COEFF_OPT, HEURES_OPT_A));
    ue->ajouterUE(std::make_unique<UESimple>(CODE_OPT_B, INTITULE_OPT_B, ECTS_CHOIX,
                                             COEFF_OPT, HEURES_OPT_B));
    return ue;
}

Semestre unSemestreVide() {
    return Semestre{NUMERO};
}

Semestre unSemestreAvecDeuxUE() {
    Semestre semestre {unSemestreVide()};
    semestre.ajouterUE(uneUESimple());
    semestre.ajouterUE(uneUEComposee());
    return semestre;
}

Semestre unSemestreAvecTroisTypesDUE() {
    Semestre semestre {unSemestreAvecDeuxUE()};
    semestre.ajouterUE(uneUEChoix());
    return semestre;
}

// Fin de la preparation des tests



// Debut des tests


TEST_CASE("[Semestre] Un semestre est bien construit") {
    SUBCASE("Le numéro donné à la construction est conservé") {
        Semestre semestre {NUMERO};
        int numero {semestre.numero()};
        REQUIRE_EQ(numero, NUMERO);
    }
    SUBCASE("Un nouveau semestre ne contient aucune UE") {
        Semestre semestre {unSemestreVide()};
        bool aucuneUE {semestre.ues().empty()};
        REQUIRE(aucuneUE);
    }
}

TEST_CASE("[Semestre] Les totaux d'un semestre sont les sommes de ceux de ses UE") {
    SUBCASE("Un semestre vide a 0 h") {
        Semestre semestre {unSemestreVide()};
        Heures heures {semestre.totalHeures()};
        REQUIRE_EQ(heures, Heures{});
    }
    SUBCASE("Un semestre vide a 0 ECTS") {
        Semestre semestre {unSemestreVide()};
        int ects {semestre.totalEcts()};
        REQUIRE_EQ(ects, 0);
    }
    SUBCASE("Un semestre vide a un coefficient total nul") {
        Semestre semestre {unSemestreVide()};
        double coeff {semestre.totalCoeff()};
        REQUIRE_EQ(coeff, doctest::Approx(0.0));
    }
    SUBCASE("Le total d'heures additionne les heures de tous les types d'UE") {
        Semestre semestre {unSemestreAvecTroisTypesDUE()};
        Heures heures {semestre.totalHeures()};
        REQUIRE_EQ(heures, HEURES_TROIS_UE);
    }
    SUBCASE("Le total d'ECTS additionne les ECTS des UE") {
        Semestre semestre {unSemestreAvecTroisTypesDUE()};
        int ects {semestre.totalEcts()};
        REQUIRE_EQ(ects, ECTS_SIMPLE + ECTS_COMPOSEE + ECTS_CHOIX);
    }
    SUBCASE("Le total de coefficients additionne les coefficients des UE") {
        Semestre semestre {unSemestreAvecTroisTypesDUE()};
        double coeff {semestre.totalCoeff()};
        REQUIRE_EQ(coeff, doctest::Approx(COEFF_SIMPLE + COEFF_COMPOSEE + COEFF_CHOIX));
    }
    SUBCASE("Supprimer une UE retire ses heures du total") {
        Semestre semestre {unSemestreAvecTroisTypesDUE()};
        semestre.supprimerUE(CODE_CHOIX);
        Heures heures {semestre.totalHeures()};
        REQUIRE_EQ(heures, HEURES_SIMPLE_ET_COMPOSEE);
    }
}

TEST_CASE("[Semestre] L'ajout d'UE est correct") {
    Semestre semestre {unSemestreVide()};

    SUBCASE("Ajouter une UE augmente le nombre d'UE de un") {
        auto ancienNombre {semestre.ues().size()};
        semestre.ajouterUE(uneUESimple());
        auto nouveauNombre {semestre.ues().size()};
        REQUIRE_EQ(nouveauNombre, ancienNombre + 1);
    }
    SUBCASE("Les UE sont conservées dans l'ordre d'ajout") {
        semestre.ajouterUE(uneUESimple());
        semestre.ajouterUE(uneUEComposee());
        std::string codeDeLaPremiere {semestre.ues().front()->code()};
        std::string codeDeLaDerniere {semestre.ues().back()->code()};
        REQUIRE_EQ(codeDeLaPremiere, CODE_SIMPLE);
        REQUIRE_EQ(codeDeLaDerniere, CODE_COMPOSEE);
    }
    SUBCASE("Ajouter un pointeur nul est refusé") {
        REQUIRE_THROWS_AS(semestre.ajouterUE(nullptr), std::invalid_argument);
    }
    SUBCASE("Ajouter une UE dont le code existe déjà est refusé") {
        semestre.ajouterUE(uneUESimple());
        REQUIRE_THROWS_AS(semestre.ajouterUE(uneUESimple()), std::invalid_argument);
    }
    SUBCASE("Une UE refusée n'est pas ajoutée") {
        semestre.ajouterUE(uneUESimple());
        auto ancienNombre {semestre.ues().size()};
        CHECK_THROWS(semestre.ajouterUE(uneUESimple()));
        auto nouveauNombre {semestre.ues().size()};
        REQUIRE_EQ(nouveauNombre, ancienNombre);
    }
}

TEST_CASE("[Semestre] La suppression d'UE est correcte") {
    Semestre semestre {unSemestreAvecDeuxUE()};

    SUBCASE("Supprimer une UE présente renvoie vrai") {
        bool supprimee {semestre.supprimerUE(CODE_SIMPLE)};
        REQUIRE(supprimee);
    }
    SUBCASE("Supprimer une UE diminue le nombre d'UE de un") {
        auto ancienNombre {semestre.ues().size()};
        semestre.supprimerUE(CODE_SIMPLE);
        auto nouveauNombre {semestre.ues().size()};
        REQUIRE(nouveauNombre == ancienNombre - 1);
    }
    SUBCASE("Une UE supprimée n'est plus accessible") {
        semestre.supprimerUE(CODE_SIMPLE);
        REQUIRE_THROWS_AS(semestre.ue(CODE_SIMPLE), std::out_of_range);
    }
    SUBCASE("Supprimer un code absent renvoie faux") {
        bool supprimee {semestre.supprimerUE(CODE_ABSENT)};
        REQUIRE_FALSE(supprimee);
    }
    SUBCASE("Supprimer un code absent ne change pas le nombre d'UE") {
        auto ancienNombre {semestre.ues().size()};
        semestre.supprimerUE(CODE_ABSENT);
        auto nouveauNombre {semestre.ues().size()};
        REQUIRE(nouveauNombre == ancienNombre);
    }
}

TEST_CASE("[Semestre] L'accès à une UE par son code est correct") {
    Semestre semestre {unSemestreAvecDeuxUE()};

    SUBCASE("On obtient l'UE qui porte le code demandé") {
        std::string intitule {semestre.ue(CODE_COMPOSEE).intitule()};
        REQUIRE(intitule == INTITULE_COMPOSEE);
    }
    SUBCASE("On obtient l'UE demandée sur un semestre constant") {
        const Semestre& semestreConstant {semestre};
        std::string intitule {semestreConstant.ue(CODE_COMPOSEE).intitule()};
        REQUIRE(intitule == INTITULE_COMPOSEE);
    }
    SUBCASE("Un code absent est refusé") {
        REQUIRE_THROWS_AS(semestre.ue(CODE_ABSENT), std::out_of_range);
    }
    SUBCASE("Un code absent est refusé sur un semestre constant") {
        const Semestre& semestreConstant {semestre};
        REQUIRE_THROWS_AS(semestreConstant.ue(CODE_ABSENT), std::out_of_range);
    }
}

TEST_CASE("[Semestre] La copie d'un semestre est indépendante") {
    Semestre semestre {unSemestreAvecDeuxUE()};

    SUBCASE("Le constructeur par copie conserve le numéro du semestre") {
        Semestre copie {semestre};
        int numero {copie.numero()};
        REQUIRE(numero == NUMERO);
    }
    SUBCASE("Le constructeur par copie produit une copie indépendante") {
        auto nombreInitial {semestre.ues().size()};
        Semestre copie {semestre};
        semestre.supprimerUE(CODE_COMPOSEE);
        auto nombreDansLaCopie {copie.ues().size()};
        REQUIRE(nombreDansLaCopie == nombreInitial);
    }
    SUBCASE("L'affectation par copie recopie le numéro du semestre") {
        Semestre copie {AUTRE_NUMERO};
        copie = semestre;
        int numero {copie.numero()};
        REQUIRE(numero == NUMERO);
    }
    SUBCASE("L'affectation par copie produit une copie indépendante") {
        auto nombreInitial {semestre.ues().size()};
        Semestre copie {AUTRE_NUMERO};
        copie = semestre;
        semestre.supprimerUE(CODE_COMPOSEE);
        auto nombreDansLaCopie {copie.ues().size()};
        REQUIRE(nombreDansLaCopie == nombreInitial);
    }
    SUBCASE("L'auto-affectation laisse le semestre intact") {
        auto nombreInitial {semestre.ues().size()};
        Semestre& memeSemestre {semestre};
        semestre = memeSemestre;
        auto nombreApres {semestre.ues().size()};
        REQUIRE(nombreApres == nombreInitial);
    }
}
