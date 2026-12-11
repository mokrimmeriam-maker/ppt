#include "Enigme.h"
#include <iostream>

Enigme::Enigme(const std::string& question, const std::string& reponse, int difficulte, bool estResolue)
    : question(question), reponse(reponse), difficulte(difficulte), estResolue(estResolue) {
}

void Enigme::afficherQuestion() const {
    std::cout << "Enigme (difficulte " << difficulte << ") : " << question << std::endl;
}

bool Enigme::verifierReponse(const std::string& tentative) const {
    return tentative == reponse;
}

void Enigme::afficherIndice() const {
    std::cout << "Indice d'enigme : observez bien les details de la piece." << std::endl;
}

bool Enigme::resoudre() {
    estResolue = true;
    return estResolue;
}