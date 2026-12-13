#include "EcranFin.hpp"
#include "Outils.hpp"

const sf::Color NOIR(40, 40, 40);

EcranFin::EcranFin(Partie& partie)
    : Ecran(partie, TypeEcran::FIN),
      boutonRecommencer(partie.police, "Nouvelle partie", 365.f, 225.f, 170.f, 45.f)
{
}

TypeEcran EcranFin::gererClic(sf::Vector2f souris)
{
    if (boutonRecommencer.contient(souris))
        return TypeEcran::TITRE;
    return type;
}

void EcranFin::dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const
{
    const Creature& creature = partie.creature;
    std::string cause = "de vieillesse";
    if (creature.getCauseMort() == CauseMort::NEGLIGENCE)
        cause = "de négligence";

    partie.dessinerScene(fenetre, souris);

    // Le panneau est placé en haut pour qu'on voie encore la créature en dessous
    dessinerPanneau(fenetre, 230.f, 90.f, 440.f, 200.f);
    dessinerTexteCentre(fenetre, partie.police, creature.getNom() + " est morte " + cause,
                        22, NOIR, 450.f, 135.f);
    dessinerTexteCentre(fenetre, partie.police,
                        "Elle a vécu " + enTexte(creature.getAge(), 1) + " jours (stade "
                        + ficheStade(creature.getStade()).nom + ")",
                        16, NOIR, 450.f, 180.f);
    boutonRecommencer.dessiner(fenetre, souris);
}
