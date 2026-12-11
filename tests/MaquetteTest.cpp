#include "doctest.h"

#include <cstddef>
#include <memory>
#include <stdexcept>
#include <string>

#include "Heures.h"
#include "Maquette.h"
#include "UESimple.h"




// Preparation des tests

const std::string INTITULE {"Licence Informatique Parcours MIAGE"};
const std::string AUTRE_INTITULE {"Master MIAGE"};
const std::string INTITULE_VIDE {};

const int PREMIER_SEMESTRE {5};
const std::size_t INDICE_PREMIER_SEMESTRE {0};
const std::size_t INDICE_SECOND_SEMESTRE {1};
const std::size_t INDICE_HORS_BORNES {Maquette::NOMBRE_SEMESTRES};

const std::string CODE_UE_S5 {"INF5A"};
const std::string INTITULE_UE_S5 {"Algorithmique"};
const int ECTS_S5 {6};
const double COEFF_S5 {2.0};
const Heures HEURES_S5 {0, 12, 18, 12};

const std::string CODE_UE_S6 {"INF6A"};
const std::string INTITULE_UE_S6 {"Développement internet"};
const int ECTS_S6 {4};
const double COEFF_S6 {1.5};
const Heures HEURES_S6 {4, 10, 8, 6};

const Heures SOMME_HEURES_S5_ET_S6 {4, 22, 26, 18};

Maquette uneMaquetteVide() {
    return Maquette{INTITULE, PREMIER_SEMESTRE};
}

Maquette uneMaquetteAvecUneUEParSemestre() {
    Maquette maquette {uneMaquetteVide()};
    maquette.semestre(INDICE_PREMIER_SEMESTRE)
        .ajouterUE(std::make_unique<UESimple>(CODE_UE_S5, INTITULE_UE_S5,
                                              ECTS_S5, COEFF_S5, HEURES_S5));
    maquette.semestre(INDICE_SECOND_SEMESTRE)
        .ajouterUE(std::make_unique<UESimple>(CODE_UE_S6, INTITULE_UE_S6,
                                              ECTS_S6, COEFF_S6, HEURES_S6));
    return maquette;
}


// Fin de la preparation des tests



// Debut des tests


TEST_CASE("[Maquette] Une maquette est bien construite") {
    SUBCASE("L'intitulé donné à la construction est conservé") {
        Maquette maquette {INTITULE, PREMIER_SEMESTRE};
        std::string intitule {maquette.intitule()};
        REQUIRE_EQ(intitule, INTITULE);
    }
    SUBCASE("Une maquette contient exactement deux semestres") {
        Maquette maquette {uneMaquetteVide()};
        auto nombreDeSemestres {maquette.semestres().size()};
        REQUIRE_EQ(nombreDeSemestres, Maquette::NOMBRE_SEMESTRES);
    }
    SUBCASE("Le premier semestre porte le numéro donné à la construction") {
        Maquette maquette {INTITULE, PREMIER_SEMESTRE};
        int numero {maquette.semestre(INDICE_PREMIER_SEMESTRE).numero()};
        REQUIRE_EQ(numero, PREMIER_SEMESTRE);
    }
    SUBCASE("Le second semestre porte le numéro suivant le premier") {
        Maquette maquette {INTITULE, PREMIER_SEMESTRE};
        int numero {maquette.semestre(INDICE_SECOND_SEMESTRE).numero()};
        REQUIRE_EQ(numero, PREMIER_SEMESTRE + 1);
    }
    SUBCASE("Par défaut, le premier semestre porte le numéro 1") {
        Maquette maquette {INTITULE};
        int numero {maquette.semestre(INDICE_PREMIER_SEMESTRE).numero()};
        REQUIRE_EQ(numero, Maquette::PREMIER_SEMESTRE_PAR_DEFAUT);
    }
    SUBCASE("Par défaut, le second semestre porte le numéro 2") {
        Maquette maquette {INTITULE};
        int numero {maquette.semestre(INDICE_SECOND_SEMESTRE).numero()};
        REQUIRE_EQ(numero, Maquette::PREMIER_SEMESTRE_PAR_DEFAUT + 1);
    }
}

TEST_CASE("[Maquette] La modification de l'intitulé est correcte") {
    Maquette maquette {uneMaquetteVide()};

    SUBCASE("Changer l'intitulé modifie l'intitulé") {
        maquette.setIntitule(AUTRE_INTITULE);
        std::string intitule {maquette.intitule()};
        REQUIRE_EQ(intitule, AUTRE_INTITULE);
    }
    SUBCASE("Un intitulé vide est refusé") {
        REQUIRE_THROWS_AS(maquette.setIntitule(INTITULE_VIDE), std::invalid_argument);
    }
    SUBCASE("Un intitulé refusé laisse l'intitulé inchangé") {
        CHECK_THROWS(maquette.setIntitule(INTITULE_VIDE));
        std::string intitule {maquette.intitule()};
        REQUIRE_EQ(intitule, INTITULE);
    }
}

TEST_CASE("[Maquette] L'accès aux semestres est correct") {
    Maquette maquette {uneMaquetteVide()};

    SUBCASE("On accède au second semestre sur une maquette constante") {
        const Maquette& maquetteConstante {maquette};
        int numero {maquetteConstante.semestre(INDICE_SECOND_SEMESTRE).numero()};
        REQUIRE_EQ(numero, PREMIER_SEMESTRE + 1);
    }
    SUBCASE("Un indice hors bornes est refusé") {
        REQUIRE_THROWS_AS(maquette.semestre(INDICE_HORS_BORNES), std::out_of_range);
    }
    SUBCASE("Un indice hors bornes est refusé sur une maquette constante") {
        const Maquette& maquetteConstante {maquette};
        REQUIRE_THROWS_AS(maquetteConstante.semestre(INDICE_HORS_BORNES), std::out_of_range);
    }
}

TEST_CASE("[Maquette] Les totaux d'une maquette additionnent ceux de ses deux semestres") {
    SUBCASE("Une maquette vide a 0 h") {
        Maquette maquette {uneMaquetteVide()};
        Heures heures {maquette.totalHeures()};
        REQUIRE_EQ(heures, Heures{});
    }
    SUBCASE("Une maquette vide a 0 ECTS") {
        Maquette maquette {uneMaquetteVide()};
        int ects {maquette.totalEcts()};
        REQUIRE_EQ(ects, 0);
    }
    SUBCASE("Le total d'heures additionne les heures des deux semestres") {
        Maquette maquette {uneMaquetteAvecUneUEParSemestre()};
        Heures heures {maquette.totalHeures()};
        REQUIRE_EQ(heures, SOMME_HEURES_S5_ET_S6);
    }
    SUBCASE("Le total d'ECTS additionne les ECTS des deux semestres") {
        Maquette maquette {uneMaquetteAvecUneUEParSemestre()};
        int ects {maquette.totalEcts()};
        REQUIRE_EQ(ects, ECTS_S5 + ECTS_S6);
    }
}

TEST_CASE("[Maquette] La copie d'une maquette est indépendante") {
    Maquette maquette {uneMaquetteAvecUneUEParSemestre()};

    SUBCASE("Le constructeur par copie conserve l'intitulé") {
        Maquette copie {maquette};
        std::string intitule {copie.intitule()};
        REQUIRE_EQ(intitule, INTITULE);
    }
    SUBCASE("Le constructeur par copie produit une copie indépendante") {
        auto nombreInitial {maquette.semestre(INDICE_PREMIER_SEMESTRE).ues().size()};
        Maquette copie {maquette};
        maquette.semestre(INDICE_PREMIER_SEMESTRE).supprimerUE(CODE_UE_S5);
        auto nombreDansLaCopie {copie.semestre(INDICE_PREMIER_SEMESTRE).ues().size()};
        REQUIRE_EQ(nombreDansLaCopie, nombreInitial);
    }
    SUBCASE("L'affectation par copie produit une copie indépendante") {
        auto nombreInitial {maquette.semestre(INDICE_PREMIER_SEMESTRE).ues().size()};
        Maquette copie {AUTRE_INTITULE};
        copie = maquette;
        maquette.semestre(INDICE_PREMIER_SEMESTRE).supprimerUE(CODE_UE_S5);
        auto nombreDansLaCopie {copie.semestre(INDICE_PREMIER_SEMESTRE).ues().size()};
        REQUIRE_EQ(nombreDansLaCopie, nombreInitial);
    }
}
