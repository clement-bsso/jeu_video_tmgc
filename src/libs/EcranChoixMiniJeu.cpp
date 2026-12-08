#include "EcranChoixMiniJeu.hpp"
#include "Outils.hpp"
#include "Parametres.hpp"

EcranChoixMiniJeu::EcranChoixMiniJeu(Partie& partie)
    : Ecran(partie, TypeEcran::CHOIX_MINI_JEU),
      boutonAnnuler(partie.police, "Annuler", 375.f, 365.f, 150.f, 40.f)
{
    // Un bouton par mini-jeu, côte à côte et centrés dans le panneau
    const float LARGEUR = 150.f;
    const float ECART = 20.f;
    std::size_t nombre = partie.miniJeux.size();
    float largeurTotale = nombre * LARGEUR + (nombre - 1) * ECART;
    float x = LARGEUR_FENETRE / 2.f - largeurTotale / 2.f;
    for (const std::unique_ptr<MiniJeu>& miniJeu : partie.miniJeux)
    {
        boutonsMiniJeux.push_back(Bouton(partie.police, miniJeu->getNom(), x, 290.f, LARGEUR, 50.f));
        x += LARGEUR + ECART;
    }
}

TypeEcran EcranChoixMiniJeu::gererClic(sf::Vector2f souris)
{
    for (std::size_t i = 0; i < boutonsMiniJeux.size(); i++)
    {
        if (boutonsMiniJeux[i].contient(souris))
        {
            partie.miniJeuEnCours = partie.miniJeux[i].get();
            partie.miniJeuEnCours->demarrer();
            return TypeEcran::MINI_JEU;
        }
    }

    if (boutonAnnuler.contient(souris))
        return TypeEcran::PRINCIPAL;
    return type;
}

void EcranChoixMiniJeu::dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const
{
    partie.dessinerScene(fenetre, souris);
    dessinerPanneau(fenetre, 250.f, 190.f, 400.f, 240.f);
    dessinerTexteCentre(fenetre, partie.police, "À quoi veux-tu jouer ?", 22,
                        sf::Color(40, 40, 40), 450.f, 240.f);
    for (const Bouton& bouton : boutonsMiniJeux)
        bouton.dessiner(fenetre, souris);
    boutonAnnuler.dessiner(fenetre, souris);
}
