#ifndef BULLE_HPP
#define BULLE_HPP

#include <string>
#include <SFML/Graphics.hpp>

// La bulle de texte au-dessus de la créature ("Miam !", "J'ai faim !"...).
// Le texte et la largeur ne sont recalculés que quand la phrase change ;
// à chaque image on ne fait que déplacer la bulle pour suivre la créature.
class Bulle
{
public:
    Bulle(const sf::Font& police);

    void mettreAJour(const std::string& texte, float x, float y);   // (x, y) : milieu de la bulle
    void dessiner(sf::RenderWindow& fenetre) const;                 // rien si le texte est vide

private:
    std::string texteActuel;
    sf::Text texte;
    sf::RectangleShape fond;
};

#endif
