#include "jeu.h"
#include <iostream>

jeu::jeu(Joueur* joueur, Maison* maison,
    const Chronometre& chronometre,
    const Score& score,
    const Mystere& mystere)
    : joueur(joueur), maison(maison), chronometre(chronometre), score(score), mystere(mystere) {
}

void jeu::commencerPatie() {
    std::cout << "La partie commence !" << std::endl;
    chronometre.demarrer();
    if (joueur) {
        joueur->exploreChambre();
    }
}

void jeu::recommencer() {
    std::cout << "Redemarrage de la partie..." << std::endl;
    score.points = 0;
    chronometre.tempsRestant = chronometre.tempsInitiale;
    mystere.secretRevele = false;
    mystere.indicesDecouverts.clear();
    commencerPatie();
}

bool jeu::verifierFinPartie() const {
    return chronometre.tempsEcouler() || mystere.secretRevele;
}

void jeu::terminerPartie() {
    chronometre.arreter();
    std::cout << "Partie terminee !" << std::endl;
    score.afficherScore();
}