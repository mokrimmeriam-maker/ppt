#include "Objet.h"
#include <iostream>

Objet::Objet(const std::string& nom, const std::string& description)
    : nom(nom), description(description) {
}

std::string Objet::getNom() const {
    return nom;
}

std::string Objet::getDescription() const {
    return description;
}

void Objet::utiliser() {
    std::cout << "Utilisation de l'objet : " << nom << std::endl;
}