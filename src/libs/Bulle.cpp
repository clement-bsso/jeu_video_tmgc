#include "Bulle.hpp"
#include "Outils.hpp"

Bulle::Bulle(const sf::Font& police)
    : texte(creerTexte(police, "", 15, sf::Color(40, 40, 40)))
{
    fond.setFillColor(sf::Color::White);
    fond.setOutlineThickness(2.f);
    fond.setOutlineColor(sf::Color(60, 60, 60));
}

void Bulle::mettreAJour(const std::string& nouveauTexte, float x, float y)
{
    if (nouveauTexte != texteActuel)
    {
        texteActuel = nouveauTexte;
        texte.setString(utf8(nouveauTexte));
        centrerTexte(texte, 0.f, 0.f);
        fond.setSize({texte.getLocalBounds().size.x + 24.f, 30.f});
    }

    texte.setPosition({x, y});
    fond.setPosition({x - fond.getSize().x / 2.f, y - 15.f});
}

void Bulle::dessiner(sf::RenderWindow& fenetre) const
{
    if (texteActuel.empty())
        return;
    fenetre.draw(fond);
    fenetre.draw(texte);
}
