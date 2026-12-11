#include "doctest.h"

#include <stdexcept>
#include <string>

#include "Heures.h"
#include "UE.h"
#include "UESimple.h"

// UE est abstraite : ses comportements communs sont testés à travers UESimple.

namespace {

const std::string CODE {"INF3A"};
const std::string INTITULE {"Programmation objet"};
const int ECTS {6};
const double COEFF {2.0};
const Heures HEURES {0, 18, 24, 18};

const std::string CODE_VIDE {};
const int ECTS_NEGATIFS {-1};
const double COEFF_NUL {0.0};
const double COEFF_NEGATIF {-1.0};

const std::string AUTRE_INTITULE {"Programmation objet avancée"};
const int AUTRES_ECTS {3};
const double AUTRE_COEFF {1.5};

UESimple uneUE() {
    return UESimple{CODE, INTITULE, ECTS, COEFF, HEURES};
}

void lesValeursDeLUESont(const UE& ue, const std::string& code, const std::string& intitule,
                         int ects, double coeff) {
    REQUIRE(ue.code() == code);
    REQUIRE(ue.intitule() == intitule);
    REQUIRE(ue.ects() == ects);
    REQUIRE(ue.coeff() == coeff);
}

}  // namespace

TEST_CASE("[UE] Une UE est bien construite") {
    SUBCASE("Les valeurs données à la construction sont conservées") {
        UESimple ue {CODE, INTITULE, ECTS, COEFF, HEURES};
        lesValeursDeLUESont(ue, CODE, INTITULE, ECTS, COEFF);
    }
    SUBCASE("Un code vide est refusé") {
        REQUIRE_THROWS_AS(UESimple(CODE_VIDE, INTITULE, ECTS, COEFF, HEURES), std::invalid_argument);
    }
    SUBCASE("Des ECTS négatifs sont refusés") {
        REQUIRE_THROWS_AS(UESimple(CODE, INTITULE, ECTS_NEGATIFS, COEFF, HEURES), std::invalid_argument);
    }
    SUBCASE("Un coefficient nul est refusé") {
        REQUIRE_THROWS_AS(UESimple(CODE, INTITULE, ECTS, COEFF_NUL, HEURES), std::invalid_argument);
    }
    SUBCASE("Un coefficient négatif est refusé") {
        REQUIRE_THROWS_AS(UESimple(CODE, INTITULE, ECTS, COEFF_NEGATIF, HEURES), std::invalid_argument);
    }
}

TEST_CASE("[UE] Les modifications d'une UE sont correctes") {
    UESimple ue {uneUE()};

    SUBCASE("Changer l'intitulé modifie l'intitulé") {
        ue.setIntitule(AUTRE_INTITULE);
        std::string intitule {ue.intitule()};
        REQUIRE(intitule == AUTRE_INTITULE);
    }
    SUBCASE("Changer les ECTS modifie les ECTS") {
        ue.setEcts(AUTRES_ECTS);
        int ects {ue.ects()};
        REQUIRE(ects == AUTRES_ECTS);
    }
    SUBCASE("Des ECTS négatifs sont refusés") {
        REQUIRE_THROWS_AS(ue.setEcts(ECTS_NEGATIFS), std::invalid_argument);
    }
    SUBCASE("Des ECTS refusés laissent les ECTS inchangés") {
        CHECK_THROWS(ue.setEcts(ECTS_NEGATIFS));
        int ects {ue.ects()};
        REQUIRE(ects == ECTS);
    }
    SUBCASE("Changer le coefficient modifie le coefficient") {
        ue.setCoeff(AUTRE_COEFF);
        double coeff {ue.coeff()};
        REQUIRE(coeff == AUTRE_COEFF);
    }
    SUBCASE("Un coefficient nul est refusé") {
        REQUIRE_THROWS_AS(ue.setCoeff(COEFF_NUL), std::invalid_argument);
    }
    SUBCASE("Un coefficient refusé laisse le coefficient inchangé") {
        CHECK_THROWS(ue.setCoeff(COEFF_NEGATIF));
        double coeff {ue.coeff()};
        REQUIRE(coeff == COEFF);
    }
}
