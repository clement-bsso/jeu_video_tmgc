#include "Regles.hpp"
#include "Parametres.hpp"

// Chaque fonction renvoie la fiche d'un élément. Le switch n'a pas de "default" exprès :
// si une valeur est ajoutée à l'enum sans sa fiche, g++ -Wall affiche un avertissement.

FicheEtat ficheEtat(Etat etat)
{
    switch (etat)
    {
        case Etat::MORIBONDE:       return { "Moribonde",       true,  "Je me sens très mal..." };
        case Etat::MALADE:          return { "Malade",          true,  "Je suis malade..." };
        case Etat::AFFAMEE:         return { "Affamée",         true,  "J'ai faim !" };
        case Etat::SALE:            return { "Sale",            true,  "Je suis toute sale !" };
        case Etat::TRISTE:          return { "Triste",          true,  "Je m'ennuie..." };
        case Etat::EN_PLEINE_FORME: return { "En pleine forme", false, "" };
        case Etat::HEUREUSE:        return { "Heureuse",        false, "" };
        case Etat::REPUE:           return { "Repue",           false, "" };
        case Etat::PROPRE:          return { "Propre",          false, "" };
        case Etat::NORMALE:         break;
    }
    return { "Normale", false, "" };
}

FicheBesoin ficheBesoin(TypeBesoin type)
{
    switch (type)
    {
        case FAIM:       return { "Faim",     VITESSE_FAIM,     Etat::AFFAMEE, Etat::REPUE };
        case PROPRETE:   return { "Propreté", VITESSE_PROPRETE, Etat::SALE,    Etat::PROPRE };
        case BONHEUR:    return { "Bonheur",  VITESSE_BONHEUR,  Etat::TRISTE,  Etat::HEUREUSE };
        case NB_BESOINS: break;     // ce n'est pas un vrai besoin
    }
    return { "?", 0.f, Etat::NORMALE, Etat::NORMALE };
}

FicheStade ficheStade(Stade stade)
{
    switch (stade)
    {
        case Stade::BEBE:   return { "bébé",   AGE_EVOLUTION_1, Stade::ADO };
        case Stade::ADO:    return { "ado",    AGE_EVOLUTION_2, Stade::ADULTE };
        case Stade::ADULTE: break;
    }
    return { "adulte", -1.f, Stade::ADULTE };   // un adulte n'évolue plus
}

std::string nomForme(Forme forme)
{
    switch (forme)
    {
        case Forme::FAVORABLE:   return "favorable";
        case Forme::DEFAVORABLE: return "défavorable";
        case Forme::NEUTRE:      break;
    }
    return "neutre";
}

FicheAction ficheAction(Action action)
{
    switch (action)
    {
        case Action::NOURRIR:  return { "Nourrir",  FAIM,     GAIN_NOURRIR,  "Miam !" };
        case Action::NETTOYER: return { "Nettoyer", PROPRETE, GAIN_NETTOYER, "Toute propre !" };

        // Jouer ouvre le choix du mini-jeu : c'est le résultat de la partie qui donne du bonheur
        case Action::JOUER:    return { "Jouer",    BONHEUR,  0.f,           "" };
        case Action::AUCUNE:   break;
    }
    return { "", BONHEUR, 0.f, "" };
}
