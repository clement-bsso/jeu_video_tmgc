#ifndef PARTIE_HPP
#define PARTIE_HPP

#include <memory>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Horloge.hpp"
#include "Decor.hpp"
#include "Creature.hpp"
#include "AffichageCreature.hpp"
#include "Interface.hpp"
#include "ModeDemo.hpp"
#include "MiniJeu.hpp"

// Tout ce qui est partagé entre les écrans du jeu : la créature et la scène autour d'elle.
//
// C'est une struct : une simple boîte qui regroupe des objets, sans règle à protéger.
// Chaque objet rangé dedans garde, lui, ses propres données privées.
struct Partie
{
    Partie(const sf::Font& police);

    void nouvellePartie(const std::string& nom);    // une créature toute neuve
    void mettreAJourScene();                        // animations du décor, de la créature, de l'interface
    void dessinerScene(sf::RenderWindow& fenetre, sf::Vector2f souris) const;

    const sf::Font& police;
    Horloge horloge;
    Decor decor;
    Creature creature;
    AffichageCreature affichageCreature;
    Interface interfaceJeu;
    ModeDemo modeDemo;

    // Tous les mini-jeux, rangés comme des MiniJeu (polymorphisme).
    // unique_ptr : un pointeur qui libère la mémoire tout seul quand le jeu se ferme.
    std::vector<std::unique_ptr<MiniJeu>> miniJeux;
    MiniJeu* miniJeuEnCours;                        // celui qui est en train d'être joué
};

#endif
