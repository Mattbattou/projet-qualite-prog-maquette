#include "doctest.h"

#include <memory>
#include <stdexcept>
#include <string>

#include "Heures.h"
#include "UE.h"
#include "UESimple.h"

namespace {

const std::string CODE {"INF3C"};
const std::string INTITULE {"Bases de données"};
const int ECTS {3};
const double COEFF {1.0};
const Heures HEURES {0, 12, 12, 6};

const Heures HEURES_NEGATIVES {0, 12, -12, 6};
const Heures AUTRES_HEURES {4, 8, 16, 8};

UESimple uneUESimple() {
    return UESimple{CODE, INTITULE, ECTS, COEFF, HEURES};
}

}  // namespace

TEST_CASE("[UESimple] Les heures d'une UE simple sont celles qui lui sont données") {
    SUBCASE("Les heures données à la construction sont conservées") {
        UESimple ue {CODE, INTITULE, ECTS, COEFF, HEURES};
        Heures heures {ue.heures()};
        REQUIRE(heures == HEURES);
    }
    SUBCASE("Des heures négatives sont refusées") {
        REQUIRE_THROWS_AS(UESimple(CODE, INTITULE, ECTS, COEFF, HEURES_NEGATIVES), std::invalid_argument);
    }
}

TEST_CASE("[UESimple] Les modifications des heures d'une UE simple sont correctes") {
    UESimple ue {uneUESimple()};

    SUBCASE("Changer les heures modifie les heures") {
        ue.setHeures(AUTRES_HEURES);
        Heures heures {ue.heures()};
        REQUIRE(heures == AUTRES_HEURES);
    }
    SUBCASE("Des heures négatives sont refusées") {
        REQUIRE_THROWS_AS(ue.setHeures(HEURES_NEGATIVES), std::invalid_argument);
    }
    SUBCASE("Des heures refusées laissent les heures inchangées") {
        CHECK_THROWS(ue.setHeures(HEURES_NEGATIVES));
        Heures heures {ue.heures()};
        REQUIRE(heures == HEURES);
    }
}

TEST_CASE("[UESimple] Le clone d'une UE simple est une copie indépendante") {
    UESimple ue {uneUESimple()};
    std::unique_ptr<UE> clone {ue.clone()};

    SUBCASE("Le clone a le même code que l'original") {
        std::string code {clone->code()};
        REQUIRE(code == CODE);
    }
    SUBCASE("Le clone a les mêmes heures que l'original") {
        Heures heures {clone->heures()};
        REQUIRE(heures == HEURES);
    }
    SUBCASE("Modifier l'original ne modifie pas le clone") {
        ue.setHeures(AUTRES_HEURES);
        Heures heuresDuClone {clone->heures()};
        REQUIRE(heuresDuClone == HEURES);
    }
}
