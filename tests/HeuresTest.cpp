#include "doctest.h"

#include "Heures.h"

namespace {

const int CI {2};
const int CM {10};
const int TD {12};
const int TP {8};

const int AUTRE_CI {1};
const int AUTRE_CM {2};
const int AUTRE_TD {3};
const int AUTRE_TP {4};

const int HEURE_NEGATIVE {-1};

void lesHeuresSontExactement(const Heures& heures, int ci, int cm, int td, int tp) {
    REQUIRE(heures.ci == ci);
    REQUIRE(heures.cm == cm);
    REQUIRE(heures.td == td);
    REQUIRE(heures.tp == tp);
}

}  // namespace

TEST_CASE("[Heures] Les heures sont bien construites") {
    SUBCASE("Par défaut, toutes les heures sont nulles") {
        Heures heures {};
        lesHeuresSontExactement(heures, 0, 0, 0, 0);
    }
    SUBCASE("Les heures données à la construction sont conservées") {
        Heures heures {CI, CM, TD, TP};
        lesHeuresSontExactement(heures, CI, CM, TD, TP);
    }
}

TEST_CASE("[Heures] Le total est la somme des quatre types d'heures") {
    SUBCASE("Des heures nulles ont un total nul") {
        Heures heures {};
        int total {heures.total()};
        REQUIRE(total == 0);
    }
    SUBCASE("Le total additionne les CI, CM, TD et TP") {
        Heures heures {CI, CM, TD, TP};
        int total {heures.total()};
        REQUIRE(total == CI + CM + TD + TP);
    }
}

TEST_CASE("[Heures] Des heures sont valides si aucune n'est négative") {
    SUBCASE("Des heures nulles sont valides") {
        Heures heures {};
        bool valides {heures.estValide()};
        REQUIRE(valides);
    }
    SUBCASE("Des heures positives sont valides") {
        Heures heures {CI, CM, TD, TP};
        bool valides {heures.estValide()};
        REQUIRE(valides);
    }
    SUBCASE("Des heures de CI négatives sont invalides") {
        Heures heures {HEURE_NEGATIVE, CM, TD, TP};
        bool valides {heures.estValide()};
        REQUIRE_FALSE(valides);
    }
    SUBCASE("Des heures de CM négatives sont invalides") {
        Heures heures {CI, HEURE_NEGATIVE, TD, TP};
        bool valides {heures.estValide()};
        REQUIRE_FALSE(valides);
    }
    SUBCASE("Des heures de TD négatives sont invalides") {
        Heures heures {CI, CM, HEURE_NEGATIVE, TP};
        bool valides {heures.estValide()};
        REQUIRE_FALSE(valides);
    }
    SUBCASE("Des heures de TP négatives sont invalides") {
        Heures heures {CI, CM, TD, HEURE_NEGATIVE};
        bool valides {heures.estValide()};
        REQUIRE_FALSE(valides);
    }
}

TEST_CASE("[Heures] L'addition se fait type par type") {
    Heures gauche {CI, CM, TD, TP};
    Heures droite {AUTRE_CI, AUTRE_CM, AUTRE_TD, AUTRE_TP};

    SUBCASE("La somme de deux heures additionne chaque type") {
        Heures somme {gauche + droite};
        lesHeuresSontExactement(somme, CI + AUTRE_CI, CM + AUTRE_CM, TD + AUTRE_TD, TP + AUTRE_TP);
    }
    SUBCASE("Ajouter des heures nulles ne change rien") {
        Heures somme {gauche + Heures{}};
        lesHeuresSontExactement(somme, CI, CM, TD, TP);
    }
    SUBCASE("Ajouter avec += modifie les heures de gauche") {
        gauche += droite;
        lesHeuresSontExactement(gauche, CI + AUTRE_CI, CM + AUTRE_CM, TD + AUTRE_TD, TP + AUTRE_TP);
    }
}

TEST_CASE("[Heures] Deux heures sont égales si tous leurs types sont égaux") {
    Heures reference {CI, CM, TD, TP};

    SUBCASE("Des heures identiques sont égales") {
        Heures identiques {CI, CM, TD, TP};
        bool egales {reference == identiques};
        REQUIRE(egales);
    }
    SUBCASE("Des heures identiques ne sont pas différentes") {
        Heures identiques {CI, CM, TD, TP};
        bool differentes {reference != identiques};
        REQUIRE_FALSE(differentes);
    }
    SUBCASE("Des CI différents rendent les heures différentes") {
        Heures autres {AUTRE_CI, CM, TD, TP};
        bool differentes {reference != autres};
        REQUIRE(differentes);
    }
    SUBCASE("Des CM différents rendent les heures différentes") {
        Heures autres {CI, AUTRE_CM, TD, TP};
        bool differentes {reference != autres};
        REQUIRE(differentes);
    }
    SUBCASE("Des TD différents rendent les heures différentes") {
        Heures autres {CI, CM, AUTRE_TD, TP};
        bool differentes {reference != autres};
        REQUIRE(differentes);
    }
    SUBCASE("Des TP différents rendent les heures différentes") {
        Heures autres {CI, CM, TD, AUTRE_TP};
        bool differentes {reference != autres};
        REQUIRE(differentes);
    }
}
