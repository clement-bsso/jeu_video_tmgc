#ifndef ECRAN_CHOIX_MINI_JEU_HPP
#define ECRAN_CHOIX_MINI_JEU_HPP

#include <vector>
#include "Ecran.hpp"
#include "Bouton.hpp"

// Le joueur choisit à quel mini-jeu il veut jouer.
// Les boutons sont créés à partir de la liste des mini-jeux : un nouveau mini-jeu
// apparaît ici tout seul.
class EcranChoixMiniJeu : public Ecran
{
public:
    EcranChoixMiniJeu(Partie& partie);

    TypeEcran gererClic(sf::Vector2f souris) override;
    void dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const override;

private:
    std::vector<Bouton> boutonsMiniJeux;    // le bouton numéro i lance partie.miniJeux[i]
    Bouton boutonAnnuler;
};

#endif
