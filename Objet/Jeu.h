#pragma once
#include "Joueur.h"
#include "Maison.h"
#include "Chronometre.h"
#include "Score.h"
#include "Mystere.h"

class jeu {
public:
    Joueur* joueur;
    Maison* maison;
    Chronometre chronometre;
    Score score;
    Mystere mystere;

    jeu(Joueur* joueur = nullptr, Maison* maison = nullptr,
        const Chronometre& chronometre = Chronometre(),
        const Score& score = Score(),
        const Mystere& mystere = Mystere());

    void commencerPatie();
    void recommencer();
    bool verifierFinPartie() const;
    void terminerPartie();
};