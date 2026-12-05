#ifndef MODE_DEMO_HPP
#define MODE_DEMO_HPP

#include <vector>
#include <SFML/Graphics.hpp>
#include "Bouton.hpp"
#include "Creature.hpp"
#include "Horloge.hpp"

// Ce que fait un bouton du mode démo
enum class CommandeDemo
{
    MODIFIER_BESOIN,        // ajoute "valeur" au besoin "besoin"
    FIXER_TOUS_LES_BESOINS, // met tous les besoins à "valeur"
    MODIFIER_AGE,           // ajoute "valeur" jours
    RALENTIR, ACCELERER,
    EVOLUER, REINITIALISER
};

// Un bouton du panneau, avec la commande qu'il déclenche et ses paramètres
struct BoutonDemo
{
    Bouton bouton;
    CommandeDemo commande;
    TypeBesoin besoin;      // utilisé seulement par MODIFIER_BESOIN
    float valeur;
};

// Le mode démo (ou "triche") : un panneau de boutons pour tester le jeu rapidement.
// Il permet d'accélérer le temps, de changer l'âge et les besoins de la créature,
// et de déclencher tout de suite la prochaine évolution.
// Tant qu'il n'est pas activé, il n'a aucun effet sur la partie.
class ModeDemo
{
public:
    ModeDemo(const sf::Font& police);

    void basculer(Horloge& horloge);    // active ou désactive le mode
    void desactiver(Horloge& horloge);
    bool estActif() const;

    // Renvoie true si le clic était sur un bouton du panneau
    bool gererClic(sf::Vector2f souris, Creature& creature, Horloge& horloge);

    void mettreAJour(const Creature& creature, const Horloge& horloge);    // textes des valeurs
    void dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const;

private:
    void ajouterLigne(const std::string& texte);
    void ajouterBouton(const std::string& libelle, float x, float largeur,
                       CommandeDemo commande, TypeBesoin besoin, float valeur);
    void appliquer(const BoutonDemo& bouton, Creature& creature, Horloge& horloge);

    const sf::Font& police;
    bool actif;
    sf::RectangleShape panneau;
    sf::Text titre;
    std::vector<sf::Text> textes;       // texte à gauche de chaque ligne
    std::vector<BoutonDemo> boutons;
    int ligneAge;                       // numéros des lignes dont le texte change
    int ligneVitesse;
};

#endif
