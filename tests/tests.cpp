// =============================================================================
// Tests unitaires de Cesichi
// -----------------------------------------------------------------------------
// On vérifie les RÈGLES du jeu sans ouvrir de fenêtre : Creature, Besoin,
// Regles et Promenade ne contiennent aucun code d'affichage (pas de SFML).
//
// Chaque test suit 3 étapes :
//   1. Préparer : on met la créature dans une situation précise
//   2. Agir     : on appelle la méthode à tester
//   3. Vérifier : on compare le résultat avec les règles de Parametres.hpp
//
// Compiler (depuis la racine du projet) :
//   g++ -std=c++17 -Wall -Wextra -Isrc/includes tests/tests.cpp src/libs/Creature.cpp src/libs/Besoin.cpp src/libs/Regles.cpp src/libs/Promenade.cpp -o builds/tests
//
// Lancer :
//   ./builds/tests                 -> tous les tests
//   ./builds/tests evolution       -> seulement le groupe "evolution"
//   ./builds/tests besoins mort    -> plusieurs groupes
//   ./builds/tests liste           -> affiche le nom des groupes
// =============================================================================

#include <iostream>
#include <string>
#include <cmath>
#include "Creature.hpp"
#include "Promenade.hpp"
#include "Parametres.hpp"

// -----------------------------------------------------------------------------
// Outils de test
// -----------------------------------------------------------------------------

int total = 0;      // vérifications lancées
int reussis = 0;    // vérifications réussies

// Affiche [OK] ou [ECHEC] et compte le résultat
void verifier(bool condition, const std::string& nom)
{
    total++;
    if (condition)
        reussis++;
    std::cout << (condition ? "  [OK]    " : "  [ECHEC] ") << nom << "\n";
}

// Compare deux float avec une petite marge (les calculs ne tombent jamais pile)
bool proche(float a, float b)
{
    return std::fabs(a - b) < 0.01f;
}

// Fixe les 3 besoins d'un coup
void fixerBesoins(Creature& c, float faim, float proprete, float bonheur)
{
    c.fixerBesoin(FAIM, faim);
    c.fixerBesoin(PROPRETE, proprete);
    c.fixerBesoin(BONHEUR, bonheur);
}

// =============================================================================
// GROUPE "besoins" : une jauge baisse seule et reste entre 0 et 100
// Code testé : Besoin.cpp
// =============================================================================
void testBesoins()
{
    Besoin faim("Faim", VITESSE_FAIM);                  // démarre à 70

    faim.mettreAJour(10.f);                             // 10 secondes passent
    verifier(proche(faim.getValeur(), 63.f),            // 70 - 0,70 x 10
             "La faim baisse de 0,70 point par seconde");

    faim.ajouter(500.f);
    verifier(proche(faim.getValeur(), 100.f), "Une jauge ne depasse jamais 100");

    faim.ajouter(-500.f);
    verifier(proche(faim.getValeur(), 0.f), "Une jauge ne descend jamais sous 0");

    faim.setValeur(SEUIL_BAS);                          // pile 20
    verifier(faim.estPresqueVide(), "A 20 la jauge est presque vide");

    faim.setValeur(SEUIL_HAUT);                         // pile 80
    verifier(faim.estPresquePlein(), "A 80 la jauge est presque pleine");
}

// =============================================================================
// GROUPE "actions" : les boutons et les mini-jeux remplissent la bonne jauge
// Code testé : ficheAction() (Regles.cpp) + Creature::ajouterAuBesoin()
// =============================================================================
void testActions()
{
    Creature c("Pixel");
    fixerBesoins(c, 50.f, 50.f, 50.f);

    FicheAction nourrir = ficheAction(Action::NOURRIR);  // gain lu dans la fiche
    c.ajouterAuBesoin(nourrir.besoin, nourrir.gain);
    verifier(proche(c.getBesoin(FAIM).getValeur(), 75.f), "Nourrir : faim +25");

    FicheAction nettoyer = ficheAction(Action::NETTOYER);
    c.ajouterAuBesoin(nettoyer.besoin, nettoyer.gain);
    verifier(proche(c.getBesoin(PROPRETE).getValeur(), 80.f), "Nettoyer : proprete +30");

    c.ajouterAuBesoin(BONHEUR, GAIN_VICTOIRE);          // comme EcranMiniJeu.cpp
    verifier(proche(c.getBesoin(BONHEUR).getValeur(), 85.f), "Victoire au mini-jeu : bonheur +35");

    verifier(proche(c.getBesoin(PROPRETE).getValeur(), 80.f),
             "Une action ne touche que sa propre jauge");
}

// =============================================================================
// GROUPE "etats" : la créature réagit à ses jauges
// Code testé : Creature::calculerEtats()
// =============================================================================
void testEtats()
{
    Creature c("Pixel");

    fixerBesoins(c, 90.f, 90.f, 90.f);
    verifier(c.aEtat(Etat::EN_PLEINE_FORME), "3 jauges pleines -> en pleine forme");

    fixerBesoins(c, 10.f, 90.f, 90.f);
    verifier(c.aEtat(Etat::AFFAMEE) && !c.aEtat(Etat::MALADE), "Faim vide -> affamee");

    fixerBesoins(c, 10.f, 10.f, 90.f);
    verifier(c.aEtat(Etat::MALADE), "2 jauges vides -> malade");

    fixerBesoins(c, 10.f, 10.f, 10.f);
    verifier(c.getEtats().front() == Etat::MORIBONDE,
             "3 jauges vides -> moribonde, affiche en premier (le plus grave)");
}

// =============================================================================
// GROUPE "evolution" : LE TEST LE PLUS IMPORTANT
// La façon dont le joueur s'occupe de la créature décide de sa forme.
// Code testé : Creature::verifierEvolution() et Creature::calculerForme()
// =============================================================================

// Place la créature juste avant 6 jours, fixe ses besoins, fait passer 0,1 s
Forme formeApresEvolution(float faim, float proprete, float bonheur)
{
    Creature c("Pixel");
    fixerBesoins(c, faim, proprete, bonheur);
    c.setAge(AGE_EVOLUTION_1 - 0.001f);                 // 5,999 jours
    c.mettreAJour(0.1f);                                // franchit les 6 jours
    return c.getForme();
}

void testEvolution()
{
    Creature c("Pixel");
    c.setAge(AGE_EVOLUTION_1 - 0.001f);
    verifier(c.mettreAJour(0.1f) && c.getStade() == Stade::ADO, "A 6 jours : bebe -> ado");

    c.setAge(AGE_EVOLUTION_2 - 0.001f);
    verifier(c.mettreAJour(0.1f) && c.getStade() == Stade::ADULTE, "A 15 jours : ado -> adulte");

    verifier(formeApresEvolution(90, 90, 90) == Forme::FAVORABLE,
             "Bien soignee (tout >= 60) -> forme favorable");
    verifier(formeApresEvolution(50, 50, 50) == Forme::NEUTRE,
             "Soins moyens -> forme neutre");
    verifier(formeApresEvolution(90, 90, 10) == Forme::DEFAVORABLE,
             "Un seul besoin neglige (< 30) -> forme defavorable");
}

// =============================================================================
// GROUPE "mort" : vieillesse, négligence, et seconde chance
// Code testé : Creature::verifierMort()
// =============================================================================
void testMort()
{
    Creature vieille("Pixel");
    vieille.setAge(AGE_MORT - 0.001f);
    vieille.mettreAJour(1.f);
    verifier(vieille.getCauseMort() == CauseMort::VIEILLESSE, "A 30 jours : mort de vieillesse");

    Creature negligee("Pixel");
    fixerBesoins(negligee, 0.f, 0.f, 0.f);
    for (int s = 0; s < 31; s++)                        // 31 secondes moribonde
        negligee.mettreAJour(1.f);
    verifier(negligee.getCauseMort() == CauseMort::NEGLIGENCE,
             "Moribonde pendant 30 s -> mort de negligence");

    negligee.ajouterAuBesoin(FAIM, 50.f);
    verifier(proche(negligee.getBesoin(FAIM).getValeur(), 0.f),
             "Une creature morte ne reagit plus aux boutons");

    Creature sauvee("Pixel");                           // seconde chance
    fixerBesoins(sauvee, 0.f, 0.f, 0.f);
    for (int s = 0; s < 20; s++) sauvee.mettreAJour(1.f);   // 20 s moribonde
    sauvee.ajouterAuBesoin(FAIM, 50.f);                     // le joueur la nourrit
    for (int s = 0; s < 20; s++) sauvee.mettreAJour(1.f);   // 20 s de plus
    verifier(sauvee.estVivante(), "Soignee a temps, la creature survit (compteur remis a 0)");

    sauvee.reinitialiser();                             // bouton "Nouvelle partie"
    verifier(sauvee.estVivante() && sauvee.getStade() == Stade::BEBE && proche(sauvee.getAge(), 0.f),
             "Nouvelle partie : la creature redevient un bebe");
}

// =============================================================================
// GROUPE "promenade" : déplacement et demi-tour aux bords
// Code testé : Promenade::avancer()
// =============================================================================
void testPromenade()
{
    Promenade p(0.f, 100.f);                            // zone de 0 à 100 pixels
    verifier(proche(p.getX(), 50.f), "Elle demarre au milieu de sa zone");

    p.avancer(1.f, false);                              // malade : ne peut pas marcher
    verifier(proche(p.getX(), 50.f) && !p.estEnMarche(), "Elle ne bouge pas si elle ne peut pas marcher");

    p.avancer(100.f, true);
    verifier(proche(p.getX(), 100.f) && p.getDirection() == -1, "Demi-tour au bord droit");

    p.avancer(100.f, true);
    verifier(proche(p.getX(), 0.f) && p.getDirection() == 1, "Demi-tour au bord gauche");
}

// =============================================================================
// GROUPE "partie" : deux parties complètes simulées, du début à la fin
// Preuve que toutes les règles fonctionnent ENSEMBLE.
// =============================================================================
void testPartie()
{
    // Joueur attentif : il remplit une jauge dès qu'elle passe sous 70
    Creature soignee("Pixel");
    for (int i = 0; i < 3200; i++)                      // 320 s = 16 jours de jeu
    {
        soignee.mettreAJour(0.1f);
        if (soignee.getBesoin(FAIM).getValeur() < 70.f)     soignee.ajouterAuBesoin(FAIM, GAIN_NOURRIR);
        if (soignee.getBesoin(PROPRETE).getValeur() < 70.f) soignee.ajouterAuBesoin(PROPRETE, GAIN_NETTOYER);
        if (soignee.getBesoin(BONHEUR).getValeur() < 70.f)  soignee.ajouterAuBesoin(BONHEUR, GAIN_VICTOIRE);
    }
    verifier(soignee.estVivante() && soignee.getStade() == Stade::ADULTE
             && soignee.getForme() == Forme::FAVORABLE,
             "Joueur attentif : adulte, en forme favorable, toujours vivante");

    // Joueur absent : il ne fait rien
    Creature abandonnee("Pixel");
    for (int i = 0; i < 3200; i++)
        abandonnee.mettreAJour(0.1f);
    verifier(abandonnee.getForme() == Forme::DEFAVORABLE
             && abandonnee.getCauseMort() == CauseMort::NEGLIGENCE,
             "Joueur absent : forme defavorable puis mort de negligence");
}

// =============================================================================
// Programme principal : lance tous les groupes, ou seulement ceux demandés
// =============================================================================

struct Groupe
{
    std::string nom;
    void (*lancer)();       // la fonction de test à appeler
};

const Groupe GROUPES[] = {
    { "besoins",   testBesoins },
    { "actions",   testActions },
    { "etats",     testEtats },
    { "evolution", testEvolution },
    { "mort",      testMort },
    { "promenade", testPromenade },
    { "partie",    testPartie },
};

int main(int argc, char* argv[])
{
    // ./builds/tests liste : on affiche juste les noms
    if (argc == 2 && std::string(argv[1]) == "liste")
    {
        for (const Groupe& g : GROUPES)
            std::cout << g.nom << "\n";
        return 0;
    }

    for (const Groupe& g : GROUPES)
    {
        // Sans argument : tout lancer. Avec arguments : seulement les groupes cités.
        bool demande = (argc == 1);
        for (int i = 1; i < argc; i++)
        {
            if (std::string(argv[i]) == g.nom)
                demande = true;
        }

        if (demande)
        {
            std::cout << "== " << g.nom << " ==\n";
            g.lancer();
        }
    }

    if (total == 0)
    {
        std::cout << "Aucun groupe trouve. Tapez : ./builds/tests liste\n";
        return 1;
    }

    std::cout << "\n" << reussis << " / " << total << " tests reussis\n";
    return (reussis == total) ? 0 : 1;      // 0 = tout est bon
}
