#pragma once

class Chronometre {
public:
    int tempsInitiale;
    int tempsRestant;
    bool estActit;

    Chronometre(int tempsInitial = 300, bool actif = false);
    void demarrer();
    void arreter();
    void reduireTemps(int secondes = 1);
    bool tempsEcouler() const;
};