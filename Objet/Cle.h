#pragma once
#include "Objet.h"

class Cle : public Objet {
public:
    Cle(const std::string& nom = "", const std::string& description = "");
    void utiliser() override;
};