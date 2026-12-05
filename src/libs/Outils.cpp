#include "Outils.hpp"
#include <sstream>
#include <iomanip>

sf::String utf8(const std::string& texte)
{
    return sf::String::fromUtf8(texte.begin(), texte.end());
}

std::string enTexte(float valeur, int decimales)
{
    std::ostringstream flux;
    flux << std::fixed << std::setprecision(decimales) << valeur;
    return flux.str();
}

sf::Text creerTexte(const sf::Font& police, const std::string& contenu,
                    unsigned int taille, sf::Color couleur)
{
    sf::Text texte(police, utf8(contenu), taille);
    texte.setFillColor(couleur);
    return texte;
}

void centrerTexte(sf::Text& texte, float x, float y)
{
    sf::FloatRect cadre = texte.getLocalBounds();
    texte.setOrigin({cadre.position.x + cadre.size.x / 2.f, cadre.position.y + cadre.size.y / 2.f});
    texte.setPosition({x, y});
}

void dessinerTexte(sf::RenderWindow& fenetre, const sf::Font& police, const std::string& contenu,
                   unsigned int taille, sf::Color couleur, float x, float y)
{
    sf::Text texte = creerTexte(police, contenu, taille, couleur);
    texte.setPosition({x, y});
    fenetre.draw(texte);
}

void dessinerTexteCentre(sf::RenderWindow& fenetre, const sf::Font& police, const std::string& contenu,
                         unsigned int taille, sf::Color couleur, float x, float y)
{
    sf::Text texte = creerTexte(police, contenu, taille, couleur);
    centrerTexte(texte, x, y);
    fenetre.draw(texte);
}

void dessinerRectangle(sf::RenderWindow& fenetre, float x, float y, float largeur, float hauteur,
                       sf::Color couleur, sf::Color contour)
{
    sf::RectangleShape rectangle(sf::Vector2f(largeur, hauteur));
    rectangle.setPosition({x, y});
    rectangle.setFillColor(couleur);
    if (contour != sf::Color::Transparent)
    {
        rectangle.setOutlineThickness(2.f);
        rectangle.setOutlineColor(contour);
    }
    fenetre.draw(rectangle);
}
