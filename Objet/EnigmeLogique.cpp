#include "EnigmeLogique.h"
#include <iostream>

EnigmeLogique::EnigmeLogique(const std::string& question, const std::string& reponse, int difficulte, bool estResolue)
    : Enigme(question, reponse, difficulte, estResolue) {
}

bool EnigmeLogique::resoudre() {
    std::cout << "[Enigme logique] ";
    afficherQuestion();
    estResolue = true;
    return estResolue;
}