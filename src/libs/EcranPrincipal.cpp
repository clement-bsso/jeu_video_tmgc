#include "EcranPrincipal.hpp"

EcranPrincipal::EcranPrincipal(Partie& partie)
    : Ecran(partie, TypeEcran::PRINCIPAL)
{
}

TypeEcran EcranPrincipal::gererClic(sf::Vector2f souris)
{
    // Le panneau du mode démo passe en premier s'il est ouvert
    if (partie.modeDemo.gererClic(souris, partie.creature, partie.horloge))
        return type;

    Action action = partie.interfaceJeu.gererClic(souris);
    if (action == Action::AUCUNE)
        return type;

    if (action == Action::JOUER)
        return TypeEcran::CHOIX_MINI_JEU;

    // Les autres actions remplissent un besoin : leur fiche dit lequel et de combien
    FicheAction fiche = ficheAction(action);
    partie.creature.ajouterAuBesoin(fiche.besoin, fiche.gain);
    partie.affichageCreature.reagir(fiche.reaction);
    return type;
}

// F1 (ou Tab) active ou désactive le mode démo
TypeEcran EcranPrincipal::gererTouche(sf::Keyboard::Key touche)
{
    if (touche == sf::Keyboard::Key::F1 || touche == sf::Keyboard::Key::Tab)
        partie.modeDemo.basculer(partie.horloge);
    return type;
}

// Le temps de la créature avance seulement ici : il est en pause sur les autres écrans.
// Accélérer le temps ne coûte rien de plus : on avance d'un plus grand pas, pas plus souvent.
TypeEcran EcranPrincipal::mettreAJour()
{
    Creature& creature = partie.creature;

    bool aEvolue = creature.mettreAJour(partie.horloge.getDtJeu());
    if (aEvolue)
    {
        partie.affichageCreature.lancerAnimationEvolution();
        partie.interfaceJeu.afficherMessage("Évolution " + nomForme(creature.getForme()) + " : "
                                            + creature.getNom() + " devient "
                                            + ficheStade(creature.getStade()).nom + " !");
    }

    if (!creature.estVivante())
        return TypeEcran::FIN;
    return type;
}

void EcranPrincipal::dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const
{
    partie.dessinerScene(fenetre, souris);
}
