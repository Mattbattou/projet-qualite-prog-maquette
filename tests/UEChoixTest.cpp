#include "doctest.h"

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "ECUE.h"
#include "Heures.h"
#include "UE.h"
#include "UEChoix.h"
#include "UEComposee.h"
#include "UESimple.h"


// Preparation des tests

const std::string CODE {"INF3D"};
const std::string INTITULE {"Option d'ouverture"};
const int ECTS {4};
const double COEFF {2.0};

const std::string CODE_OPT_A {"INF3D1"};
const std::string INTITULE_OPT_A {"Allemand"};
const Heures HEURES_OPT_A {2, 12, 8, 10};

const std::string CODE_OPT_B {"INF3D2"};
const std::string INTITULE_OPT_B {"Espagnol"};
const Heures HEURES_OPT_B {0, 6, 16, 12};

const std::string CODE_OPT_C {"INF3D3"};
const std::string INTITULE_OPT_C {"Projet tutore"};
const Heures HEURES_ECUE_C1 {4, 8, 0, 0};
const Heures HEURES_ECUE_C2 {0, 0, 10, 14};

const Heures MAX_HEURES_A_ET_B {2, 12, 16, 12};
const Heures MAX_HEURES_A_ET_C {4, 12, 10, 14};

const int AUTRES_ECTS {6};
const double COEFF_OPT {1.0};
const std::string CODE_ABSENT {"INF9Z9"};

std::unique_ptr<UE> uneOptionA()
{
    return std::make_unique<UESimple>(CODE_OPT_A, INTITULE_OPT_A, ECTS, COEFF_OPT, HEURES_OPT_A);
}

std::unique_ptr<UE> uneOptionB()
{
    return std::make_unique<UESimple>(CODE_OPT_B, INTITULE_OPT_B, ECTS, COEFF_OPT, HEURES_OPT_B);
}

std::unique_ptr<UE> uneOptionComposeeC()
{
    auto ue {std::make_unique<UEComposee>(CODE_OPT_C, INTITULE_OPT_C, ECTS, COEFF_OPT)};
    ue->ajouterECUE(ECUE{"INF3D3A", "Cours", COEFF_OPT, HEURES_ECUE_C1});
    ue->ajouterECUE(ECUE{"INF3D3B", "Mise en pratique", COEFF_OPT, HEURES_ECUE_C2});
    return ue;
}

UEChoix uneUEChoixVide()
{
    return UEChoix{CODE, INTITULE, ECTS, COEFF};
}

UEChoix uneUEChoixAvecDeuxOptions()
{
    UEChoix ue {uneUEChoixVide()};
    ue.ajouterUE(uneOptionA());
    ue.ajouterUE(uneOptionB());
    return ue;
}

// Fin de la preparation des tests



// Debut des tests

TEST_CASE("[UEChoix] Une UE a choix est bien construite")
{
    SUBCASE("Le code donne a la construction est conserve")
    {
        UEChoix ue {CODE, INTITULE, ECTS, COEFF};
        std::string code {ue.code()};
        REQUIRE(code == CODE);
    }
    SUBCASE("L intitule donne a la construction est conserve")
    {
        UEChoix ue {CODE, INTITULE, ECTS, COEFF};
        std::string intitule {ue.intitule()};
        REQUIRE(intitule == INTITULE);
    }
    SUBCASE("Les ects donnes a la construction est conserve")
    {
        UEChoix ue {CODE, INTITULE, ECTS, COEFF};
        int ects {ue.ects()};
        REQUIRE(ects == ECTS);
    }
    SUBCASE("Les ects donnes a la construction est conserve")
    {
        UEChoix ue {CODE, INTITULE, ECTS, COEFF};
        double coeff {ue.coeff()};
        REQUIRE(coeff == COEFF);
    }
    SUBCASE("Une UE a choix neuve ne contient aucune UE")
    {
        UEChoix ue {CODE, INTITULE, ECTS, COEFF};
        bool aucuneUE {ue.ues().empty()};
        REQUIRE(aucuneUE);
    }
}


TEST_CASE("[UEChoix] L'ajout d'UE est correct")
{
    UEChoix ue {uneUEChoixVide()};

    SUBCASE("Ajouter une UE augmente le nombre d'UE de un")
    {
        auto ancienNombre {ue.ues().size()};
        ue.ajouterUE(uneOptionA());
        auto nouveauNombre {ue.ues().size()};
        REQUIRE(nouveauNombre == ancienNombre + 1);
    }
    SUBCASE("Les UE sont conservees dans l'ordre d'ajout")
    {
        ue.ajouterUE(uneOptionA());
        ue.ajouterUE(uneOptionB());
        std::string codeDeLaPremiere {ue.ues().front()->code()};
        std::string codeDeLaDerniere {ue.ues().back()->code()};
        REQUIRE(codeDeLaPremiere == CODE_OPT_A);
        REQUIRE(codeDeLaDerniere == CODE_OPT_B);
    }
    SUBCASE("Ajouter un pointeur nul est refuse")
    {
        REQUIRE_THROWS_AS(ue.ajouterUE(nullptr), std::invalid_argument);
    }
    SUBCASE("Ajouter une UE avec un nombre d'ECTS different est refuse")
    {
        auto optionInvalide {std::make_unique<UESimple>(CODE_OPT_A, INTITULE_OPT_A,
                             AUTRES_ECTS, COEFF_OPT, HEURES_OPT_A)};
        REQUIRE_THROWS_AS(ue.ajouterUE(std::move(optionInvalide)), std::invalid_argument);
    }
    SUBCASE("Ajouter une UE de même code que l'UE a choix est refuse")
    {
        auto optionMemeCode {std::make_unique<UESimple>(CODE, INTITULE_OPT_A,
                             ECTS, COEFF_OPT, HEURES_OPT_A)};
        REQUIRE_THROWS_AS(ue.ajouterUE(std::move(optionMemeCode)), std::invalid_argument);
    }
    SUBCASE("Ajouter une UE dont le code existe deja est refuse")
    {
        ue.ajouterUE(uneOptionA());
        REQUIRE_THROWS_AS(ue.ajouterUE(uneOptionA()), std::invalid_argument);
    }
    SUBCASE("Une UE refusee n'est pas ajoutee")
    {
        ue.ajouterUE(uneOptionA());
        auto ancienNombre {ue.ues().size()};
        CHECK_THROWS(ue.ajouterUE(uneOptionA()));
        auto nouveauNombre {ue.ues().size()};
        REQUIRE(nouveauNombre == ancienNombre);
    }
}


TEST_CASE("[UEChoix] L'acces a une UE par son code est correct")
{
    UEChoix ue {uneUEChoixAvecDeuxOptions()};

    SUBCASE("On obtient l'UE qui porte le code demande")
    {
        std::string intitule {ue.ue(CODE_OPT_B).intitule()};
        REQUIRE(intitule == INTITULE_OPT_B);
    }
    SUBCASE("On obtient l'UE demandee sur une UE a choix constante")
    {
        const UEChoix& ueConstante {ue};
        std::string intitule {ueConstante.ue(CODE_OPT_B).intitule()};
        REQUIRE(intitule == INTITULE_OPT_B);
    }
    SUBCASE("Un code absent est refuse")
    {
        REQUIRE_THROWS_AS(ue.ue(CODE_ABSENT), std::out_of_range);
    }
    SUBCASE("Un code absent est refuse sur une UE a choix constante")
    {
        const UEChoix& ueConstante {ue};
        REQUIRE_THROWS_AS(ueConstante.ue(CODE_ABSENT), std::out_of_range);
    }
}


TEST_CASE("[UEChoix] La suppression d'UE est correcte")
{
    UEChoix ue {uneUEChoixAvecDeuxOptions()};

    SUBCASE("Supprimer une UE presente renvoie vrai")
    {
        bool supprimee {ue.supprimerUE(CODE_OPT_A)};
        REQUIRE(supprimee);
    }
    SUBCASE("Supprimer une UE diminue le nombre d'UE de un")
    {
        auto ancienNombre {ue.ues().size()};
        ue.supprimerUE(CODE_OPT_A);
        auto nouveauNombre {ue.ues().size()};
        REQUIRE(nouveauNombre == ancienNombre - 1);
    }
    SUBCASE("Une UE supprimee n'est plus accessible")
    {
        ue.supprimerUE(CODE_OPT_A);
        REQUIRE_THROWS_AS(ue.ue(CODE_OPT_A), std::out_of_range);
    }
    SUBCASE("Supprimer un code absent renvoie faux")
    {
        bool supprimee {ue.supprimerUE(CODE_ABSENT)};
        REQUIRE_FALSE(supprimee);
    }
    SUBCASE("Supprimer un code absent ne change pas le nombre d'UE")
    {
        auto ancienNombre {ue.ues().size()};
        ue.supprimerUE(CODE_ABSENT);
        auto nouveauNombre {ue.ues().size()};
        REQUIRE(nouveauNombre == ancienNombre);
    }
}


TEST_CASE("[UEChoix] Les heures d'une UE a choix sont le maximum de celles de ses UE")
{
    UEChoix ue {uneUEChoixVide()};

    SUBCASE("Sans UE contenue, une UE a choix a 0 h")
    {
        Heures heures {ue.heures()};
        REQUIRE(heures == Heures{});
    }
    SUBCASE("Avec une seule UE, les heures sont celles de cette UE")
    {
        ue.ajouterUE(uneOptionA());
        Heures heures {ue.heures()};
        REQUIRE(heures == HEURES_OPT_A);
    }
    SUBCASE("Avec plusieurs UE, les heures sont le maximum type par type")
    {
        ue.ajouterUE(uneOptionA());
        ue.ajouterUE(uneOptionB());
        Heures heures {ue.heures()};
        REQUIRE(heures == MAX_HEURES_A_ET_B);
    }
    SUBCASE("Avec une UE composee contenue, le maximum utilise ses heures calculees")
    {
        ue.ajouterUE(uneOptionA());
        ue.ajouterUE(uneOptionComposeeC());
        Heures heures {ue.heures()};
        REQUIRE(heures == MAX_HEURES_A_ET_C);
    }
    SUBCASE("Supprimer une UE met a jour le maximum")
    {
        ue.ajouterUE(uneOptionA());
        ue.ajouterUE(uneOptionB());
        ue.supprimerUE(CODE_OPT_B);
        Heures heures {ue.heures()};
        REQUIRE(heures == HEURES_OPT_A);
    }
}


TEST_CASE("[UEChoix] La copie et le clone d'une UE a choix sont independants")
{
    UEChoix ue {uneUEChoixAvecDeuxOptions()};

    SUBCASE("Le clone a le même code que l'original")
    {
        std::unique_ptr<UE> clone {ue.clone()};
        std::string code {clone->code()};
        REQUIRE(code == CODE);
    }
    SUBCASE("Le clone a les mêmes heures que l'original")
    {
        std::unique_ptr<UE> clone {ue.clone()};
        Heures heures {clone->heures()};
        REQUIRE(heures == MAX_HEURES_A_ET_B);
    }
    SUBCASE("Supprimer une UE de l'original ne modifie pas le clone")
    {
        std::unique_ptr<UE> clone {ue.clone()};
        ue.supprimerUE(CODE_OPT_B);
        Heures heuresDuClone {clone->heures()};
        REQUIRE(heuresDuClone == MAX_HEURES_A_ET_B);
    }
    SUBCASE("Le constructeur par copie produit une copie independante")
    {
        UEChoix copie {ue};
        ue.supprimerUE(CODE_OPT_A);
        auto nombreDansLaCopie {copie.ues().size()};
        REQUIRE(nombreDansLaCopie == 2);
    }
    SUBCASE("L'affectation par copie produit une copie independante")
    {
        UEChoix copie {uneUEChoixVide()};
        copie = ue;
        ue.supprimerUE(CODE_OPT_A);
        auto nombreDansLaCopie {copie.ues().size()};
        REQUIRE(nombreDansLaCopie == 2);
    }
    SUBCASE("L'auto-affectation laisse l'UE a choix intacte")
    {
        UEChoix& memeUE {ue};
        ue = memeUE;
        auto nombre {ue.ues().size()};
        Heures heures {ue.heures()};
        REQUIRE(nombre == 2);
        REQUIRE(heures == MAX_HEURES_A_ET_B);
    }
}
