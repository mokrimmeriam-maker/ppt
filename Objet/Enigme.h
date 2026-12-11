#pragma once
#include <string>

class Enigme {
public:
    std::string question;
    std::string reponse;
    int difficulte;
    bool estResolue;

    Enigme(const std::string& question = "", const std::string& reponse = "", int difficulte = 1, bool estResolue = false);
    virtual ~Enigme() = default;

    virtual void afficherQuestion() const;
    virtual bool verifierReponse(const std::string& tentative) const;
    virtual void afficherIndice() const;
    virtual bool resoudre();
};