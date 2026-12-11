#pragma once
#include "Enigme.h"

class EnigmeObjet : public Enigme {
public:
    EnigmeObjet(const std::string& question = "", const std::string& reponse = "", int difficulte = 1, bool estResolue = false);
    bool resoudre() override;
};