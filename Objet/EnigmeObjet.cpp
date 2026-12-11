#include "EnigmeObjet.h"
#include <iostream>

EnigmeObjet::EnigmeObjet(const std::string& question, const std::string& reponse, int difficulte, bool estResolue)
    : Enigme(question, reponse, difficulte, estResolue) {
}

bool EnigmeObjet::resoudre() {
    std::cout << "[Enigme d'objet] ";
    afficherQuestion();
    estResolue = true;
    return estResolue;
}