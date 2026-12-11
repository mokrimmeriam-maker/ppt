#include "Inventaire.h"
#include <iostream>
#include <algorithm>

void Inventaire::ajouterObjet(Objet* objet) {
    if (objet) {
        objets.push_back(objet);
    }
}

void Inventaire::retirerObjet(const std::string& nomObjet) {
    objets.erase(
        std::remove_if(objets.begin(), objets.end(),
            [&nomObjet](Objet* o) { return o && o->getNom() == nomObjet; }),
        objets.end()
    );
}

Objet* Inventaire::chercherObjet(const std::string& nomObjet) const {
    for (Objet* o : objets) {
        if (o && o->getNom() == nomObjet) {
            return o;
        }
    }
    return nullptr;
}

void Inventaire::afficherInventaire() const {
    std::cout << "=== Inventaire ===" << std::endl;
    if (objets.empty()) {
        std::cout << "(vide)" << std::endl;
        return;
    }
    for (const Objet* o : objets) {
        if (o) {
            std::cout << "- " << o->getNom() << " : " << o->getDescription() << std::endl;
        }
    }
}