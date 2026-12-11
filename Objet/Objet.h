#pragma once
#include <string>

class Objet {
protected:
    std::string nom;
    std::string description;

public:
    Objet(const std::string& nom = "", const std::string& description = "");
    virtual ~Objet() = default;

    std::string getNom() const;
    std::string getDescription() const;

    virtual void utiliser();
};

