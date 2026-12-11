#pragma once
#include <vector>
#include "Indice.h"

class Mystere {
public:
    std::vector<Indice*> indicesDecouverts;
    bool secretRevele;

    Mystere(bool secretRevele = false);
    void ajouterIndice(Indice* indice);
    bool verifierMystere() const;
    void revelerSecret();
};