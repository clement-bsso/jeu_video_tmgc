#ifndef ECRAN_HPP
#define ECRAN_HPP

#include <SFML/Graphics.hpp>
#include "Partie.hpp"

// Les différents écrans du jeu
enum class TypeEcran { TITRE, PRINCIPAL, CHOIX_MINI_JEU, MINI_JEU, FIN };

// Classe de base abstraite de tous les écrans (même principe que MiniJeu).
//
// Jeu ne connaît que cette classe : il transmet les clics et les touches à l'écran affiché,
// sans savoir lequel c'est. Chaque méthode renvoie l'écran à afficher ensuite :
// l'écran renvoie son propre type pour rester affiché.
class Ecran
{
public:
    Ecran(Partie& partie, TypeEcran type);
    virtual ~Ecran();

    // Chaque écran DOIT dire quoi faire d'un clic et comment se dessiner
    virtual TypeEcran gererClic(sf::Vector2f souris) = 0;
    virtual void dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const = 0;

    // Les autres ont un comportement par défaut (ne rien faire) que l'écran peut redéfinir
    virtual TypeEcran gererTouche(sf::Keyboard::Key touche);
    virtual void gererTexte(char32_t caractere);
    virtual TypeEcran mettreAJour();

protected:
    // Assombrit la scène et dessine un panneau clair par-dessus
    void dessinerPanneau(sf::RenderWindow& fenetre, float x, float y, float largeur, float hauteur) const;

    Partie& partie;         // les objets partagés (créature, scène, mini-jeux)
    TypeEcran type;         // le type de cet écran, renvoyé pour rester affiché
};

#endif
