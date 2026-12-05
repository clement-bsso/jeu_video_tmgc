#ifndef DECOR_HPP
#define DECOR_HPP

#include <SFML/Graphics.hpp>

// Le décor vu de côté : ciel, soleil, nuages, collines, sol et arbre.
//
// Toutes les formes sont créées une seule fois dans le constructeur.
// mettreAJour() déplace ce qui bouge (soleil, nuages) et choisit la couleur du ciel,
// dessiner() ne fait qu'afficher.
class Decor
{
public:
    Decor();

    // heure : moment de la journée entre 0 (matin) et 1 (soir)
    void mettreAJour(float dt, float heure);

    // Le ciel n'est pas dessiné : la fenêtre est directement effacée avec sa couleur
    // (voir Jeu::dessiner), ce qui évite de peindre tout l'écran deux fois par image.
    sf::Color getCouleurCiel() const;
    void dessiner(sf::RenderWindow& fenetre) const;

private:
    // Dessine la même forme à un autre endroit, sans la modifier
    void dessinerA(sf::RenderWindow& fenetre, const sf::Shape& forme, float x, float y) const;

    sf::Color couleurCiel;
    sf::CircleShape soleil;
    sf::CircleShape bouleNuage;     // un nuage = trois boules
    float xNuage1;
    float xNuage2;

    sf::CircleShape colline;        // dessinée deux fois
    sf::RectangleShape sol;
    sf::RectangleShape bordSol;
    sf::RectangleShape tronc;
    sf::CircleShape feuillage;      // dessiné trois fois
};

#endif
