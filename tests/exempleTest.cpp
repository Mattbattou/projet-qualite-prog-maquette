#include "doctest.h"

// Test d'exemple pour vérifier que Doctest et la CI fonctionnent.
// À remplacer/supprimer dès que les vrais fichiers *Test.cpp sont ajoutés.
TEST_CASE("[setup] L'infrastructure de tests Doctest fonctionne") {
    int valeurAttendue {42};
    REQUIRE(valeurAttendue == 42);
}
