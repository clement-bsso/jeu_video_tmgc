#include "Partie.hpp"
#include "Chifoumi.hpp"
#include "Morpion.hpp"
#include <cmath>

// Zone dans laquelle la créature se promène
const float X_MIN_CREATURE = 345.f;
const float X_MAX_CREATURE = 555.f;

Partie::Partie(const sf::Font& police)
    : police(police),
      creature("Cesichi"),
      affichageCreature(police, X_MIN_CREATURE, X_MAX_CREATURE),
      interfaceJeu(police),
      modeDemo(police),
      miniJeuEnCours(nullptr)
{
    // La liste des mini-jeux. Pour en ajouter un, c'est la seule ligne à écrire.
    miniJeux.push_back(std::make_unique<Chifoumi>(police));
    miniJeux.push_back(std::make_unique<Morpion>(police));
}

void Partie::nouvellePartie(const std::string& nom)
{
    creature = Creature(nom);
    affichageCreature.replacerAuCentre();
    interfaceJeu.effacerMessage();
    modeDemo.desactiver(horloge);
}

// Les animations tournent toujours à vitesse normale, quel que soit l'écran affiché
void Partie::mettreAJourScene()
{
    float dtReel = horloge.getDtReel();

    // L'heure de la journée est la partie décimale de l'âge (âge 3,25 -> un quart de la journée)
    float heure = creature.getAge() - std::floor(creature.getAge());

    decor.mettreAJour(dtReel, heure);
    affichageCreature.mettreAJour(dtReel, creature);
    interfaceJeu.mettreAJour(dtReel, creature);
    modeDemo.mettreAJour(creature, horloge);
}

// La créature et l'interface, qu'on voit derrière tous les écrans sauf l'écran titre
void Partie::dessinerScene(sf::RenderWindow& fenetre, sf::Vector2f souris) const
{
    affichageCreature.dessiner(fenetre, creature);
    interfaceJeu.dessiner(fenetre, souris);
    modeDemo.dessiner(fenetre, souris);
}
