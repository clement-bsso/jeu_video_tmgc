#include "Ecran.hpp"
#include "Outils.hpp"
#include "Parametres.hpp"

Ecran::Ecran(Partie& partie, TypeEcran type)
    : partie(partie), type(type)
{
}

Ecran::~Ecran()
{
}

// Par défaut, un écran ignore le clavier et reste affiché
TypeEcran Ecran::gererTouche(sf::Keyboard::Key)
{
    return type;
}

void Ecran::gererTexte(char32_t)
{
}

TypeEcran Ecran::mettreAJour()
{
    return type;
}

void Ecran::dessinerPanneau(sf::RenderWindow& fenetre, float x, float y, float largeur, float hauteur) const
{
    dessinerRectangle(fenetre, 0.f, 0.f, LARGEUR_FENETRE, HAUTEUR_FENETRE, sf::Color(0, 0, 0, 120));
    dessinerRectangle(fenetre, x, y, largeur, hauteur, sf::Color(250, 250, 245), sf::Color(60, 60, 60));
}
