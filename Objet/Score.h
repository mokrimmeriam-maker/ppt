#pragma once

class Score {
public:
    int points;

    Score(int pointsInitiaux = 0);
    void ajouterPoints(int valeur = 10);
    void retirerPoints(int valeur = 10);
    void afficherScore() const;
};