#include "Jauge.hpp"
#include "Outils.hpp"
#include "Parametres.hpp"

const float ECART_BARRE = 83.f;         // distance entre le nom et le début de la barre
const float LARGEUR_BARRE = 110.f;
const sf::Color COULEUR_TEXTE(40, 40, 40);

Jauge::Jauge(const sf::Font& police, const std::string& nom, float x, float y)
    : texteNom(creerTexte(police, nom, 14, COULEUR_TEXTE)),
      texteValeur(creerTexte(police, "", 14, COULEUR_TEXTE))
{
    float xBarre = x + ECART_BARRE;
    texteNom.setPosition({x, y});
    texteValeur.setPosition({xBarre + LARGEUR_BARRE + 10.f, y});

    fond.setPosition({xBarre, y + 2.f});
    fond.setSize({LARGEUR_BARRE, 14.f});
    fond.setFillColor(sf::Color(225, 225, 225));
    fond.setOutlineThickness(2.f);
    fond.setOutlineColor(sf::Color(90, 90, 90));

    barre.setPosition({xBarre, y + 2.f});
}

void Jauge::mettreAJour(float valeur)
{
    // Vert quand tout va bien, orange quand ça baisse, rouge quand c'est presque vide
    sf::Color couleur(70, 190, 90);
    if (valeur <= SEUIL_BAS)     couleur = sf::Color(220, 60, 60);
    else if (valeur < 50.f)      couleur = sf::Color(240, 160, 40);

    barre.setSize({LARGEUR_BARRE * valeur / 100.f, 14.f});
    barre.setFillColor(couleur);

    // SFML ne recalcule l'image du texte que si le contenu a vraiment changé
    texteValeur.setString(enTexte(valeur));
}

void Jauge::dessiner(sf::RenderWindow& fenetre) const
{
    fenetre.draw(texteNom);
    fenetre.draw(fond);
    fenetre.draw(barre);
    fenetre.draw(texteValeur);
}
