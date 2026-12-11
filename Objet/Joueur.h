#pragma once
#include <string>
#include "Inventaire.h"
#include "Chambre.h"
#include "Enigme.h"
#include "Objet.h"

class Joueur {
public:
    std::string nom;
    Inventaire* inventaire;
    Chambre* chambreActuelle;

    Joueur(const std::string& nom = "", Inventaire* inventaire = nullptr, Chambre* chambreActuelle = nullptr);
    void exploreChambre(Chambre* nouvelleChambre = nullptr);
    bool resoudreEnigme(Enigme* enigme = nullptr, const std::string& reponse = "");
    void ramasserObje(Objet* objet = nullptr);
    void utiliserObjet(const std::string& nomObjet = "");
};