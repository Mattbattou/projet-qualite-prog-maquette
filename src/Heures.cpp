#include "Heures.h"

int Heures::total() const {
    return ci + cm + td + tp;
}

bool Heures::estValide() const {
    return ci >= 0 && cm >= 0 && td >= 0 && tp >= 0;
}

Heures& Heures::operator+=(const Heures& autre) {
    ci += autre.ci;
    cm += autre.cm;
    td += autre.td;
    tp += autre.tp;
    return *this;
}

Heures operator+(Heures gauche, const Heures& droite) {
    gauche += droite;
    return gauche;
}

bool operator==(const Heures& gauche, const Heures& droite) {
    return gauche.ci == droite.ci && gauche.cm == droite.cm
        && gauche.td == droite.td && gauche.tp == droite.tp;
}

bool operator!=(const Heures& gauche, const Heures& droite) {
    return !(gauche == droite);
}
