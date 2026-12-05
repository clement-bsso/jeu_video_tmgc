#include "Decor.hpp"
#include "Outils.hpp"
#include "Parametres.hpp"
#include <cmath>
#include <cstdint>

const float X_ARBRE = 770.f;

Decor::Decor()
    : soleil(35.f), bouleNuage(26.f), xNuage1(150.f), xNuage2(560.f),
      colline(320.f, 100),          // 100 points pour un contour bien rond
      feuillage(48.f)
{
    soleil.setOrigin({35.f, 35.f});
    soleil.setFillColor(sf::Color(255, 220, 80));

    bouleNuage.setFillColor(sf::Color(255, 255, 255, 230));

    // Les collines sont de grands cercles dont on ne voit que le haut
    colline.setFillColor(sf::Color(95, 170, 95));

    float largeur = static_cast<float>(LARGEUR_FENETRE);
    sol.setPosition({0.f, HAUTEUR_SOL});
    sol.setSize({largeur, HAUTEUR_FENETRE - HAUTEUR_SOL});
    sol.setFillColor(sf::Color(110, 190, 90));
    bordSol.setPosition({0.f, HAUTEUR_SOL});
    bordSol.setSize({largeur, 8.f});
    bordSol.setFillColor(sf::Color(80, 150, 70));

    tronc.setPosition({X_ARBRE - 12.f, HAUTEUR_SOL - 110.f});
    tronc.setSize({24.f, 115.f});
    tronc.setFillColor(sf::Color(120, 80, 45));
    feuillage.setOrigin({48.f, 48.f});
    feuillage.setFillColor(sf::Color(50, 135, 60));
}

void Decor::mettreAJour(float dt, float heure)
{
    xNuage1 += 12.f * dt;
    xNuage2 += 7.f * dt;

    // Un nuage sorti à droite revient par la gauche
    if (xNuage1 > LARGEUR_FENETRE + 80.f) xNuage1 = -120.f;
    if (xNuage2 > LARGEUR_FENETRE + 80.f) xNuage2 = -120.f;

    // lumiere vaut 0 le matin et le soir, 1 à midi
    float lumiere = std::sin(heure * PI);
    float clarte = 0.55f + 0.45f * lumiere;

    // Ciel plus ou moins clair selon l'heure
    couleurCiel = sf::Color(static_cast<std::uint8_t>(135 * clarte),
                            static_cast<std::uint8_t>(206 * clarte),
                            static_cast<std::uint8_t>(235 * clarte));

    // Le soleil va de gauche à droite en montant puis en redescendant
    soleil.setPosition({50.f + heure * 800.f, 300.f - 220.f * lumiere});
}

sf::Color Decor::getCouleurCiel() const
{
    return couleurCiel;
}

void Decor::dessiner(sf::RenderWindow& fenetre) const
{
    fenetre.draw(soleil);

    // Deux nuages de trois boules
    dessinerA(fenetre, bouleNuage, xNuage1, 90.f);
    dessinerA(fenetre, bouleNuage, xNuage1 + 30.f, 76.f);
    dessinerA(fenetre, bouleNuage, xNuage1 + 62.f, 90.f);
    dessinerA(fenetre, bouleNuage, xNuage2, 150.f);
    dessinerA(fenetre, bouleNuage, xNuage2 + 30.f, 136.f);
    dessinerA(fenetre, bouleNuage, xNuage2 + 62.f, 150.f);

    dessinerA(fenetre, colline, -120.f, 390.f);
    dessinerA(fenetre, colline, 430.f, 370.f);
    fenetre.draw(sol);
    fenetre.draw(bordSol);

    // L'arbre : le tronc et trois boules de feuillage
    fenetre.draw(tronc);
    dessinerA(fenetre, feuillage, X_ARBRE - 35.f, HAUTEUR_SOL - 125.f);
    dessinerA(fenetre, feuillage, X_ARBRE + 35.f, HAUTEUR_SOL - 125.f);
    dessinerA(fenetre, feuillage, X_ARBRE, HAUTEUR_SOL - 170.f);
}

// Une transformation déplace la forme au moment du dessin, sans toucher à la forme elle-même :
// c'est ce qui permet de dessiner plusieurs fois la même forme dans une fonction const.
void Decor::dessinerA(sf::RenderWindow& fenetre, const sf::Shape& forme, float x, float y) const
{
    sf::Transform position;
    position.translate({x, y});
    fenetre.draw(forme, position);
}
