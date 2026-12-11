#pragma once
#include <vector>
#include <string>
#include "Objet.h"

class Inventaire {
public:
    std::vector<Objet*> objets;

    void ajouterObjet(Objet* objet);
    void retirerObjet(const std::string& nomObjet);
    Objet* chercherObjet(const std::string& nomObjet) const;
    void afficherInventaire() const;
};