#include "Cle.h"
#include <iostream>

Cle::Cle(const std::string& nom, const std::string& description)
    : Objet(nom, description) {
}

void Cle::utiliser() {
    std::cout << "Vous utilisez la cle : " << nom << std::endl;
}