#pragma once
#include <string>
#include <vector>
#include "Chambre.h"

class Maison {
public:
    std::string nom;
    std::vector<Chambre*> chambres;

    Maison(const std::string& nom = "");
    void ajouterChambre(Chambre* chambre);
    Chambre* obtenireChambre(const std::string& nomChambre) const;
    void afficherChambres() const;
};