#ifndef INTERFACE_HPP
#define INTERFACE_HPP

#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "Bouton.hpp"
#include "Jauge.hpp"
#include "Creature.hpp"

// Tout ce qui s'affiche par-dessus la scène pendant la partie :
// les informations sur la créature, les jauges, les états et les boutons d'action.
//
// mettreAJour() prépare les textes à partir de la créature, dessiner() se contente de les afficher.
// Les jauges et les boutons sont créés à partir des fiches (Regles.hpp) :
// un nouveau besoin ou une nouvelle action apparaît ici sans toucher à cette classe.
class Interface
{
public:
    Interface(const sf::Font& police);

    Action gererClic(sf::Vector2f souris) const;    // quel bouton a été cliqué ?

    void afficherMessage(const std::string& texte); // bandeau temporaire en haut de l'écran
    void effacerMessage();

    void mettreAJour(float dt, const Creature& creature);
    void dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const;

private:
    void mettreAJourInfos(const Creature& creature);
    void mettreAJourEtats(const Creature& creature);

    const sf::Font& police;

    // Boutons d'action : le bouton numéro i déclenche actions[i]
    std::vector<Action> actions;
    std::vector<Bouton> boutonsActions;

    // Panneau de gauche
    sf::RectangleShape panneau;
    sf::Text texteNom;
    sf::Text texteAge;
    sf::Text texteStade;
    sf::Text texteEvolution;
    std::vector<Jauge> jauges;              // une par besoin
    sf::Text titreEtats;
    std::vector<Etat> etatsAffiches;        // pour savoir si la liste a changé
    std::vector<sf::Text> textesEtats;
    std::vector<sf::CircleShape> pastilles;

    sf::Text aideDemo;

    // Bandeau de message
    sf::RectangleShape fondMessage;
    sf::Text texteMessage;
    float tempsMessage;                     // temps d'affichage restant
};

#endif
