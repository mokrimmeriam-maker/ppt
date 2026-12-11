#include "Joueur.h"
#include <iostream>

Joueur::Joueur(const std::string& nom, Inventaire* inventaire, Chambre* chambreActuelle)
    : nom(nom), inventaire(inventaire), chambreActuelle(chambreActuelle) {
}

void Joueur::exploreChambre(Chambre* nouvelleChambre) {
    if (nouvelleChambre) {
        chambreActuelle = nouvelleChambre;
    }
    if (chambreActuelle) {
        std::cout << nom << " explore la chambre : " << chambreActuelle->nom << std::endl;
        chambreActuelle->afficherContenu();
    }
    else {
        std::cout << nom << " n'est dans aucune chambre." << std::endl;
    }
}

bool Joueur::resoudreEnigme(Enigme* enigme, const std::string& reponse) {
    if (!enigme) {
        return false;
    }
    enigme->afficherQuestion();
    if (enigme->verifierReponse(reponse)) {
        return enigme->resoudre();
    }
    return false;
}

void Joueur::ramasserObje(Objet* objet) {
    if (objet && inventaire) {
        inventaire->ajouterObjet(objet);
        std::cout << nom << " a ramasse : " << objet->getNom() << std::endl;
    }
}

void Joueur::utiliserObjet(const std::string& nomObjet) {
    if (!inventaire) {
        return;
    }
    Objet* obj = inventaire->chercherObjet(nomObjet);
    if (obj) {
        obj->utiliser();
    }
    else {
        std::cout << "Objet introuvable dans l'inventaire : " << nomObjet << std::endl;
    }
}