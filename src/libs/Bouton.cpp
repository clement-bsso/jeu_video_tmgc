#include "Bouton.hpp"
#include "Outils.hpp"

Bouton::Bouton(const sf::Font& police, const std::string& libelle,
               float x, float y, float largeur, float hauteur, unsigned int tailleTexte)
    : zone({x, y}, {largeur, hauteur}),
      texte(creerTexte(police, libelle, tailleTexte, sf::Color::White))
{
    fond.setPosition({x, y});
    fond.setSize({largeur, hauteur});
    fond.setFillColor(sf::Color(60, 110, 170));
    fond.setOutlineThickness(2.f);
    fond.setOutlineColor(sf::Color(30, 60, 100));

    fondSurvole = fond;
    fondSurvole.setFillColor(sf::Color(90, 150, 215));

    centrerTexte(texte, x + largeur / 2.f, y + hauteur / 2.f);
}

bool Bouton::contient(sf::Vector2f point) const
{
    return zone.contains(point);
}

void Bouton::dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const
{
    if (contient(souris))
        fenetre.draw(fondSurvole);
    else
        fenetre.draw(fond);
    fenetre.draw(texte);
}
