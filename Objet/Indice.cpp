#include "Indice.h"
#include <iostream>

Indice::Indice(const std::string& nom, const std::string& description, const std::string& information)
    : Objet(nom, description), information(information) {
}

void Indice::utiliser() {
    std::cout << "Indice [" << nom << "] : " << information << std::endl;
}