#include "Formes.hpp"
#include "Outils.hpp"
#include <cmath>

namespace Formes
{
    // Une ellipse est un cercle qu'on étire dans un sens
    void ellipse(sf::RenderWindow& fenetre, const sf::Transform& repere,
                 float cx, float cy, float rayonX, float rayonY, sf::Color couleur)
    {
        sf::CircleShape forme(rayonX);
        forme.setOrigin({rayonX, rayonX});
        forme.setScale({1.f, rayonY / rayonX});
        forme.setPosition({cx, cy});
        forme.setFillColor(couleur);
        fenetre.draw(forme, repere);
    }

    void triangle(sf::RenderWindow& fenetre, const sf::Transform& repere,
                  sf::Vector2f a, sf::Vector2f b, sf::Vector2f c, sf::Color couleur)
    {
        sf::ConvexShape forme(3);
        forme.setPoint(0, a);
        forme.setPoint(1, b);
        forme.setPoint(2, c);
        forme.setFillColor(couleur);
        fenetre.draw(forme, repere);
    }

    void trait(sf::RenderWindow& fenetre, const sf::Transform& repere,
               float cx, float cy, float longueur, float angle, sf::Color couleur)
    {
        sf::RectangleShape forme(sf::Vector2f(longueur, 4.f));
        forme.setOrigin({longueur / 2.f, 2.f});
        forme.setPosition({cx, cy});
        forme.setRotation(sf::degrees(angle));
        forme.setFillColor(couleur);
        fenetre.draw(forme, repere);
    }

    void demiDisque(sf::RenderWindow& fenetre, const sf::Transform& repere,
                    float cx, float cy, float rayon, bool versLeBas, sf::Color couleur)
    {
        const int NB_POINTS = 12;
        float sens = versLeBas ? 1.f : -1.f;

        sf::ConvexShape forme(NB_POINTS);
        for (int i = 0; i < NB_POINTS; i++)
        {
            float angle = PI * i / (NB_POINTS - 1);     // de 0 à 180 degrés
            forme.setPoint(i, sf::Vector2f(rayon * std::cos(angle), sens * rayon * std::sin(angle)));
        }
        forme.setPosition({cx, cy});
        forme.setFillColor(couleur);
        fenetre.draw(forme, repere);
    }
}
