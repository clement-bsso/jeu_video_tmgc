#ifndef AFFICHAGE_CREATURE_HPP
#define AFFICHAGE_CREATURE_HPP

#include <string>
#include <SFML/Graphics.hpp>
#include "Creature.hpp"
#include "Promenade.hpp"
#include "DessinCreature.hpp"
#include "Bulle.hpp"

// Affiche une créature et gère ses animations. Elle ne modifie jamais la créature.
//
// Elle coordonne trois objets qui ont chacun un seul rôle :
//   - promenade : où est la créature et dans quel sens elle marche ;
//   - dessin    : à quoi ressemble son corps ;
//   - bulle     : ce qu'elle dit.
// Elle garde seulement les minuteurs des animations (réaction, évolution) et le saut.
class AffichageCreature
{
public:
    AffichageCreature(const sf::Font& police, float xMin, float xMax);

    // Avance les animations et prépare tout ce qui sera dessiné
    void mettreAJour(float dt, const Creature& creature);
    void dessiner(sf::RenderWindow& fenetre, const Creature& creature) const;

    void reagir(const std::string& texte);  // petite bulle + sauts après une action du joueur
    void lancerAnimationEvolution();        // la créature clignote pendant qu'elle évolue
    void replacerAuCentre();

private:
    std::string choisirTexteBulle(const Creature& creature) const;

    Promenade promenade;
    DessinCreature dessin;
    Bulle bulle;

    float temps;                // temps écoulé, sert de base à toutes les animations
    float tempsReaction;        // temps restant pour la réaction en cours
    std::string texteReaction;
    float tempsEvolution;       // temps restant pour l'animation d'évolution
    float saut;                 // hauteur du saut, préparée dans mettreAJour
};

#endif
