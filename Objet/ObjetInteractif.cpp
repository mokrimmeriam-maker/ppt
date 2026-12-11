#include "ObjetInteractif.h"
#include <iostream>

ObjetInteractif::ObjetInteractif(const std::string& nom, const std::string& description)
    : Objet(nom, description) {
}

void ObjetInteractif::utiliser() {
    std::cout << "Interaction avec l'objet : " << nom << std::endl;
}

void ObjetInteractif::combiner(Objet* autreObjet) {
    if (autreObjet) {
        std::cout << "Combinaison de " << nom << " avec " << autreObjet->getNom() << std::endl;
    }
    else {
        std::cout << "Aucun objet selectionne pour combiner avec " << nom << std::endl;
    }
}