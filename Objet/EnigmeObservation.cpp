#include "EnigmeObservation.h"
#include <iostream>

EnigmeObservation::EnigmeObservation(const std::string& question, const std::string& reponse, int difficulte, bool estResolue)
    : Enigme(question, reponse, difficulte, estResolue) {
}

bool EnigmeObservation::resoudre() {
    std::cout << "[Enigme d'observation] ";
    afficherQuestion();
    estResolue = true;
    return estResolue;
}