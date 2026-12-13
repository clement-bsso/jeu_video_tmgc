#include "AffichageCreature.hpp"
#include "Formes.hpp"
#include "Parametres.hpp"
#include <cmath>

AffichageCreature::AffichageCreature(const sf::Font& police, float xMin, float xMax)
    : promenade(xMin, xMax), bulle(police),
      temps(0.f), tempsReaction(0.f), tempsEvolution(0.f), saut(0.f)
{
}

void AffichageCreature::replacerAuCentre()
{
    promenade.replacerAuCentre();
    tempsReaction = 0.f;
    tempsEvolution = 0.f;
}

void AffichageCreature::reagir(const std::string& texte)
{
    texteReaction = texte;
    tempsReaction = 2.f;
}

void AffichageCreature::lancerAnimationEvolution()
{
    tempsEvolution = 2.f;
}

// ---------------------------------------------------------------------------
// Mise à jour : animations et préparation du dessin
// ---------------------------------------------------------------------------

void AffichageCreature::mettreAJour(float dt, const Creature& creature)
{
    // 1. Le temps des animations avance
    temps += dt;
    if (tempsReaction > 0.f)  tempsReaction -= dt;
    if (tempsEvolution > 0.f) tempsEvolution -= dt;

    // 2. Elle se promène, sauf si elle va trop mal ou qu'elle est en train d'évoluer
    bool peutMarcher = creature.estVivante()
                    && !creature.aEtat(Etat::MALADE)
                    && !creature.aEtat(Etat::MORIBONDE)
                    && tempsEvolution <= 0.f;
    promenade.avancer(dt, peutMarcher);

    // 3. Le dessin prépare sa couleur et sa taille (pendant une évolution, elle clignote en blanc)
    bool clignote = tempsEvolution > 0.f && static_cast<int>(tempsEvolution * 10.f) % 2 == 0;
    dessin.preparer(creature, temps, promenade.estEnMarche(), tempsReaction > 0.f, clignote);

    // 4. Elle sautille quand elle réagit à une action ou qu'elle est en pleine forme
    saut = 0.f;
    if (tempsReaction > 0.f)
        saut = std::abs(std::sin(temps * 10.f)) * 25.f;
    else if (creature.aEtat(Etat::EN_PLEINE_FORME))
        saut = std::abs(std::sin(temps * 6.f)) * 10.f;

    // 5. La bulle suit la créature, au-dessus de sa tête
    float y = HAUTEUR_SOL - (saut + 150.f * dessin.getTaille()) - 30.f;
    bulle.mettreAJour(choisirTexteBulle(creature), promenade.getX(), y);
}

std::string AffichageCreature::choisirTexteBulle(const Creature& creature) const
{
    if (!creature.estVivante())
        return "";
    if (tempsReaction > 0.f)
        return texteReaction;

    // Sinon elle se plaint de son problème le plus grave (la fiche dit quoi dire)
    return ficheEtat(creature.getEtats().front()).plainte;
}

// ---------------------------------------------------------------------------
// Dessin
// ---------------------------------------------------------------------------

void AffichageCreature::dessiner(sf::RenderWindow& fenetre, const Creature& creature) const
{
    float x = promenade.getX();
    float taille = dessin.getTaille();

    // Ombre au sol (elle ne saute pas, elle)
    Formes::ellipse(fenetre, sf::Transform::Identity, x, HAUTEUR_SOL + 4.f,
                    50.f * taille, 8.f * taille, sf::Color(0, 0, 0, 60));

    // Le repère place la créature, la grossit selon son stade
    // et la retourne quand elle marche vers la gauche.
    sf::Transform repere;
    repere.translate({x, HAUTEUR_SOL - saut});
    repere.scale({promenade.getDirection() * taille, taille});

    dessin.dessiner(fenetre, repere, creature);
    bulle.dessiner(fenetre);
}
