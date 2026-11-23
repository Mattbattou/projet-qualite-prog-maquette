#include "doctest.h"

#include <stdexcept>
#include <string>

#include "ECUE.h"
#include "Heures.h"

namespace {

const std::string CODE {"INF3A1"};
const std::string INTITULE {"Programmation objet"};
const double COEFF {1.5};
const Heures HEURES {0, 12, 18, 12};

const std::string CODE_VIDE {};
const double COEFF_NUL {0.0};
const double COEFF_NEGATIF {-1.0};
const Heures HEURES_NEGATIVES {0, -12, 18, 12};

const std::string AUTRE_INTITULE {"Programmation objet avancée"};
const double AUTRE_COEFF {2.0};
const Heures AUTRES_HEURES {2, 10, 20, 10};

ECUE uneECUE() {
    return ECUE{CODE, INTITULE, COEFF, HEURES};
}

void lesValeursDeLECUESont(const ECUE& ecue, const std::string& code, const std::string& intitule,
                           double coeff, const Heures& heures) {
    REQUIRE(ecue.code() == code);
    REQUIRE(ecue.intitule() == intitule);
    REQUIRE(ecue.coeff() == coeff);
    REQUIRE(ecue.heures() == heures);
}

}  // namespace

TEST_CASE("[ECUE] Une ECUE est bien construite") {
    SUBCASE("Les valeurs données à la construction sont conservées") {
        ECUE ecue {CODE, INTITULE, COEFF, HEURES};
        lesValeursDeLECUESont(ecue, CODE, INTITULE, COEFF, HEURES);
    }
    SUBCASE("Un code vide est refusé") {
        REQUIRE_THROWS_AS(ECUE(CODE_VIDE, INTITULE, COEFF, HEURES), std::invalid_argument);
    }
    SUBCASE("Un coefficient nul est refusé") {
        REQUIRE_THROWS_AS(ECUE(CODE, INTITULE, COEFF_NUL, HEURES), std::invalid_argument);
    }
    SUBCASE("Un coefficient négatif est refusé") {
        REQUIRE_THROWS_AS(ECUE(CODE, INTITULE, COEFF_NEGATIF, HEURES), std::invalid_argument);
    }
    SUBCASE("Des heures négatives sont refusées") {
        REQUIRE_THROWS_AS(ECUE(CODE, INTITULE, COEFF, HEURES_NEGATIVES), std::invalid_argument);
    }
}

TEST_CASE("[ECUE] Les modifications d'une ECUE sont correctes") {
    ECUE ecue {uneECUE()};

    SUBCASE("Changer l'intitulé modifie l'intitulé") {
        ecue.setIntitule(AUTRE_INTITULE);
        std::string intitule {ecue.intitule()};
        REQUIRE(intitule == AUTRE_INTITULE);
    }
    SUBCASE("Changer le coefficient modifie le coefficient") {
        ecue.setCoeff(AUTRE_COEFF);
        double coeff {ecue.coeff()};
        REQUIRE(coeff == AUTRE_COEFF);
    }
    SUBCASE("Un coefficient nul est refusé") {
        REQUIRE_THROWS_AS(ecue.setCoeff(COEFF_NUL), std::invalid_argument);
    }
    SUBCASE("Un coefficient refusé laisse le coefficient inchangé") {
        CHECK_THROWS(ecue.setCoeff(COEFF_NEGATIF));
        double coeff {ecue.coeff()};
        REQUIRE(coeff == COEFF);
    }
    SUBCASE("Changer les heures modifie les heures") {
        ecue.setHeures(AUTRES_HEURES);
        Heures heures {ecue.heures()};
        REQUIRE(heures == AUTRES_HEURES);
    }
    SUBCASE("Des heures négatives sont refusées") {
        REQUIRE_THROWS_AS(ecue.setHeures(HEURES_NEGATIVES), std::invalid_argument);
    }
    SUBCASE("Des heures refusées laissent les heures inchangées") {
        CHECK_THROWS(ecue.setHeures(HEURES_NEGATIVES));
        Heures heures {ecue.heures()};
        REQUIRE(heures == HEURES);
    }
}
