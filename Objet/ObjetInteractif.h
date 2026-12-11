#pragma once
#include "Objet.h"

class ObjetInteractif : public Objet {
public:
    ObjetInteractif(const std::string& nom = "", const std::string& description = "");
    void utiliser() override;
    void combiner(Objet* autreObjet = nullptr);
};