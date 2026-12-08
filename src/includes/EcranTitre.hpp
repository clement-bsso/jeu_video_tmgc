#ifndef ECRAN_TITRE_HPP
#define ECRAN_TITRE_HPP

#include <string>
#include "Ecran.hpp"
#include "Bouton.hpp"

// Premier écran : le joueur tape le nom de sa créature
class EcranTitre : public Ecran
{
public:
    EcranTitre(Partie& partie);

    TypeEcran gererClic(sf::Vector2f souris) override;
    TypeEcran gererTouche(sf::Keyboard::Key touche) override;
    void gererTexte(char32_t caractere) override;
    void dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const override;

private:
    TypeEcran commencer();

    std::string nomSaisi;
    Bouton boutonCommencer;
};

#endif
