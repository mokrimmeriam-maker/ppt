#include "Chronometre.h"
#include <iostream>

Chronometre::Chronometre(int tempsInitial, bool actif)
    : tempsInitiale(tempsInitial), tempsRestant(tempsInitial), estActit(actif) {
}

void Chronometre::demarrer() {
    estActit = true;
    std::cout << "Chronometre demarre (" << tempsRestant << "s restantes)." << std::endl;
}

void Chronometre::arreter() {
    estActit = false;
    std::cout << "Chronometre arrete." << std::endl;
}

void Chronometre::reduireTemps(int secondes) {
    if (estActit && tempsRestant > 0) {
        tempsRestant -= secondes;
        if (tempsRestant < 0) {
            tempsRestant = 0;
        }
    }
}

bool Chronometre::tempsEcouler() const {
    return tempsRestant <= 0;
}