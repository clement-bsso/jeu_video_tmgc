#include "EcranMiniJeu.hpp"
#include "Parametres.hpp"

EcranMiniJeu::EcranMiniJeu(Partie& partie)
    : Ecran(partie, TypeEcran::MINI_JEU),
      boutonRetour(partie.police, "Retour", 375.f, 455.f, 150.f, 45.f)
{
}

TypeEcran EcranMiniJeu::gererClic(sf::Vector2f souris)
{
    MiniJeu* miniJeu = partie.miniJeuEnCours;

    // Pendant la partie, le clic va au mini-jeu : c'est le bon gererClic() qui est appelé
    if (!miniJeu->estTermine())
    {
        miniJeu->gererClic(souris);
        return type;
    }

    if (boutonRetour.contient(souris))
    {
        appliquerResultat();
        return TypeEcran::PRINCIPAL;
    }
    return type;
}

// Retour au jeu principal : le résultat du mini-jeu fait monter le bonheur
void EcranMiniJeu::appliquerResultat()
{
    Creature& creature = partie.creature;
    AffichageCreature& affichage = partie.affichageCreature;

    switch (partie.miniJeuEnCours->getResultat())
    {
        case Resultat::VICTOIRE:
            creature.ajouterAuBesoin(BONHEUR, GAIN_VICTOIRE);
            affichage.reagir("Bravo, bien joué !");
            break;

        case Resultat::EGALITE:
            creature.ajouterAuBesoin(BONHEUR, GAIN_EGALITE);
            affichage.reagir("Match nul, c'était sympa !");
            break;

        case Resultat::DEFAITE:
            creature.ajouterAuBesoin(BONHEUR, GAIN_DEFAITE);
            affichage.reagir("J'ai gagné, hi hi !");
            break;
    }
}

void EcranMiniJeu::dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const
{
    partie.dessinerScene(fenetre, souris);
    dessinerPanneau(fenetre, 200.f, 80.f, 500.f, 440.f);
    partie.miniJeuEnCours->dessiner(fenetre, souris);

    if (partie.miniJeuEnCours->estTermine())
        boutonRetour.dessiner(fenetre, souris);
}
