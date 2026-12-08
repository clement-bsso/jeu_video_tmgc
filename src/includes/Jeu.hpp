#ifndef JEU_HPP
#define JEU_HPP

#include <memory>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Partie.hpp"
#include "Ecran.hpp"

// La classe principale : elle possède la fenêtre et fait tourner la boucle
// (événements -> mise à jour -> dessin).
// Tout le reste est délégué à l'écran affiché, sans savoir lequel c'est.
//
// Règle suivie partout : mettreAJour() calcule et prépare, dessiner() ne fait qu'afficher.
class Jeu
{
public:
    Jeu(const sf::Font& police);
    void lancer();

private:
    // Les trois étapes de la boucle principale
    void gererEvenements();
    void mettreAJour();
    void dessiner();

    Ecran& ecran();     // l'écran affiché en ce moment

    sf::RenderWindow fenetre;
    Partie partie;

    // Un objet par écran, rangés dans l'ordre de TypeEcran et vus comme des Ecran
    std::vector<std::unique_ptr<Ecran>> ecrans;
    TypeEcran ecranActuel;
};

#endif
