#ifndef BOUTON_HPP
#define BOUTON_HPP

#include <string>
#include <SFML/Graphics.hpp>

// Un bouton cliquable : un rectangle avec un texte au milieu.
// Tout est préparé une seule fois dans le constructeur : au moment de dessiner,
// il n'y a plus rien à calculer, seulement à choisir le bon fond.
class Bouton
{
public:
    Bouton(const sf::Font& police, const std::string& libelle,
           float x, float y, float largeur, float hauteur, unsigned int tailleTexte = 16);

    bool contient(sf::Vector2f point) const;    // vrai si le point est sur le bouton

    // Le bouton s'éclaircit quand la souris passe dessus
    void dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const;

private:
    sf::FloatRect zone;                 // position et taille du bouton
    sf::RectangleShape fond;
    sf::RectangleShape fondSurvole;     // le même, plus clair
    sf::Text texte;
};

#endif
