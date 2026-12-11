#include "Score.h"
#include <iostream>

Score::Score(int pointsInitiaux) : points(pointsInitiaux) {}

void Score::ajouterPoints(int valeur) {
    points += valeur;
}

void Score::retirerPoints(int valeur) {
    points -= valeur;
}

void Score::afficherScore() const {
    std::cout << "Score actuel : " << points << " points" << std::endl;
}