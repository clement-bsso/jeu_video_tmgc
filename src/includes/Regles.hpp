#ifndef REGLES_HPP
#define REGLES_HPP

#include <string>

// Ce fichier décrit CE QUI EXISTE dans le jeu : les besoins, les stades, les formes,
// les états de la créature et les actions du joueur.
// Chaque élément a une "fiche" qui regroupe toutes ses informations au même endroit.
//
// Pour ajouter un élément plus tard (un besoin, un stade, une forme...) :
//   1. ajouter sa valeur dans l'enum ci-dessous,
//   2. remplir sa fiche dans Regles.cpp.
// Si on oublie l'étape 2, g++ -Wall prévient : "enumeration value not handled in switch".
//
// Les nombres de réglage (vitesses, seuils, gains) restent dans Parametres.hpp.

// --- Les états ---
// La créature peut en avoir plusieurs en même temps.
enum class Etat
{
    MORIBONDE, MALADE, AFFAMEE, SALE, TRISTE,
    EN_PLEINE_FORME, HEUREUSE, REPUE, PROPRE,
    NORMALE
};

struct FicheEtat
{
    std::string nom;            // affiché dans le panneau des états
    bool negatif;               // pastille rouge si true, verte sinon
    std::string plainte;        // ce que dit la créature dans sa bulle ("" : rien)
};

FicheEtat ficheEtat(Etat etat);

// --- Les besoins ---
// Ce n'est pas un "enum class" : on s'en sert comme numéro de case dans le tableau
// des besoins de la créature. NB_BESOINS reste en dernier, il vaut le nombre de besoins.
enum TypeBesoin { FAIM, PROPRETE, BONHEUR, NB_BESOINS };

struct FicheBesoin
{
    std::string nom;
    float vitesse;              // points perdus par seconde de jeu
    Etat etatVide;              // état quand la jauge est presque vide
    Etat etatPlein;             // état quand la jauge est presque pleine
};

FicheBesoin ficheBesoin(TypeBesoin type);

// --- Les stades d'évolution ---
enum class Stade { BEBE, ADO, ADULTE };

struct FicheStade
{
    std::string nom;
    float ageEvolution;         // âge (en jours) du passage au stade suivant, -1 : dernier stade
    Stade stadeSuivant;
};

FicheStade ficheStade(Stade stade);

// --- Les formes ---
// Décidées à chaque évolution d'après les besoins (voir Creature::calculerForme).
// Leur apparence est décrite dans AffichageCreature.cpp.
enum class Forme { FAVORABLE, NEUTRE, DEFAVORABLE };

std::string nomForme(Forme forme);

// --- Les causes de mort ---
enum class CauseMort { AUCUNE, VIEILLESSE, NEGLIGENCE };

// --- Les actions du joueur (boutons du bas de l'écran) ---
enum class Action { AUCUNE, NOURRIR, NETTOYER, JOUER };

struct FicheAction
{
    std::string libelle;        // texte du bouton
    TypeBesoin besoin;          // besoin rempli par l'action
    float gain;
    std::string reaction;       // ce que répond la créature
};

FicheAction ficheAction(Action action);

#endif
