#ifndef DESSIN_CREATURE_HPP
#define DESSIN_CREATURE_HPP

#include <SFML/Graphics.hpp>
#include "Creature.hpp"

// Dessine le corps de la créature selon son stade, sa forme et ses états.
//
// Elle est dessinée avec des formes simples (ellipses, triangles, traits), dans un repère local :
// le point (0, 0) est entre ses pieds et elle regarde vers la droite.
// Le repère, reçu de AffichageCreature, la place ensuite au bon endroit et dans le bon sens.
class DessinCreature
{
public:
    DessinCreature();

    // Prépare la couleur et la taille, et retient où en sont les animations
    void preparer(const Creature& creature, float temps, bool marche, bool reagit, bool clignote);
    float getTaille() const;

    void dessiner(sf::RenderWindow& fenetre, const sf::Transform& repere, const Creature& creature) const;

private:
    sf::Color choisirCouleur(const Creature& creature, bool clignote) const;

    // Les différentes parties du dessin, de l'arrière vers l'avant
    void dessinerDos(sf::RenderWindow& fenetre, const sf::Transform& repere, const Creature& creature) const;
    void dessinerCorps(sf::RenderWindow& fenetre, const sf::Transform& repere, const Creature& creature) const;
    void dessinerTete(sf::RenderWindow& fenetre, const sf::Transform& repere, const Creature& creature) const;
    void dessinerVisage(sf::RenderWindow& fenetre, const sf::Transform& repere, const Creature& creature) const;

    // Préparé dans preparer(), utilisé par dessiner()
    sf::Color couleur;
    float taille;
    float temps;            // base de toutes les petites animations (respiration, queue, ailes)
    bool marche;            // les pieds se lèvent
    bool reagit;            // grand sourire après une action du joueur
};

#endif
