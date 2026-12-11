#include "Maison.h"
#include <iostream>

Maison::Maison(const std::string& nom) : nom(nom) {}

void Maison::ajouterChambre(Chambre* chambre) {
    if (chambre) {
        chambres.push_back(chambre);
    }
}

Chambre* Maison::obtenireChambre(const std::string& nomChambre) const {
    for (Chambre* c : chambres) {
        if (c && c->nom == nomChambre) {
            return c;
        }
    }
    return nullptr;
}

void Maison::afficherChambres() const {
    std::cout << "=== Maison : " << nom << " ===" << std::endl;
    for (const Chambre* c : chambres) {
        if (c) {
            std::cout << "- " << c->nom << " (difficulte " << c->niveauDifficulte << ")" << std::endl;
        }
    }
}