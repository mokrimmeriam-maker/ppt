#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <vector>

#include "Jeu.h"
#include "Joueur.h"
#include "Inventaire.h"
#include "Maison.h"
#include "Chambre.h"
#include "Porte.h"
#include "Cle.h"
#include "Indice.h"
#include "ObjetInteractif.h"
#include "EnigmeObservation.h"
#include "EnigmeObjet.h"
#include "EnigmeLogique.h"
#include "Chronometre.h"
#include "Score.h"
#include "Mystere.h"

namespace {
constexpr float roomLeft = 40.f;
constexpr float roomRight = 600.f;
constexpr float roomTop = 95.f;
constexpr float roomBottom = 450.f;

float distanceBetween(sf::Vector2f a, sf::Vector2f b) {
    return std::hypot(a.x - b.x, a.y - b.y);
}

sf::Vector2f positionObjet(const Objet* objet) {
    if (objet->getNom() == "Bougie") {
        return { 165.f, 240.f };
    }
    if (objet->getNom() == "Parchemin") {
        return { 322.f, 345.f };
    }
    if (objet->getNom() == "Recette") {
        return { 165.f, 240.f };
    }
    if (objet->getNom() == "Livre ancien") {
        return { 322.f, 345.f };
    }
    if (objet->getNom() == "Portrait") {
        return { 395.f, 245.f };
    }
    return { 395.f, 245.f };
}

void dessinerObjet(sf::RenderWindow& window, const Objet* objet, sf::Vector2f position) {
    if (objet->getNom() == "Bougie") {
        sf::CircleShape halo(22.f);
        halo.setOrigin({ 22.f, 22.f });
        halo.setPosition(position);
        halo.setFillColor(sf::Color(255, 190, 75, 35));
        window.draw(halo);

        sf::RectangleShape cire({ 11.f, 22.f });
        cire.setOrigin({ 5.5f, 11.f });
        cire.setPosition(position);
        cire.setFillColor(sf::Color(238, 224, 177));
        window.draw(cire);

        sf::CircleShape flamme(5.f);
        flamme.setOrigin({ 5.f, 5.f });
        flamme.setPosition({ position.x, position.y - 15.f });
        flamme.setFillColor(sf::Color(255, 179, 54));
        window.draw(flamme);
        return;
    }

    if (objet->getNom() == "Cle rouillee") {
        sf::CircleShape anneau(7.f);
        anneau.setOrigin({ 7.f, 7.f });
        anneau.setPosition({ position.x - 7.f, position.y });
        anneau.setFillColor(sf::Color(0, 0, 0, 0));
        anneau.setOutlineThickness(3.f);
        anneau.setOutlineColor(sf::Color(224, 176, 76));
        window.draw(anneau);

        sf::RectangleShape tige({ 21.f, 4.f });
        tige.setPosition({ position.x, position.y - 2.f });
        tige.setFillColor(sf::Color(224, 176, 76));
        window.draw(tige);

        sf::RectangleShape dent({ 4.f, 8.f });
        dent.setPosition({ position.x + 14.f, position.y });
        dent.setFillColor(sf::Color(224, 176, 76));
        window.draw(dent);
        return;
    }

    sf::RectangleShape papier({ 23.f, 29.f });
    papier.setOrigin({ 11.5f, 14.5f });
    papier.setPosition(position);
    papier.setFillColor(sf::Color(226, 211, 165));
    papier.setOutlineThickness(2.f);
    papier.setOutlineColor(sf::Color(126, 91, 52));
    window.draw(papier);

    sf::RectangleShape ecriture({ 13.f, 2.f });
    ecriture.setPosition({ position.x - 6.f, position.y - 4.f });
    ecriture.setFillColor(sf::Color(126, 91, 52));
    window.draw(ecriture);
    ecriture.setPosition({ position.x - 6.f, position.y + 2.f });
    window.draw(ecriture);
}

bool chevauchementJoueur(sf::Vector2f centre, const sf::FloatRect& obstacle) {
    const sf::FloatRect joueur({ centre.x - 9.f, centre.y - 7.f }, { 18.f, 18.f });
    return joueur.findIntersection(obstacle).has_value();
}

void dessinerJoueur(sf::RenderWindow& window, sf::Vector2f position, bool marche,
    float tempsAnimation, sf::Vector2f direction, const Objet* objetPorte) {
    const float pas = marche && std::fmod(tempsAnimation, 0.24f) < 0.12f ? 3.f : 0.f;

    sf::CircleShape ombre(13.f);
    ombre.setOrigin({ 13.f, 6.f });
    ombre.setPosition({ position.x, position.y + 12.f });
    ombre.setScale({ 1.f, 0.55f });
    ombre.setFillColor(sf::Color(18, 14, 14, 100));
    window.draw(ombre);

    sf::RectangleShape jambeGauche({ 7.f, 12.f });
    jambeGauche.setPosition({ position.x - 8.f - pas, position.y - 9.f });
    jambeGauche.setFillColor(sf::Color(48, 57, 78));
    window.draw(jambeGauche);

    sf::RectangleShape jambeDroite({ 7.f, 12.f });
    jambeDroite.setPosition({ position.x + 1.f + pas, position.y - 9.f });
    jambeDroite.setFillColor(sf::Color(48, 57, 78));
    window.draw(jambeDroite);

    sf::RectangleShape bras({ 6.f, 15.f });
    bras.setPosition({ position.x + 7.f, position.y - 24.f });
    bras.setFillColor(sf::Color(224, 173, 130));
    window.draw(bras);

    sf::RectangleShape corps({ 20.f, 19.f });
    corps.setOrigin({ 10.f, 9.5f });
    corps.setPosition({ position.x, position.y - 17.f });
    corps.setFillColor(sf::Color(74, 129, 177));
    corps.setOutlineThickness(1.f);
    corps.setOutlineColor(sf::Color(37, 61, 91));
    window.draw(corps);

    sf::CircleShape tete(9.f);
    tete.setOrigin({ 9.f, 9.f });
    tete.setPosition({ position.x, position.y - 32.f });
    tete.setFillColor(sf::Color(231, 187, 145));
    window.draw(tete);

    sf::RectangleShape cheveux({ 17.f, 7.f });
    cheveux.setOrigin({ 8.5f, 3.5f });
    cheveux.setPosition({ position.x, position.y - 39.f });
    cheveux.setFillColor(sf::Color(73, 48, 38));
    window.draw(cheveux);

    sf::CircleShape oeil(1.4f);
    oeil.setFillColor(sf::Color(42, 37, 36));
    oeil.setPosition({ position.x - (direction.x < 0.f ? 4.f : 1.f), position.y - 32.f });
    window.draw(oeil);
    oeil.setPosition({ position.x + (direction.x < 0.f ? -1.f : 4.f), position.y - 32.f });
    window.draw(oeil);

    if (objetPorte) {
        dessinerObjet(window, objetPorte, { position.x + 16.f, position.y - 18.f });
    }
}

void dessinerTexte(sf::RenderWindow& window, const sf::Font& font, const std::string& contenu,
    unsigned int taille, sf::Vector2f position, sf::Color couleur = sf::Color::White) {
    sf::Text texte(font, contenu, taille);
    texte.setPosition(position);
    texte.setFillColor(couleur);
    window.draw(texte);
}
}

int main() {
    Cle* cleGrenier = new Cle("Cle rouillee", "Ouvre la porte entre le Salon et la Cuisine.");
    Indice* indice1 = new Indice("Parchemin", "Un vieux papier.", "Suite de nombres premiers : 2, 3, 5, 7...");
    ObjetInteractif* bougie = new ObjetInteractif("Bougie", "Eclaire les recoins de la piece.");
    Indice* recette = new Indice(
        "Recette", "Une note posee dans la cuisine.",
        "Pour repondre, comptez les bougies que vous avez trouvees dans le manoir.");
    Indice* livreAncien = new Indice(
        "Livre ancien", "Un livre ouvert sur une suite de nombres.",
        "Dans cette suite, chaque nombre apres 1, 1 est la somme des deux nombres precedents.");
    Indice* portrait = new Indice(
        "Portrait", "Un portrait ancien accroche au grenier.",
        "Souvenez-vous des objets presents au debut dans le Salon : une bougie, un parchemin et une cle.");

    EnigmeLogique* enigmeSalon = new EnigmeLogique(
        "Quel nombre suit logiquement : 2, 3, 5, 7 ?", "11", 2, false);
    Porte* porteSalonCuisine = new Porte(true, cleGrenier);
    Porte* porteCuisineBibliotheque = new Porte(false, nullptr);
    Porte* porteBibliothequeGrenier = new Porte(false, nullptr);

    Chambre* salon = new Chambre("Salon", 1, porteSalonCuisine);
    salon->ajouterObjet(bougie);
    salon->ajouterObjet(indice1);
    salon->ajouterObjet(cleGrenier);
    salon->enigmes.push_back(enigmeSalon);

    EnigmeObservation* enigmeCuisine = new EnigmeObservation(
        "Combien de bougies avez-vous trouvees dans le manoir ?", "1", 1, false);
    Chambre* cuisine = new Chambre("Cuisine", 1, porteCuisineBibliotheque);
    cuisine->ajouterObjet(recette);
    cuisine->enigmes.push_back(enigmeCuisine);

    EnigmeLogique* enigmeBibliotheque = new EnigmeLogique(
        "Quel nombre suit logiquement : 1, 1, 2, 3, 5 ?", "8", 2, false);
    Chambre* bibliotheque = new Chambre("Bibliotheque", 2, porteBibliothequeGrenier);
    bibliotheque->ajouterObjet(livreAncien);
    bibliotheque->enigmes.push_back(enigmeBibliotheque);

    EnigmeObservation* enigmeGrenier = new EnigmeObservation(
        "Combien d'objets y avait-il au depart dans le salon ?", "3", 1, false);
    Chambre* grenier = new Chambre("Grenier", 3, nullptr);
    grenier->ajouterObjet(portrait);
    grenier->enigmes.push_back(enigmeGrenier);

    Maison* maison = new Maison("Manoir Mystere");
    maison->ajouterChambre(salon);
    maison->ajouterChambre(cuisine);
    maison->ajouterChambre(bibliotheque);
    maison->ajouterChambre(grenier);
    const std::vector<Chambre*> chambres = { salon, cuisine, bibliotheque, grenier };
    const std::vector<Porte*> portesVersSuite = {
        porteSalonCuisine, porteCuisineBibliotheque, porteBibliothequeGrenier
    };

    Inventaire* inventaire = new Inventaire();
    Joueur* joueur = new Joueur("Meriam", inventaire, salon);
    jeu partie(joueur, maison, Chronometre(180, true), Score(0), Mystere(false));
    partie.commencerPatie();

    sf::RenderWindow window(sf::VideoMode({ 1020u, 640u }), "Manoir Mystere - exploration 2D");
    window.setFramerateLimit(60);
    window.setKeyRepeatEnabled(false);

    sf::Texture decorTexture;
    bool decorCharge = decorTexture.loadFromFile("assets/roguelikeIndoor_transparent.png");
    if (!decorCharge) {
        decorCharge = decorTexture.loadFromFile("Objet/assets/roguelikeIndoor_transparent.png");
    }
    if (!decorCharge) {
        std::cerr << "Asset manquant : assets/roguelikeIndoor_transparent.png\n";
    }
    decorTexture.setSmooth(false);

    sf::Font font;
    bool policeChargee = font.openFromFile("arial.ttf");
    if (!policeChargee) {
        policeChargee = font.openFromFile("C:/Windows/Fonts/arial.ttf");
    }
    if (!policeChargee) {
        std::cerr << "Police introuvable : placez arial.ttf dans le dossier du jeu.\n";
        return 1;
    }

    std::string messageEtat = "Explorez le salon. Approchez-vous d'un objet et appuyez sur E.";
    std::string saisieReponse;
    std::string questionEnCours;
    bool modeSaisieEnigme = false;
    bool joueurMarche = false;
    Enigme* enigmeActive = nullptr;
    sf::Vector2f positionJoueur{ 142.f, 294.f };
    sf::Vector2f directionJoueur{ 1.f, 0.f };
    sf::Clock horlogeJeu;
    sf::Clock horlogeDeplacement;
    sf::Clock horlogeAnimation;

    sf::RectangleShape barreHud({ 940.f, 55.f });
    barreHud.setPosition({ 40.f, 20.f });
    barreHud.setFillColor(sf::Color(35, 39, 52));
    barreHud.setOutlineThickness(1.5f);
    barreHud.setOutlineColor(sf::Color(95, 110, 140));

    sf::RectangleShape panneauInventaire({ 340.f, 355.f });
    panneauInventaire.setPosition({ 640.f, 95.f });
    panneauInventaire.setFillColor(sf::Color(35, 39, 52));
    panneauInventaire.setOutlineThickness(1.5f);
    panneauInventaire.setOutlineColor(sf::Color(95, 110, 140));

    sf::RectangleShape boutonEnigme({ 200.f, 42.f });
    boutonEnigme.setPosition({ 40.f, 490.f });
    boutonEnigme.setFillColor(sf::Color(65, 125, 185));

    sf::RectangleShape boutonRejouer({ 140.f, 42.f });
    boutonRejouer.setPosition({ 840.f, 490.f });
    boutonRejouer.setFillColor(sf::Color(80, 145, 95));

    sf::RectangleShape mur({ 560.f, 355.f });
    mur.setPosition({ roomLeft, roomTop });
    sf::RectangleShape sol({ 528.f, 300.f });
    sol.setPosition({ 56.f, 130.f });
    sf::RectangleShape tapis({ 205.f, 104.f });
    tapis.setPosition({ 207.f, 235.f });
    tapis.setFillColor(sf::Color(116, 49, 45));
    tapis.setOutlineThickness(4.f);
    tapis.setOutlineColor(sf::Color(185, 133, 74));

    sf::RectangleShape meuble({ 120.f, 28.f });
    meuble.setPosition({ 91.f, 146.f });
    sf::RectangleShape meubleDessus({ 128.f, 9.f });
    meubleDessus.setPosition({ 87.f, 142.f });
    sf::RectangleShape tiroir({ 29.f, 15.f });
    sf::RectangleShape table({ 87.f, 47.f });
    sf::RectangleShape tableDessus({ 95.f, 11.f });

    sf::RectangleShape porteVisuelle({ 22.f, 62.f });
    sf::RectangleShape poignee({ 4.f, 4.f });
    poignee.setFillColor(sf::Color(237, 191, 83));

    sf::Sprite planteGauche(decorTexture, sf::IntRect({ 272, 0 }, { 16, 16 }));
    planteGauche.setScale({ 3.f, 3.f });
    planteGauche.setPosition({ 62.f, 364.f });
    sf::Sprite planteDroite(decorTexture, sf::IntRect({ 288, 0 }, { 16, 16 }));
    planteDroite.setScale({ 3.f, 3.f });
    planteDroite.setPosition({ 526.f, 364.f });
    sf::Sprite cadre(decorTexture, sf::IntRect({ 304, 0 }, { 16, 16 }));
    cadre.setScale({ 2.f, 2.f });
    cadre.setPosition({ 299.f, 154.f });

    auto recommencerPartie = [&]() {
        partie.recommencer();
        joueur->chambreActuelle = salon;
        salon->objets = { bougie, indice1, cleGrenier };
        cuisine->objets = { recette };
        bibliotheque->objets = { livreAncien };
        grenier->objets = { portrait };
        porteSalonCuisine->estVerrouillee = true;
        enigmeSalon->estResolue = false;
        enigmeCuisine->estResolue = false;
        enigmeBibliotheque->estResolue = false;
        enigmeGrenier->estResolue = false;
        inventaire->objets.clear();
        positionJoueur = { 142.f, 294.f };
        modeSaisieEnigme = false;
        saisieReponse.clear();
        questionEnCours.clear();
        horlogeJeu.restart();
        messageEtat = "Nouvelle partie ! Deplacez-vous avec WASD ou les fleches.";
    };

    while (window.isOpen()) {
        const float delta = std::min(horlogeDeplacement.restart().asSeconds(), 0.05f);
        size_t indexChambre = static_cast<size_t>(
            std::distance(chambres.begin(),
                std::find(chambres.begin(), chambres.end(), joueur->chambreActuelle)));
        bool dansGrenier = indexChambre == chambres.size() - 1;
        const bool partieTerminee = partie.verifierFinPartie();

        if (horlogeJeu.getElapsedTime().asSeconds() >= 1.f && !partieTerminee) {
            partie.chronometre.reduireTemps(1);
            horlogeJeu.restart();
            if (partie.chronometre.tempsEcouler()) {
                messageEtat = "Temps ecoule ! Appuyez sur Rejouer pour recommencer.";
                partie.terminerPartie();
                modeSaisieEnigme = false;
                saisieReponse.clear();
                questionEnCours.clear();
            }
        }

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (const auto* souris = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (souris->button == sf::Mouse::Button::Left) {
                    const sf::Vector2f positionSouris{
                        static_cast<float>(souris->position.x),
                        static_cast<float>(souris->position.y)
                    };
                    if (boutonRejouer.getGlobalBounds().contains(positionSouris)) {
                        recommencerPartie();
                        continue;
                    }

                    bool objetInventaireClique = false;
                    for (size_t i = 0; i < inventaire->objets.size(); ++i) {
                        const sf::FloatRect zoneObjet(
                            { 650.f, 140.f + static_cast<float>(i) * 38.f }, { 320.f, 34.f });
                        if (zoneObjet.contains(positionSouris)) {
                            Objet* objet = inventaire->objets[i];
                            if (Indice* indice = dynamic_cast<Indice*>(objet)) {
                                indice->utiliser();
                                messageEtat = "Indice [" + indice->getNom() + "] : " + indice->information;
                            }
                            else {
                                messageEtat = objet->getDescription();
                            }
                            objetInventaireClique = true;
                            break;
                        }
                    }
                    if (objetInventaireClique) {
                        continue;
                    }
                }
            }

            if (modeSaisieEnigme) {
                if (const auto* texte = event->getIf<sf::Event::TextEntered>()) {
                    const char32_t code = texte->unicode;
                    if (code == U'\b' && !saisieReponse.empty()) {
                        saisieReponse.pop_back();
                    }
                    else if (code == U'\r' || code == U'\n') {
                        if (enigmeActive && joueur->resoudreEnigme(enigmeActive, saisieReponse)) {
                            partie.score.ajouterPoints(30);
                            messageEtat = "Bonne reponse ! +30 points.";
                            if (dansGrenier) {
                                partie.mystere.revelerSecret();
                                partie.terminerPartie();
                                messageEtat = "Victoire ! Le mystere du manoir est resolu.";
                            }
                        }
                        else {
                            partie.score.retirerPoints(5);
                            messageEtat = "Mauvaise reponse (-5 points). Reessayez avec E.";
                        }
                        saisieReponse.clear();
                        modeSaisieEnigme = false;
                        questionEnCours.clear();
                    }
                    else if (code >= 32 && code < 127) {
                        saisieReponse += static_cast<char>(code);
                    }
                }
                continue;
            }

            if (const auto* clavier = event->getIf<sf::Event::KeyPressed>()) {
                if (clavier->code == sf::Keyboard::Key::E && !partie.verifierFinPartie()) {
                    Chambre* chambre = joueur->chambreActuelle;
                    Objet* objetProche = nullptr;
                    float distanceObjet = 45.f;
                    if (chambre) {
                        for (Objet* objet : chambre->objets) {
                            const float distance = distanceBetween(positionJoueur, positionObjet(objet));
                            if (distance < distanceObjet) {
                                distanceObjet = distance;
                                objetProche = objet;
                            }
                        }
                    }

                    if (objetProche) {
                        joueur->ramasserObje(objetProche);
                        if (Indice* indice = dynamic_cast<Indice*>(objetProche)) {
                            partie.mystere.ajouterIndice(indice);
                            messageEtat = "Indice ramasse : " + indice->information;
                        }
                        else {
                            messageEtat = objetProche->getNom() + " ajoute a l'inventaire.";
                        }
                        chambre->objets.erase(
                            std::remove(chambre->objets.begin(), chambre->objets.end(), objetProche),
                            chambre->objets.end());
                        partie.score.ajouterPoints(10);
                    }
                    else {
                        const bool presPorteGauche = indexChambre > 0
                            && distanceBetween(positionJoueur, { 72.f, 278.f }) < 54.f;
                        const bool presPorteDroite = indexChambre + 1 < chambres.size()
                            && distanceBetween(positionJoueur, { 572.f, 278.f }) < 54.f;
                        if (presPorteGauche || presPorteDroite) {
                            if (presPorteGauche) {
                                joueur->exploreChambre(chambres[indexChambre - 1]);
                                positionJoueur = { 548.f, 278.f };
                                messageEtat = "Vous entrez dans : " + joueur->chambreActuelle->nom + ".";
                            }
                            else {
                                Cle* cle = dynamic_cast<Cle*>(inventaire->chercherObjet("Cle rouillee"));
                                Porte* porte = portesVersSuite[indexChambre];
                                const bool premiereOuverture = porte->estVerrouillee;
                                if (porte->deverrouiller(cle)) {
                                    porte->ouvrir();
                                    joueur->exploreChambre(chambres[indexChambre + 1]);
                                    positionJoueur = { 94.f, 278.f };
                                    if (premiereOuverture) {
                                        partie.score.ajouterPoints(40);
                                        messageEtat = "La cle ouvre la porte. Vous entrez dans "
                                            + joueur->chambreActuelle->nom + " (+40).";
                                    }
                                    else {
                                        messageEtat = "Vous entrez dans : " + joueur->chambreActuelle->nom + ".";
                                    }
                                }
                                else {
                                    messageEtat = "Porte verrouillee : trouvez la cle rouillee dans le Salon.";
                                }
                            }
                        }
                        else {
                            const sf::Vector2f positionEnigme{ 390.f, 222.f };
                            if (distanceBetween(positionJoueur, positionEnigme) < 58.f && chambre) {
                                enigmeActive = chambre->choisirEnigmeAleatoire();
                                if (enigmeActive && !enigmeActive->estResolue) {
                                    modeSaisieEnigme = true;
                                    saisieReponse.clear();
                                    questionEnCours = "Question : " + enigmeActive->question;
                                    messageEtat = "Cliquez sur un indice dans l'inventaire pour obtenir de l'aide.";
                                }
                                else {
                                    messageEtat = "Cette enigme est deja resolue.";
                                }
                            }
                            else {
                                messageEtat = "Approchez-vous d'un objet, de la porte ou du point d'enigme.";
                            }
                        }
                    }
                }
            }

            if (const auto* souris = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (souris->button == sf::Mouse::Button::Left) {
                    const sf::Vector2f positionSouris{
                        static_cast<float>(souris->position.x),
                        static_cast<float>(souris->position.y)
                    };
                    if (boutonEnigme.getGlobalBounds().contains(positionSouris)) {
                        const sf::Vector2f positionEnigme{ 390.f, 222.f };
                        if (distanceBetween(positionJoueur, positionEnigme) < 58.f && joueur->chambreActuelle) {
                            enigmeActive = joueur->chambreActuelle->choisirEnigmeAleatoire();
                            if (enigmeActive && !enigmeActive->estResolue) {
                                modeSaisieEnigme = true;
                                saisieReponse.clear();
                                questionEnCours = "Question : " + enigmeActive->question;
                                messageEtat = "Cliquez sur un indice dans l'inventaire pour obtenir de l'aide.";
                            }
                        }
                        else {
                            messageEtat = "Approchez-vous du point d'enigme avant de cliquer.";
                        }
                    }
                }
            }
        }

        indexChambre = static_cast<size_t>(
            std::distance(chambres.begin(),
                std::find(chambres.begin(), chambres.end(), joueur->chambreActuelle)));
        dansGrenier = indexChambre == chambres.size() - 1;
        joueurMarche = false;
        if (!modeSaisieEnigme && !partie.verifierFinPartie()) {
            sf::Vector2f mouvement{ 0.f, 0.f };
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)
                || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
                mouvement.x -= 1.f;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)
                || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
                mouvement.x += 1.f;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)
                || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)) {
                mouvement.y -= 1.f;
            }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)
                || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)) {
                mouvement.y += 1.f;
            }

            if (mouvement.x != 0.f || mouvement.y != 0.f) {
                const float longueur = std::hypot(mouvement.x, mouvement.y);
                mouvement.x /= longueur;
                mouvement.y /= longueur;
                directionJoueur = mouvement;
                joueurMarche = true;

                const std::vector<sf::FloatRect> obstacles = dansGrenier
                    ? std::vector<sf::FloatRect>{
                        sf::FloatRect({ 89.f, 145.f }, { 132.f, 31.f }),
                        sf::FloatRect({ 274.f, 265.f }, { 99.f, 60.f }),
                        sf::FloatRect({ 420.f, 342.f }, { 115.f, 43.f })
                    }
                    : std::vector<sf::FloatRect>{
                        sf::FloatRect({ 89.f, 145.f }, { 132.f, 31.f }),
                        sf::FloatRect({ 274.f, 265.f }, { 99.f, 60.f }),
                        sf::FloatRect({ 420.f, 342.f }, { 115.f, 43.f })
                    };

                sf::Vector2f prochaine = positionJoueur;
                prochaine.x = std::clamp(positionJoueur.x + mouvement.x * 170.f * delta, 72.f, 568.f);
                bool collision = false;
                for (const auto& obstacle : obstacles) {
                    collision = collision || chevauchementJoueur(prochaine, obstacle);
                }
                if (!collision) {
                    positionJoueur.x = prochaine.x;
                }

                prochaine = positionJoueur;
                prochaine.y = std::clamp(positionJoueur.y + mouvement.y * 170.f * delta, 155.f, 420.f);
                collision = false;
                for (const auto& obstacle : obstacles) {
                    collision = collision || chevauchementJoueur(prochaine, obstacle);
                }
                if (!collision) {
                    positionJoueur.y = prochaine.y;
                }
            }
        }

        window.clear(sf::Color(22, 25, 34));
        if (indexChambre == 0) {
            mur.setFillColor(sf::Color(111, 76, 57));
            sol.setFillColor(sf::Color(133, 91, 55));
            tapis.setFillColor(sf::Color(116, 49, 45));
        }
        else if (indexChambre == 1) {
            mur.setFillColor(sf::Color(91, 88, 59));
            sol.setFillColor(sf::Color(124, 112, 72));
            tapis.setFillColor(sf::Color(74, 101, 63));
        }
        else if (indexChambre == 2) {
            mur.setFillColor(sf::Color(67, 76, 99));
            sol.setFillColor(sf::Color(83, 91, 111));
            tapis.setFillColor(sf::Color(73, 54, 91));
        }
        else {
            mur.setFillColor(sf::Color(75, 69, 63));
            sol.setFillColor(sf::Color(79, 70, 57));
            tapis.setFillColor(sf::Color(81, 77, 70));
        }
        window.draw(mur);
        window.draw(sol);

        sf::RectangleShape ligneMur({ 528.f, 7.f });
        ligneMur.setPosition({ 56.f, 130.f });
        ligneMur.setFillColor(indexChambre == 0
            ? sf::Color(174, 123, 75) : sf::Color(132, 117, 96));
        window.draw(ligneMur);

        for (int x = 56; x < 584; x += 44) {
            sf::RectangleShape joint({ 2.f, 300.f });
            joint.setPosition({ static_cast<float>(x), 130.f });
            joint.setFillColor(sf::Color(56, 42, 34, 100));
            window.draw(joint);
        }
        for (int y = 174; y < 430; y += 44) {
            sf::RectangleShape joint({ 528.f, 2.f });
            joint.setPosition({ 56.f, static_cast<float>(y) });
            joint.setFillColor(sf::Color(56, 42, 34, 100));
            window.draw(joint);
        }

        window.draw(tapis);

        meuble.setFillColor(sf::Color(100, 58, 38));
        meuble.setOutlineThickness(2.f);
        meuble.setOutlineColor(sf::Color(55, 35, 25));
        window.draw(meuble);
        meubleDessus.setFillColor(sf::Color(166, 112, 62));
        window.draw(meubleDessus);
        for (int i = 0; i < 3; ++i) {
            tiroir.setPosition({ 98.f + static_cast<float>(i) * 36.f, 152.f });
            tiroir.setFillColor(sf::Color(133, 81, 48));
            window.draw(tiroir);
        }

        table.setPosition({ 280.f, 271.f });
        table.setFillColor(sf::Color(92, 54, 35));
        window.draw(table);
        tableDessus.setPosition({ 276.f, 266.f });
        tableDessus.setFillColor(sf::Color(171, 116, 66));
        window.draw(tableDessus);

        if (decorCharge) {
            window.draw(planteGauche);
            window.draw(planteDroite);
            window.draw(cadre);
        }

        porteVisuelle.setFillColor(sf::Color(126, 83, 48));
        porteVisuelle.setOutlineThickness(2.f);
        porteVisuelle.setOutlineColor(sf::Color(52, 34, 25));
        if (indexChambre > 0) {
            porteVisuelle.setPosition({ 41.f, 248.f });
            window.draw(porteVisuelle);
            poignee.setPosition({ 57.f, 278.f });
            window.draw(poignee);
        }
        if (indexChambre + 1 < chambres.size()) {
            const bool porteVerrouillee = portesVersSuite[indexChambre]->estVerrouillee;
            porteVisuelle.setPosition({ 577.f, 248.f });
            porteVisuelle.setFillColor(porteVerrouillee
                ? sf::Color(93, 49, 35)
                : sf::Color(126, 83, 48));
            window.draw(porteVisuelle);
            poignee.setPosition({ 580.f, 278.f });
            window.draw(poignee);
        }

        Chambre* chambreActuelle = joueur->chambreActuelle;
        if (chambreActuelle) {
            for (Objet* objet : chambreActuelle->objets) {
                dessinerObjet(window, objet, positionObjet(objet));
            }
        }

        sf::CircleShape pointEnigme(13.f);
        pointEnigme.setOrigin({ 13.f, 13.f });
        pointEnigme.setPosition({ 390.f, 222.f });
        pointEnigme.setFillColor(sf::Color(230, 190, 88));
        pointEnigme.setOutlineThickness(3.f);
        pointEnigme.setOutlineColor(sf::Color(99, 65, 29));
        window.draw(pointEnigme);
        dessinerTexte(window, font, "?", 18, { 385.f, 211.f }, sf::Color(51, 39, 25));

        const Objet* objetPorte = inventaire->objets.empty() ? nullptr : inventaire->objets.back();
        dessinerJoueur(window, positionJoueur, joueurMarche, horlogeAnimation.getElapsedTime().asSeconds(),
            directionJoueur, objetPorte);

        window.draw(barreHud);
        std::ostringstream hud;
        hud << "Piece " << (indexChambre + 1) << "/" << chambres.size()
            << " : " << (chambreActuelle ? chambreActuelle->nom : "Aucune")
            << "   |   Temps : " << partie.chronometre.tempsRestant << " s"
            << "   |   Score : " << partie.score.points
            << "   |   Indices : " << partie.mystere.indicesDecouverts.size();
        dessinerTexte(window, font, hud.str(), 18, { 60.f, 35.f });

        window.draw(panneauInventaire);
        dessinerTexte(window, font, "INVENTAIRE", 21, { 662.f, 111.f }, sf::Color(125, 220, 165));
        if (inventaire->objets.empty()) {
            dessinerTexte(window, font, "Vide - approchez-vous d'un objet", 15, { 662.f, 158.f },
                sf::Color(180, 185, 198));
        }
        else {
            for (size_t i = 0; i < inventaire->objets.size(); ++i) {
                const float y = 155.f + static_cast<float>(i) * 38.f;
                dessinerObjet(window, inventaire->objets[i], { 676.f, y + 9.f });
                dessinerTexte(window, font, inventaire->objets[i]->getNom(), 16, { 699.f, y });
            }
        }

        sf::RectangleShape separation({ 292.f, 2.f });
        separation.setPosition({ 662.f, 360.f });
        separation.setFillColor(sf::Color(95, 110, 140));
        window.draw(separation);
        dessinerTexte(window, font,
            std::string("Mystere : ") + (partie.mystere.secretRevele ? "RESOLU" : "a decouvrir"),
            16, { 662.f, 380.f }, partie.mystere.secretRevele
                ? sf::Color(125, 235, 145) : sf::Color(235, 175, 125));
        dessinerTexte(window, font, "Cliquez sur un indice pour le consulter.", 14,
            { 662.f, 416.f }, sf::Color(180, 185, 198));

        if (!modeSaisieEnigme && !partie.verifierFinPartie()) {
            std::string interaction;
            if ((indexChambre > 0
                    && distanceBetween(positionJoueur, { 72.f, 278.f }) < 54.f)
                || (indexChambre + 1 < chambres.size()
                    && distanceBetween(positionJoueur, { 572.f, 278.f }) < 54.f)) {
                interaction = "E : passer la porte";
            }
            else {
                bool objetProche = false;
                if (chambreActuelle) {
                    for (Objet* objet : chambreActuelle->objets) {
                        objetProche = objetProche
                            || distanceBetween(positionJoueur, positionObjet(objet)) < 45.f;
                    }
                }
                if (objetProche) {
                    interaction = "E : ramasser l'objet";
                }
                else if (distanceBetween(positionJoueur, { 390.f, 222.f }) < 58.f) {
                    interaction = "E : examiner l'enigme";
                }
            }
            if (!interaction.empty()) {
                dessinerTexte(window, font, interaction, 16, { 210.f, 454.f }, sf::Color(255, 225, 125));
            }
        }

        window.draw(boutonEnigme);
        dessinerTexte(window, font, "Examiner l'enigme", 15, { 57.f, 502.f });
        window.draw(boutonRejouer);
        dessinerTexte(window, font, "Rejouer", 16, { 878.f, 501.f });
        if (modeSaisieEnigme) {
            dessinerTexte(window, font, questionEnCours, 15, { 40.f, 548.f },
                sf::Color(255, 225, 125));
        }
        else {
            dessinerTexte(window, font, "Deplacement : WASD ou fleches     Interagir : E     Enigme : approchez-vous du ?",
                15, { 40.f, 548.f }, sf::Color(198, 208, 222));
        }
        dessinerTexte(window, font, messageEtat, 15, { 40.f, 568.f }, sf::Color(180, 225, 255));

        if (modeSaisieEnigme) {
            sf::RectangleShape boiteReponse({ 540.f, 40.f });
            boiteReponse.setPosition({ 40.f, 590.f });
            boiteReponse.setFillColor(sf::Color(35, 39, 52));
            boiteReponse.setOutlineThickness(1.f);
            boiteReponse.setOutlineColor(sf::Color(235, 200, 110));
            window.draw(boiteReponse);
            dessinerTexte(window, font, "Reponse : " + saisieReponse + "_ (Entree pour valider)",
                16, { 52.f, 599.f }, sf::Color::Yellow);
        }

        window.display();
    }

    delete cleGrenier;
    delete indice1;
    delete bougie;
    delete recette;
    delete livreAncien;
    delete portrait;
    delete enigmeSalon;
    delete enigmeCuisine;
    delete enigmeBibliotheque;
    delete enigmeGrenier;
    delete porteSalonCuisine;
    delete porteCuisineBibliotheque;
    delete porteBibliothequeGrenier;
    delete salon;
    delete cuisine;
    delete bibliotheque;
    delete grenier;
    delete inventaire;
    delete joueur;
    delete maison;
    return 0;
}
