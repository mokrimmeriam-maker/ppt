#pragma once
#include "Objet.h"
#include <string>

class Indice : public Objet {
public:
    std::string information;

    Indice(const std::string& nom = "", const std::string& description = "", const std::string& information = "");
    void utiliser() override;
};