#include "Mystere.h"
#include <iostream>

Mystere::Mystere(bool secretRevele) : secretRevele(secretRevele) {}

void Mystere::ajouterIndice(Indice* indice) {
    if (indice) {
        indicesDecouverts.push_back(indice);
    }
}

bool Mystere::verifierMystere() const {
    return !indicesDecouverts.empty();
}

void Mystere::revelerSecret() {
    secretRevele = true;
    std::cout << "Le secret du mystere est revele !" << std::endl;
}