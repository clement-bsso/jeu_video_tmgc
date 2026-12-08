#ifndef ECRAN_PRINCIPAL_HPP
#define ECRAN_PRINCIPAL_HPP

#include "Ecran.hpp"

// L'écran de jeu : la créature vit, le joueur s'en occupe avec les boutons d'action.
// C'est le seul écran où le temps de la créature avance.
class EcranPrincipal : public Ecran
{
public:
    EcranPrincipal(Partie& partie);

    TypeEcran gererClic(sf::Vector2f souris) override;
    TypeEcran gererTouche(sf::Keyboard::Key touche) override;
    TypeEcran mettreAJour() override;
    void dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const override;
};

#endif
