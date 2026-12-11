#include "Porte.h"
#include <iostream>

Porte::Porte(bool estVerrouillee, Cle* cleNecessaire)
    : estVerrouillee(estVerrouillee), cleNecessaire(cleNecessaire) {
}

bool Porte::verifierCle(Cle* cle) const {
    if (!cleNecessaire) {
        return true;
    }
    return cle != nullptr && cle == cleNecessaire;
}

bool Porte::deverrouiller(Cle* cle) {
    if (!estVerrouillee) {
        return true;
    }
    if (verifierCle(cle)) {
        estVerrouillee = false;
        std::cout << "La porte est deverrouillee." << std::endl;
        return true;
    }
    std::cout << "Cle incorrecte ou manquante." << std::endl;
    return false;
}

void Porte::ouvrir() const {
    if (estVerrouillee) {
        std::cout << "La porte est verrouillee." << std::endl;
    }
    else {
        std::cout << "La porte s'ouvre." << std::endl;
    }
}