#include "Chambre.h"
#include <iostream>
#include <cstdlib>

Chambre::Chambre(const std::string& nom, int niveauDifficulte, Porte* porte)
    : nom(nom), niveauDifficulte(niveauDifficulte), porte(porte) {
}

void Chambre::afficherContenu() const {
    std::cout << "=== Chambre : " << nom << " (difficulte " << niveauDifficulte << ") ===" << std::endl;
    std::cout << "Objets presents : " << objets.size() << std::endl;
    for (const Objet* o : objets) {
        if (o) {
            std::cout << "  * " << o->getNom() << std::endl;
        }
    }
    std::cout << "Enigmes presentes : " << enigmes.size() << std::endl;
}

Enigme* Chambre::choisirEnigmeAleatoire() const {
    if (enigmes.empty()) {
        return nullptr;
    }
    int index = std::rand() % static_cast<int>(enigmes.size());
    return enigmes[index];
}

void Chambre::ajouterObjet(Objet* objet) {
    if (objet) {
        objets.push_back(objet);
    }
}

void Chambre::terminerChambre() {
    std::cout << "Chambre '" << nom << "' terminee !" << std::endl;
}