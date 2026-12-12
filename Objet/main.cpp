#include <SFML/Graphics.hpp>
#include <iostream>
#include <sstream>
#include <string>

#include "jeu.h"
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

int main() {
    // --- 1. Creation des objets, enigmes, chambres et du joueur ---
    Cle* cleGrenier = new Cle("Cle rouillee", "Ouvre la porte du grenier.");
    Indice* indice1 = new Indice("Parchemin", "Un vieux papier.", "Suite de nombres premiers : 2, 3, 5, 7...");
    ObjetInteractif* bougie = new ObjetInteractif("Bougie", "Eclaire les recoins de la piece.");

    EnigmeLogique* enigme1 = new EnigmeLogique(
        "Quel nombre suit logiquement : 2, 3, 5, 7 ?",
        "11",
        2,
        false
    );

    EnigmeObservation* enigme2 = new EnigmeObservation(
        "Combien d'objets y avait-il au depart dans le salon ?",
        "3",
        1,
        false
    );

    Porte* porteSalon = new Porte(false, nullptr);
    Porte* porteGrenier = new Porte(true, cleGrenier);

    Chambre* salon = new Chambre("Salon", 1, porteSalon);
    salon->ajouterObjet(bougie);
    salon->ajouterObjet(indice1);
    salon->ajouterObjet(cleGrenier);
    salon->enigmes.push_back(enigme1);

    Chambre* grenier = new Chambre("Grenier", 3, porteGrenier);
    grenier->enigmes.push_back(enigme2);

    Maison* maison = new Maison("Manoir Mystere");
    maison->ajouterChambre(salon);
    maison->ajouterChambre(grenier);

    Inventaire* inventaire = new Inventaire();
    Joueur* joueur = new Joueur("Meriam", inventaire, salon);

    jeu partie(joueur, maison, Chronometre(180, true), Score(0), Mystere(false));
    partie.commencerPatie();

    // --- 2. Creation de la fenetre graphique (SFML 3) ---
    sf::RenderWindow window(sf::VideoMode({ 1020u, 640u }), "Jeu Escape - Manoir Mystere");
    window.setFramerateLimit(60);

    sf::Texture decorTexture;
    const bool decorCharge = decorTexture.loadFromFile("assets/roguelikeIndoor_transparent.png");
    if (!decorCharge) {
        std::cerr << "Impossible de charger assets/roguelikeIndoor_transparent.png\n";
    }
    decorTexture.setSmooth(false);

    sf::Sprite planteGauche(decorTexture, sf::IntRect({ 272, 0 }, { 16, 16 }));
    planteGauche.setScale({ 3.f, 3.f });
    planteGauche.setPosition({ 48.f, 398.f });

    sf::Sprite planteDroite(decorTexture, sf::IntRect({ 288, 0 }, { 16, 16 }));
    planteDroite.setScale({ 3.f, 3.f });
    planteDroite.setPosition({ 544.f, 398.f });

    sf::Sprite decorationMur(decorTexture, sf::IntRect({ 304, 0 }, { 16, 16 }));
    decorationMur.setScale({ 2.f, 2.f });
    decorationMur.setPosition({ 292.f, 315.f });

    sf::Font font;
    if (!font.openFromFile("arial.ttf")) {
        font.openFromFile("C:/Windows/Fonts/arial.ttf");
    }

    std::string messageEtat = "Bienvenue ! Cliquez sur un objet pour le ramasser.";
    std::string saisieReponse = "";
    bool modeSaisieEnigme = false;
    Enigme* enigmeActive = nullptr;
    sf::Clock clockTick;

    // Boutons d'action
    sf::RectangleShape btnEnigme({ 220.f, 48.f });
    btnEnigme.setPosition({ 40.f, 480.f });
    btnEnigme.setFillColor(sf::Color(65, 125, 185));

    sf::RectangleShape btnPorte({ 240.f, 48.f });
    btnPorte.setPosition({ 280.f, 480.f });
    btnPorte.setFillColor(sf::Color(165, 110, 50));

    sf::RectangleShape btnRejouer({ 140.f, 48.f });
    btnRejouer.setPosition({ 820.f, 540.f });
    btnRejouer.setFillColor(sf::Color(80, 145, 95));

    // Panneaux visuels
    sf::RectangleShape barreHud({ 940.f, 55.f });
    barreHud.setPosition({ 40.f, 20.f });
    barreHud.setFillColor(sf::Color(35, 39, 52));
    barreHud.setOutlineThickness(1.5f);
    barreHud.setOutlineColor(sf::Color(95, 110, 140));

    sf::RectangleShape panneauDroit({ 340.f, 415.f });
    panneauDroit.setPosition({ 640.f, 95.f });
    panneauDroit.setFillColor(sf::Color(35, 39, 52));
    panneauDroit.setOutlineThickness(1.5f);
    panneauDroit.setOutlineColor(sf::Color(95, 110, 140));

    sf::RectangleShape murPiece({ 560.f, 252.f });
    murPiece.setPosition({ 40.f, 95.f });

    sf::RectangleShape solPiece({ 560.f, 118.f });
    solPiece.setPosition({ 40.f, 347.f });

    sf::RectangleShape plinthe({ 560.f, 8.f });
    plinthe.setPosition({ 40.f, 343.f });

    sf::RectangleShape jointSol({ 2.f, 118.f });
    jointSol.setFillColor(sf::Color(49, 37, 34));

    // --- 3. Boucle principale du jeu ---
    while (window.isOpen()) {
        if (clockTick.getElapsedTime().asSeconds() >= 1.0f && !partie.verifierFinPartie()) {
            partie.chronometre.reduireTemps(1);
            clockTick.restart();
            if (partie.chronometre.tempsEcouler()) {
                messageEtat = "Temps ecoule ! La partie est terminee.";
                partie.terminerPartie();
            }
        }

        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (modeSaisieEnigme) {
                if (const auto* textEntered = event->getIf<sf::Event::TextEntered>()) {
                    char32_t code = textEntered->unicode;
                    if (code == U'\b') {
                        if (!saisieReponse.empty()) {
                            saisieReponse.pop_back();
                        }
                    }
                    else if (code == U'\r' || code == U'\n') {
                        if (enigmeActive && joueur->resoudreEnigme(enigmeActive, saisieReponse)) {
                            partie.score.ajouterPoints(30);
                            messageEtat = "Bonne reponse ! Enigme resolue (+30 pts).";
                            if (joueur->chambreActuelle == grenier) {
                                partie.mystere.revelerSecret();
                                partie.terminerPartie();
                                messageEtat = "Victoire ! Vous avez resolu le mystere du manoir !";
                            }
                        }
                        else {
                            partie.score.retirerPoints(5);
                            messageEtat = "Mauvaise reponse (-5 pts). Cliquez sur 'Resoudre Enigme' pour reessayer.";
                        }
                        saisieReponse.clear();
                        modeSaisieEnigme = false;
                    }
                    else if (code >= 32 && code < 127) {
                        saisieReponse += static_cast<char>(code);
                    }
                }
            }

            if (const auto* mouseBtn = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouseBtn->button == sf::Mouse::Button::Left) {
                    float mx = static_cast<float>(mouseBtn->position.x);
                    float my = static_cast<float>(mouseBtn->position.y);

                    if (btnRejouer.getGlobalBounds().contains({ mx, my })) {
                        partie.recommencer();
                        joueur->chambreActuelle = salon;
                        enigme1->estResolue = false;
                        enigme2->estResolue = false;
                        modeSaisieEnigme = false;
                        saisieReponse.clear();
                        messageEtat = "Partie relancee !";
                    }

                    if (!partie.verifierFinPartie()) {
                        if (btnEnigme.getGlobalBounds().contains({ mx, my }) && joueur->chambreActuelle) {
                            enigmeActive = joueur->chambreActuelle->choisirEnigmeAleatoire();
                            if (enigmeActive && !enigmeActive->estResolue) {
                                modeSaisieEnigme = true;
                                saisieReponse.clear();
                                messageEtat = "Enigme : " + enigmeActive->question + " (tapez + Entree)";
                            }
                            else {
                                messageEtat = "Toutes les enigmes de cette piece sont deja resolues !";
                            }
                        }

                        if (btnPorte.getGlobalBounds().contains({ mx, my })) {
                            if (joueur->chambreActuelle == salon) {
                                Cle* cle = dynamic_cast<Cle*>(inventaire->chercherObjet("Cle rouillee"));
                                if (grenier->porte && grenier->porte->deverrouiller(cle)) {
                                    grenier->porte->ouvrir();
                                    joueur->exploreChambre(grenier);
                                    partie.score.ajouterPoints(40);
                                    messageEtat = "Porte deverrouillee ! Vous entrez dans le Grenier (+40 pts).";
                                }
                                else {
                                    messageEtat = "Porte verrouillee ! Ramassez la 'Cle rouillee' dans le salon.";
                                }
                            }
                            else {
                                joueur->exploreChambre(salon);
                                messageEtat = "Vous revenez dans le Salon.";
                            }
                        }

                        Chambre* courante = joueur->chambreActuelle;
                        if (courante) {
                            for (size_t i = 0; i < courante->objets.size(); ++i) {
                                sf::FloatRect zoneObjet({ 40.f, 145.f + static_cast<float>(i) * 58.f }, { 540.f, 46.f });
                                if (zoneObjet.contains({ mx, my })) {
                                    Objet* obj = courante->objets[i];
                                    joueur->ramasserObje(obj);
                                    if (Indice* ind = dynamic_cast<Indice*>(obj)) {
                                        partie.mystere.ajouterIndice(ind);
                                        messageEtat = "Indice trouve : " + ind->information;
                                    }
                                    else {
                                        messageEtat = "Objet ramasse : " + obj->getNom();
                                    }
                                    courante->objets.erase(courante->objets.begin() + static_cast<long>(i));
                                    partie.score.ajouterPoints(10);
                                    break;
                                }
                            }
                        }
                    }
                }
            }
        }

        // --- 4. Dessin de l'interface ---
        window.clear(sf::Color(22, 25, 34));

        const bool dansGrenier = joueur->chambreActuelle == grenier;
        murPiece.setFillColor(dansGrenier ? sf::Color(73, 67, 61) : sf::Color(104, 73, 57));
        solPiece.setFillColor(dansGrenier ? sf::Color(67, 59, 49) : sf::Color(105, 70, 43));
        plinthe.setFillColor(dansGrenier ? sf::Color(125, 111, 91) : sf::Color(157, 111, 66));

        window.draw(murPiece);
        window.draw(solPiece);
        window.draw(plinthe);
        for (int x = 96; x < 600; x += 56) {
            jointSol.setPosition({ static_cast<float>(x), 347.f });
            window.draw(jointSol);
        }
        if (decorCharge) {
            if (dansGrenier) {
                window.draw(decorationMur);
            }
            else {
                window.draw(planteGauche);
                window.draw(planteDroite);
                window.draw(decorationMur);
            }
        }

        window.draw(barreHud);
        std::ostringstream hud;
        hud << "Chambre : " << (joueur->chambreActuelle ? joueur->chambreActuelle->nom : "Aucune")
            << "    |    Temps : " << partie.chronometre.tempsRestant << "s"
            << "    |    Score : " << partie.score.points << " pts"
            << "    |    Indices : " << partie.mystere.indicesDecouverts.size();

        sf::Text texteHud(font, hud.str(), 18);
        texteHud.setPosition({ 60.f, 35.f });
        texteHud.setFillColor(sf::Color::White);
        window.draw(texteHud);

        sf::Text titreObj(font, "Objets dans la chambre (cliquez pour ramasser) :", 18);
        titreObj.setPosition({ 40.f, 105.f });
        titreObj.setFillColor(sf::Color(235, 200, 110));
        window.draw(titreObj);

        if (joueur->chambreActuelle) {
            if (joueur->chambreActuelle->objets.empty()) {
                sf::Text vide(font, "Aucun objet restant dans cette piece.", 16);
                vide.setPosition({ 40.f, 150.f });
                vide.setFillColor(sf::Color(160, 165, 180));
                window.draw(vide);
            }
            else {
                for (size_t i = 0; i < joueur->chambreActuelle->objets.size(); ++i) {
                    sf::RectangleShape carte({ 540.f, 46.f });
                    carte.setPosition({ 40.f, 145.f + static_cast<float>(i) * 58.f });
                    carte.setFillColor(sf::Color(46, 52, 68));
                    carte.setOutlineThickness(1.f);
                    carte.setOutlineColor(sf::Color(115, 130, 160));
                    window.draw(carte);

                    std::string libelle = joueur->chambreActuelle->objets[i]->getNom()
                        + " - " + joueur->chambreActuelle->objets[i]->getDescription();
                    sf::Text nomObj(font, libelle, 15);
                    nomObj.setPosition({ 54.f, 157.f + static_cast<float>(i) * 58.f });
                    nomObj.setFillColor(sf::Color::White);
                    window.draw(nomObj);
                }
            }
        }

        window.draw(panneauDroit);
        sf::Text titreInv(font, "Inventaire du joueur", 20);
        titreInv.setPosition({ 660.f, 110.f });
        titreInv.setFillColor(sf::Color(125, 220, 165));
        window.draw(titreInv);

        if (inventaire->objets.empty()) {
            sf::Text invVide(font, "(Inventaire vide)", 16);
            invVide.setPosition({ 660.f, 155.f });
            invVide.setFillColor(sf::Color(160, 165, 180));
            window.draw(invVide);
        }
        else {
            for (size_t i = 0; i < inventaire->objets.size(); ++i) {
                sf::Text item(font, "- " + inventaire->objets[i]->getNom(), 16);
                item.setPosition({ 660.f, 155.f + static_cast<float>(i) * 30.f });
                item.setFillColor(sf::Color::White);
                window.draw(item);
            }
        }

        sf::Text etatMystere(
            font,
            std::string("Mystere : ") + (partie.mystere.secretRevele ? "REVELE !" : "Non resolu"),
            17
        );
        etatMystere.setPosition({ 660.f, 465.f });
        etatMystere.setFillColor(partie.mystere.secretRevele ? sf::Color(125, 235, 145) : sf::Color(235, 150, 120));
        window.draw(etatMystere);

        window.draw(btnEnigme);
        sf::Text txtEnigme(font, "Resoudre Enigme", 17);
        txtEnigme.setPosition({ 68.f, 493.f });
        txtEnigme.setFillColor(sf::Color::White);
        window.draw(txtEnigme);

        window.draw(btnPorte);
        std::string labelPorte = (joueur->chambreActuelle == salon) ? "Aller au Grenier" : "Retour au Salon";
        sf::Text txtPorte(font, labelPorte, 17);
        txtPorte.setPosition({ 315.f, 493.f });
        txtPorte.setFillColor(sf::Color::White);
        window.draw(txtPorte);

        window.draw(btnRejouer);
        sf::Text txtRejouer(font, "Rejouer", 17);
        txtRejouer.setPosition({ 855.f, 553.f });
        txtRejouer.setFillColor(sf::Color::White);
        window.draw(txtRejouer);

        sf::Text txtMsg(font, messageEtat, 16);
        txtMsg.setPosition({ 40.f, 550.f });
        txtMsg.setFillColor(sf::Color(180, 225, 255));
        window.draw(txtMsg);

        if (modeSaisieEnigme) {
            sf::Text txtSaisie(font, "Votre reponse : " + saisieReponse + "_", 17);
            txtSaisie.setPosition({ 40.f, 585.f });
            txtSaisie.setFillColor(sf::Color::Yellow);
            window.draw(txtSaisie);
        }

        window.display();
    }

    // --- 5. Liberation memoire ---
    delete cleGrenier;
    delete indice1;
    delete bougie;
    delete enigme1;
    delete enigme2;
    delete porteSalon;
    delete porteGrenier;
    delete salon;
    delete grenier;
    delete inventaire;
    delete joueur;
    delete maison;

    return 0;
}