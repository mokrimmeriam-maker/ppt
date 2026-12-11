#pragma once
#include <string>
#include <vector>
#include "Enigme.h"
#include "Objet.h"
#include "Porte.h"

class Chambre {
public:
    std::string nom;
    int niveauDifficulte;
    std::vector<Enigme*> enigmes;
    std::vector<Objet*> objets;
    Porte* porte;

    Chambre(const std::string& nom = "", int niveauDifficulte = 1, Porte* porte = nullptr);
    void afficherContenu() const;
    Enigme* choisirEnigmeAleatoire() const;
    void ajouterObjet(Objet* objet);
    void terminerChambre();
};