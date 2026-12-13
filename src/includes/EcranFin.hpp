#ifndef ECRAN_FIN_HPP
#define ECRAN_FIN_HPP

#include "Ecran.hpp"
#include "Bouton.hpp"

// La créature est morte : on affiche la cause et on propose de recommencer
class EcranFin : public Ecran
{
public:
    EcranFin(Partie& partie);

    TypeEcran gererClic(sf::Vector2f souris) override;
    void dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const override;

private:
    Bouton boutonRecommencer;
};

#endif
