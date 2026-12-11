#pragma once
#include "Cle.h"

class Porte {
public:
    bool estVerrouillee;
    Cle* cleNecessaire;

    Porte(bool estVerrouillee = true, Cle* cleNecessaire = nullptr);
    bool verifierCle(Cle* cle) const;
    bool deverrouiller(Cle* cle = nullptr);
    void ouvrir() const;
};