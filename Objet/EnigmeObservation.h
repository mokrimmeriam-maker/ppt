#pragma once
#include "Enigme.h"

class EnigmeObservation : public Enigme {
public:
    EnigmeObservation(const std::string& question = "", const std::string& reponse = "", int difficulte = 1, bool estResolue = false);
    bool resoudre() override;
};