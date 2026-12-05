#ifndef JAUGE_HPP
#define JAUGE_HPP

#include <string>
#include <SFML/Graphics.hpp>

// Une jauge de besoin : son nom, une barre colorée et la valeur (de 0 à 100).
// Comme le bouton, elle est préparée une fois ; seule la valeur change ensuite.
class Jauge
{
public:
    Jauge(const sf::Font& police, const std::string& nom, float x, float y);

    void mettreAJour(float valeur);     // longueur et couleur de la barre, texte de la valeur
    void dessiner(sf::RenderWindow& fenetre) const;

private:
    sf::Text texteNom;
    sf::Text texteValeur;
    sf::RectangleShape fond;
    sf::RectangleShape barre;
};

#endif
