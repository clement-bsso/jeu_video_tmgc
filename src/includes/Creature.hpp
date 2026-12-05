#ifndef CREATURE_HPP
#define CREATURE_HPP

#include <string>
#include <vector>
#include "Besoin.hpp"
#include "Regles.hpp"

// La créature : ses besoins, son âge, son stade, sa forme et ses états.
// Cette classe ne contient que la logique du jeu, aucun affichage.
//
// Les besoins sont rangés dans un tableau (une case par TypeBesoin) :
// la classe ne connaît pas "la faim" ou "le bonheur" en particulier,
// elle fait les mêmes calculs sur tous ses besoins.
class Creature
{
public:
    Creature(const std::string& nom);

    // Fait avancer le temps de dt secondes. Renvoie true si la créature vient d'évoluer.
    bool mettreAJour(float dt);
    void reinitialiser();                           // redevient un bébé tout neuf

    // Toutes les modifications des besoins passent par la créature,
    // pour qu'elle puisse recalculer ses états juste après.
    void ajouterAuBesoin(TypeBesoin type, float quantite);  // actions du joueur, mini-jeux
    void fixerBesoin(TypeBesoin type, float valeur);        // mode démo

    // États, du plus grave au moins grave (le premier sert d'état principal)
    const std::vector<Etat>& getEtats() const;
    bool aEtat(Etat etat) const;

    // Accès aux informations
    const std::string& getNom() const;
    const Besoin& getBesoin(TypeBesoin type) const;
    float getAge() const;                           // en jours
    void setAge(float jours);                       // utilisé par le mode démo
    float getAgeProchaineEvolution() const;         // -1 s'il n'y a plus d'évolution
    Stade getStade() const;
    Forme getForme() const;
    bool estVivante() const;
    CauseMort getCauseMort() const;

private:
    void calculerEtats();
    bool verifierEvolution();
    Forme calculerForme() const;
    void verifierMort(float dt);
    int compterBesoinsVides() const;
    int compterBesoinsPleins() const;

    std::string nom;
    std::vector<Besoin> besoins;                    // besoins[FAIM], besoins[PROPRETE]...
    std::vector<Etat> etats;                        // recalculés à chaque changement des besoins
    float age;                                      // en jours
    Stade stade;
    Forme forme;
    bool vivante;
    CauseMort causeMort;
    float tempsMoribonde;                           // secondes passées à la suite dans l'état moribonde
};

#endif
