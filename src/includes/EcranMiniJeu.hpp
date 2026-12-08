#ifndef ECRAN_MINI_JEU_HPP
#define ECRAN_MINI_JEU_HPP

#include "Ecran.hpp"
#include "Bouton.hpp"

// Affiche le mini-jeu en cours, quel qu'il soit (polymorphisme : on ne connaît que MiniJeu).
// À la fin, le résultat fait monter le bonheur de la créature.
class EcranMiniJeu : public Ecran
{
public:
    EcranMiniJeu(Partie& partie);

    TypeEcran gererClic(sf::Vector2f souris) override;
    void dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const override;

private:
    void appliquerResultat();

    Bouton boutonRetour;
};

#endif
