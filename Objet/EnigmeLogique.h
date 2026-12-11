#pragma once
#include "Enigme.h"

class EnigmeLogique : public Enigme {
public:
    EnigmeLogique(const std::string& question = "", const std::string& reponse = "", int difficulte = 1, bool estResolue = false);
    bool resoudre() override;
};