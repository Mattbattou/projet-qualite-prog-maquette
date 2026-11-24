#include "doctest.h"

#include <memory>
#include <stdexcept>
#include <string>

#include "ECUE.h"
#include "Heures.h"
#include "UE.h"
#include "UEComposee.h"

namespace {

const std::string CODE {"INF3B"};
const std::string INTITULE {"Génie logiciel"};
const int ECTS {6};
const double COEFF {2.0};

const std::string CODE_COURS {"INF3B1"};
const std::string INTITULE_COURS {"Conception objet"};
const Heures HEURES_COURS {0, 12, 12, 0};

const std::string CODE_PROJET {"INF3B2"};
const std::string INTITULE_PROJET {"Projet"};
const Heures HEURES_PROJET {0, 0, 6, 24};

const double COEFF_ECUE {1.0};
const Heures HEURES_COURS_ET_PROJET {0, 12, 18, 24};
const Heures AUTRES_HEURES {2, 4, 6, 8};
const std::string CODE_ABSENT {"INF9Z9"};

ECUE uneECUEDeCours() {
    return ECUE{CODE_COURS, INTITULE_COURS, COEFF_ECUE, HEURES_COURS};
}

ECUE uneECUEDeProjet() {
    return ECUE{CODE_PROJET, INTITULE_PROJET, COEFF_ECUE, HEURES_PROJET};
}

UEComposee uneUEComposeeVide() {
    return UEComposee{CODE, INTITULE, ECTS, COEFF};
}

UEComposee uneUEComposeeAvecUnCoursEtUnProjet() {
    UEComposee ue {uneUEComposeeVide()};
    ue.ajouterECUE(uneECUEDeCours());
    ue.ajouterECUE(uneECUEDeProjet());
    return ue;
}

}  // namespace

TEST_CASE("[UEComposee] Une UE composée est bien construite") {
    SUBCASE("Le code donné à la construction est conservé") {
        UEComposee ue {CODE, INTITULE, ECTS, COEFF};
        std::string code {ue.code()};
        REQUIRE(code == CODE);
    }
    SUBCASE("Une UE composée neuve ne contient aucune ECUE") {
        UEComposee ue {uneUEComposeeVide()};
        bool aucuneECUE {ue.ecues().empty()};
        REQUIRE(aucuneECUE);
    }
}

TEST_CASE("[UEComposee] Les heures d'une UE composée sont la somme de celles de ses ECUE") {
    UEComposee ue {uneUEComposeeVide()};

    SUBCASE("Sans ECUE, une UE composée a 0 h") {
        Heures heures {ue.heures()};
        REQUIRE(heures == Heures{});
    }
    SUBCASE("Avec une seule ECUE, les heures sont celles de l'ECUE") {
        ue.ajouterECUE(uneECUEDeCours());
        Heures heures {ue.heures()};
        REQUIRE(heures == HEURES_COURS);
    }
    SUBCASE("Avec plusieurs ECUE, les heures sont additionnées type par type") {
        ue.ajouterECUE(uneECUEDeCours());
        ue.ajouterECUE(uneECUEDeProjet());
        Heures heures {ue.heures()};
        REQUIRE(heures == HEURES_COURS_ET_PROJET);
    }
    SUBCASE("Supprimer une ECUE retire ses heures du total") {
        ue.ajouterECUE(uneECUEDeCours());
        ue.ajouterECUE(uneECUEDeProjet());
        ue.supprimerECUE(CODE_PROJET);
        Heures heures {ue.heures()};
        REQUIRE(heures == HEURES_COURS);
    }
    SUBCASE("Modifier les heures d'une ECUE met à jour le total") {
        ue.ajouterECUE(uneECUEDeCours());
        ue.ecue(CODE_COURS).setHeures(AUTRES_HEURES);
        Heures heures {ue.heures()};
        REQUIRE(heures == AUTRES_HEURES);
    }
}

TEST_CASE("[UEComposee] L'ajout d'ECUE est correct") {
    UEComposee ue {uneUEComposeeVide()};

    SUBCASE("Ajouter une ECUE augmente le nombre d'ECUE de un") {
        auto ancienNombre {ue.ecues().size()};
        ue.ajouterECUE(uneECUEDeCours());
        auto nouveauNombre {ue.ecues().size()};
        REQUIRE(nouveauNombre == ancienNombre + 1);
    }
    SUBCASE("Les ECUE sont conservées dans l'ordre d'ajout") {
        ue.ajouterECUE(uneECUEDeCours());
        ue.ajouterECUE(uneECUEDeProjet());
        std::string codeDeLaPremiere {ue.ecues().front().code()};
        std::string codeDeLaDerniere {ue.ecues().back().code()};
        REQUIRE(codeDeLaPremiere == CODE_COURS);
        REQUIRE(codeDeLaDerniere == CODE_PROJET);
    }
    SUBCASE("Ajouter une ECUE dont le code existe déjà est refusé") {
        ue.ajouterECUE(uneECUEDeCours());
        REQUIRE_THROWS_AS(ue.ajouterECUE(uneECUEDeCours()), std::invalid_argument);
    }
    SUBCASE("Une ECUE refusée n'est pas ajoutée") {
        ue.ajouterECUE(uneECUEDeCours());
        auto ancienNombre {ue.ecues().size()};
        CHECK_THROWS(ue.ajouterECUE(uneECUEDeCours()));
        auto nouveauNombre {ue.ecues().size()};
        REQUIRE(nouveauNombre == ancienNombre);
    }
}

TEST_CASE("[UEComposee] La suppression d'ECUE est correcte") {
    UEComposee ue {uneUEComposeeAvecUnCoursEtUnProjet()};

    SUBCASE("Supprimer une ECUE présente renvoie vrai") {
        bool supprimee {ue.supprimerECUE(CODE_COURS)};
        REQUIRE(supprimee);
    }
    SUBCASE("Supprimer une ECUE diminue le nombre d'ECUE de un") {
        auto ancienNombre {ue.ecues().size()};
        ue.supprimerECUE(CODE_COURS);
        auto nouveauNombre {ue.ecues().size()};
        REQUIRE(nouveauNombre == ancienNombre - 1);
    }
    SUBCASE("Une ECUE supprimée n'est plus accessible") {
        ue.supprimerECUE(CODE_COURS);
        REQUIRE_THROWS_AS(ue.ecue(CODE_COURS), std::out_of_range);
    }
    SUBCASE("Supprimer un code absent renvoie faux") {
        bool supprimee {ue.supprimerECUE(CODE_ABSENT)};
        REQUIRE_FALSE(supprimee);
    }
    SUBCASE("Supprimer un code absent ne change pas le nombre d'ECUE") {
        auto ancienNombre {ue.ecues().size()};
        ue.supprimerECUE(CODE_ABSENT);
        auto nouveauNombre {ue.ecues().size()};
        REQUIRE(nouveauNombre == ancienNombre);
    }
}

TEST_CASE("[UEComposee] L'accès à une ECUE par son code est correct") {
    UEComposee ue {uneUEComposeeAvecUnCoursEtUnProjet()};

    SUBCASE("On obtient l'ECUE qui porte le code demandé") {
        std::string intitule {ue.ecue(CODE_PROJET).intitule()};
        REQUIRE(intitule == INTITULE_PROJET);
    }
    SUBCASE("On obtient l'ECUE demandée sur une UE composée constante") {
        const UEComposee& ueConstante {ue};
        std::string intitule {ueConstante.ecue(CODE_PROJET).intitule()};
        REQUIRE(intitule == INTITULE_PROJET);
    }
    SUBCASE("Un code absent est refusé") {
        REQUIRE_THROWS_AS(ue.ecue(CODE_ABSENT), std::out_of_range);
    }
    SUBCASE("Un code absent est refusé sur une UE composée constante") {
        const UEComposee& ueConstante {ue};
        REQUIRE_THROWS_AS(ueConstante.ecue(CODE_ABSENT), std::out_of_range);
    }
}

TEST_CASE("[UEComposee] Le clone d'une UE composée est une copie indépendante") {
    UEComposee ue {uneUEComposeeAvecUnCoursEtUnProjet()};
    std::unique_ptr<UE> clone {ue.clone()};

    SUBCASE("Le clone a le même code que l'original") {
        std::string code {clone->code()};
        REQUIRE(code == CODE);
    }
    SUBCASE("Le clone a les mêmes heures que l'original") {
        Heures heures {clone->heures()};
        REQUIRE(heures == HEURES_COURS_ET_PROJET);
    }
    SUBCASE("Supprimer une ECUE de l'original ne modifie pas le clone") {
        ue.supprimerECUE(CODE_PROJET);
        Heures heuresDuClone {clone->heures()};
        REQUIRE(heuresDuClone == HEURES_COURS_ET_PROJET);
    }
}
