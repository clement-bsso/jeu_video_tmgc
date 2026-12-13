#include "Jeu.hpp"
#include "EcranTitre.hpp"
#include "EcranPrincipal.hpp"
#include "EcranChoixMiniJeu.hpp"
#include "EcranMiniJeu.hpp"
#include "EcranFin.hpp"
#include "Parametres.hpp"
#include <optional>

Jeu::Jeu(const sf::Font& police)
    : fenetre(sf::VideoMode({LARGEUR_FENETRE, HAUTEUR_FENETRE}), "Cesichi",
              sf::Style::Titlebar | sf::Style::Close),
      partie(police),
      ecranActuel(TypeEcran::TITRE)
{
    fenetre.setFramerateLimit(60);

    // Dans le même ordre que l'enum TypeEcran
    ecrans.push_back(std::make_unique<EcranTitre>(partie));
    ecrans.push_back(std::make_unique<EcranPrincipal>(partie));
    ecrans.push_back(std::make_unique<EcranChoixMiniJeu>(partie));
    ecrans.push_back(std::make_unique<EcranMiniJeu>(partie));
    ecrans.push_back(std::make_unique<EcranFin>(partie));
}

// La boucle principale du jeu
void Jeu::lancer()
{
    while (fenetre.isOpen())
    {
        gererEvenements();
        mettreAJour();
        dessiner();
    }
}

Ecran& Jeu::ecran()
{
    return *ecrans[static_cast<int>(ecranActuel)];
}

// Chaque événement est transmis à l'écran affiché, qui répond par l'écran suivant
void Jeu::gererEvenements()
{
    // Avec SFML 3, pollEvent renvoie l'événement suivant (ou rien s'il n'y en a plus),
    // et getIf permet de récupérer ses détails quand il est du type demandé.
    while (const std::optional evenement = fenetre.pollEvent())
    {
        if (evenement->is<sf::Event::Closed>())
        {
            fenetre.close();
        }
        else if (const auto* touche = evenement->getIf<sf::Event::KeyPressed>())
        {
            ecranActuel = ecran().gererTouche(touche->code);
        }
        else if (const auto* saisie = evenement->getIf<sf::Event::TextEntered>())
        {
            ecran().gererTexte(saisie->unicode);
        }
        else if (const auto* clic = evenement->getIf<sf::Event::MouseButtonPressed>())
        {
            if (clic->button == sf::Mouse::Button::Left)
                ecranActuel = ecran().gererClic(fenetre.mapPixelToCoords(clic->position));
        }
    }
}

void Jeu::mettreAJour()
{
    partie.horloge.nouvelleImage();
    ecranActuel = ecran().mettreAJour();    // seul l'écran principal fait vieillir la créature
    partie.mettreAJourScene();
}

// On affiche ce qui a été préparé, du fond vers l'avant
void Jeu::dessiner()
{
    sf::Vector2f souris = fenetre.mapPixelToCoords(sf::Mouse::getPosition(fenetre));

    // On efface directement avec la couleur du ciel : l'écran n'est peint qu'une fois
    fenetre.clear(partie.decor.getCouleurCiel());
    partie.decor.dessiner(fenetre);
    ecran().dessiner(fenetre, souris);
    fenetre.display();
}
