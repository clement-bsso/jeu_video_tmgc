#ifndef FORMES_HPP
#define FORMES_HPP

#include <SFML/Graphics.hpp>

// Les formes de base qui servent à dessiner la créature.
// Elles sont rangées dans un espace de noms : on les appelle avec Formes::ellipse(...),
// ce qui montre tout de suite d'où elles viennent et évite les conflits de noms.
//
// Le "repere" est la transformation qui place la créature à l'écran (position, taille, sens).
namespace Formes
{
    void ellipse(sf::RenderWindow& fenetre, const sf::Transform& repere,
                 float cx, float cy, float rayonX, float rayonY, sf::Color couleur);

    void triangle(sf::RenderWindow& fenetre, const sf::Transform& repere,
                  sf::Vector2f a, sf::Vector2f b, sf::Vector2f c, sf::Color couleur);

    // Un trait épais centré sur (cx, cy), incliné de "angle" degrés
    void trait(sf::RenderWindow& fenetre, const sf::Transform& repere,
               float cx, float cy, float longueur, float angle, sf::Color couleur);

    // Arrondi vers le bas pour un sourire, vers le haut pour une bouche triste
    void demiDisque(sf::RenderWindow& fenetre, const sf::Transform& repere,
                    float cx, float cy, float rayon, bool versLeBas, sf::Color couleur);
}

#endif
