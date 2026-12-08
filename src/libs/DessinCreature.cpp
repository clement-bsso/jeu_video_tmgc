#include "DessinCreature.hpp"
#include "Formes.hpp"
#include <cmath>
#include <algorithm>
#include <cstdint>

const sf::Color COULEUR_BEBE(140, 210, 120);    // vert clair, avant la première évolution
const sf::Color GRIS(150, 150, 150);

// ---------------------------------------------------------------------------
// Apparence des formes et des stades
// ---------------------------------------------------------------------------
// Le dessin ne teste jamais "est-ce la forme favorable ?" : il lit la fiche d'apparence
// ("a-t-elle des ailes ?"). Pour une nouvelle forme, il suffit de remplir sa fiche ici.

struct ApparenceForme
{
    sf::Color couleur = sf::Color(90, 160, 230);    // bleu par défaut
    bool ailes = false;
    bool piques = false;
    bool cornes = false;            // à la place des oreilles
    bool pupillesRouges = false;
    bool aureole = false;           // seulement si le stade le permet
};

static ApparenceForme apparenceForme(Forme forme)
{
    ApparenceForme apparence;
    switch (forme)
    {
        case Forme::FAVORABLE:
            apparence.couleur = sf::Color(255, 200, 60);    // doré
            apparence.ailes = true;
            apparence.aureole = true;
            break;

        case Forme::DEFAVORABLE:
            apparence.couleur = sf::Color(125, 75, 155);    // violet
            apparence.piques = true;
            apparence.cornes = true;
            apparence.pupillesRouges = true;
            break;

        case Forme::NEUTRE:
            break;                                          // bleue, sans rien de spécial
    }
    return apparence;
}

struct ApparenceStade
{
    float taille;
    bool evoluee;                   // la forme se voit (couleur, oreilles ou cornes, ailes ou piques)
    bool queue;
    bool aureolePossible;
};

static ApparenceStade apparenceStade(Stade stade)
{
    switch (stade)
    {
        case Stade::BEBE:   return { 0.65f, false, false, false };
        case Stade::ADO:    return { 0.90f, true,  false, false };
        case Stade::ADULTE: break;
    }
    return { 1.20f, true, true, true };
}

// Mélange deux couleurs (proportion = 0 : que la première, 1 : que la seconde)
static sf::Color melanger(sf::Color a, sf::Color b, float proportion)
{
    return sf::Color(static_cast<std::uint8_t>(a.r + (b.r - a.r) * proportion),
                     static_cast<std::uint8_t>(a.g + (b.g - a.g) * proportion),
                     static_cast<std::uint8_t>(a.b + (b.b - a.b) * proportion));
}

static sf::Color assombrir(sf::Color couleur)
{
    return melanger(couleur, sf::Color::Black, 0.25f);
}

// ---------------------------------------------------------------------------
// Préparation
// ---------------------------------------------------------------------------

DessinCreature::DessinCreature()
    : couleur(COULEUR_BEBE), taille(1.f), temps(0.f), marche(false), reagit(false)
{
}

void DessinCreature::preparer(const Creature& creature, float tempsAnimation, bool enMarche,
                              bool enReaction, bool clignote)
{
    temps = tempsAnimation;
    marche = enMarche;
    reagit = enReaction;
    taille = apparenceStade(creature.getStade()).taille;
    couleur = choisirCouleur(creature, clignote);
}

float DessinCreature::getTaille() const
{
    return taille;
}

// La couleur dépend d'abord de la forme, puis elle est modifiée par la santé.
sf::Color DessinCreature::choisirCouleur(const Creature& creature, bool clignote) const
{
    if (!creature.estVivante())
        return GRIS;

    // Pendant une évolution, elle clignote en blanc
    if (clignote)
        return sf::Color::White;

    sf::Color resultat = COULEUR_BEBE;
    if (apparenceStade(creature.getStade()).evoluee)
        resultat = apparenceForme(creature.getForme()).couleur;

    if (creature.aEtat(Etat::MORIBONDE))
        resultat = melanger(resultat, GRIS, 0.7f);
    else if (creature.aEtat(Etat::MALADE))
        resultat = melanger(resultat, sf::Color(150, 170, 80), 0.5f);     // teint verdâtre

    return resultat;
}

// ---------------------------------------------------------------------------
// Dessin
// ---------------------------------------------------------------------------

void DessinCreature::dessiner(sf::RenderWindow& fenetre, const sf::Transform& repere,
                              const Creature& creature) const
{
    dessinerDos(fenetre, repere, creature);
    dessinerCorps(fenetre, repere, creature);
    dessinerTete(fenetre, repere, creature);
    dessinerVisage(fenetre, repere, creature);
}

// Ce qui est derrière le corps : queue, ailes, piques
void DessinCreature::dessinerDos(sf::RenderWindow& fenetre, const sf::Transform& repere,
                                    const Creature& creature) const
{
    ApparenceStade stade = apparenceStade(creature.getStade());
    ApparenceForme forme = apparenceForme(creature.getForme());

    // Queue, qui remue
    if (stade.queue)
    {
        float remue = std::sin(temps * 5.f) * 6.f;
        Formes::triangle(fenetre, repere, sf::Vector2f(-45.f, -45.f), sf::Vector2f(-92.f, -62.f + remue),
                 sf::Vector2f(-48.f, -20.f), assombrir(couleur));
    }

    if (!stade.evoluee)
        return;     // avant la première évolution, la forme ne se voit pas

    // Des ailes blanches qui battent
    if (forme.ailes)
    {
        float battement = 14.f + std::sin(temps * 8.f) * 6.f;
        Formes::ellipse(fenetre, repere, -52.f, -78.f, 32.f, battement, sf::Color(250, 250, 255));
    }

    // Des piques dans le dos
    if (forme.piques)
    {
        sf::Color rouge(150, 30, 40);
        Formes::triangle(fenetre, repere, sf::Vector2f(-30.f, -98.f), sf::Vector2f(-62.f, -108.f), sf::Vector2f(-44.f, -80.f), rouge);
        Formes::triangle(fenetre, repere, sf::Vector2f(-48.f, -74.f), sf::Vector2f(-80.f, -70.f), sf::Vector2f(-54.f, -52.f), rouge);
        Formes::triangle(fenetre, repere, sf::Vector2f(-50.f, -44.f), sf::Vector2f(-74.f, -30.f), sf::Vector2f(-42.f, -24.f), rouge);
    }
}

void DessinCreature::dessinerCorps(sf::RenderWindow& fenetre, const sf::Transform& repere,
                                      const Creature& creature) const
{
    // Pieds : ils se lèvent chacun leur tour quand elle marche
    float pied1 = 0.f;
    float pied2 = 0.f;
    if (marche)
    {
        pied1 = std::max(0.f, std::sin(temps * 9.f)) * 7.f;
        pied2 = std::max(0.f, -std::sin(temps * 9.f)) * 7.f;
    }
    Formes::ellipse(fenetre, repere, -22.f, -7.f - pied1, 17.f, 8.f, assombrir(couleur));
    Formes::ellipse(fenetre, repere,  24.f, -7.f - pied2, 17.f, 8.f, assombrir(couleur));

    // Corps : il gonfle un peu, comme si elle respirait
    float respiration = std::sin(temps * 3.f) * 2.f;
    Formes::ellipse(fenetre, repere, 0.f, -56.f, 55.f, 50.f + respiration, couleur);

    // Taches de saleté
    if (creature.aEtat(Etat::SALE))
    {
        sf::Color marron(110, 80, 40);
        Formes::ellipse(fenetre, repere, -24.f, -38.f, 8.f, 6.f, marron);
        Formes::ellipse(fenetre, repere, -10.f, -86.f, 6.f, 5.f, marron);
        Formes::ellipse(fenetre, repere, -34.f, -64.f, 6.f, 7.f, marron);
        Formes::ellipse(fenetre, repere,   2.f, -22.f, 6.f, 4.f, marron);
    }
}

// Ce qui est sur la tête : oreilles ou cornes, auréole
void DessinCreature::dessinerTete(sf::RenderWindow& fenetre, const sf::Transform& repere,
                                     const Creature& creature) const
{
    ApparenceStade stade = apparenceStade(creature.getStade());
    ApparenceForme forme = apparenceForme(creature.getForme());

    if (!stade.evoluee)
        return;     // le bébé n'a rien sur la tête

    if (forme.cornes)
    {
        sf::Color rouge(190, 40, 40);
        Formes::triangle(fenetre, repere, sf::Vector2f(-28.f, -95.f), sf::Vector2f(-34.f, -136.f), sf::Vector2f(-8.f, -103.f), rouge);
        Formes::triangle(fenetre, repere, sf::Vector2f(10.f, -104.f), sf::Vector2f(32.f, -138.f), sf::Vector2f(32.f, -96.f), rouge);
    }
    else
    {
        // Oreilles
        Formes::triangle(fenetre, repere, sf::Vector2f(-32.f, -92.f), sf::Vector2f(-22.f, -128.f), sf::Vector2f(-4.f, -103.f), assombrir(couleur));
        Formes::triangle(fenetre, repere, sf::Vector2f(8.f, -104.f), sf::Vector2f(24.f, -128.f), sf::Vector2f(34.f, -93.f), assombrir(couleur));
    }

    // Auréole : une ellipse vide avec un contour jaune
    if (forme.aureole && stade.aureolePossible)
    {
        sf::CircleShape aureole(24.f);
        aureole.setOrigin({24.f, 24.f});
        aureole.setScale({1.f, 0.3f});
        aureole.setPosition({4.f, -142.f});
        aureole.setFillColor(sf::Color::Transparent);
        aureole.setOutlineThickness(5.f);
        aureole.setOutlineColor(sf::Color(255, 235, 90));
        fenetre.draw(aureole, repere);
    }
}

// Les yeux et la bouche changent selon l'état de la créature
void DessinCreature::dessinerVisage(sf::RenderWindow& fenetre, const sf::Transform& repere,
                                       const Creature& creature) const
{
    sf::Color noir(40, 40, 40);
    bool tresMal = !creature.estVivante() || creature.aEtat(Etat::MORIBONDE);
    bool cligne = std::fmod(temps, 3.f) < 0.15f;        // un clignement toutes les 3 secondes

    // --- Yeux ---
    if (tresMal)
    {
        // Des croix à la place des yeux
        Formes::trait(fenetre, repere, 10.f, -70.f, 18.f,  45.f, noir);
        Formes::trait(fenetre, repere, 10.f, -70.f, 18.f, -45.f, noir);
        Formes::trait(fenetre, repere, 34.f, -68.f, 16.f,  45.f, noir);
        Formes::trait(fenetre, repere, 34.f, -68.f, 16.f, -45.f, noir);
    }
    else if (cligne)
    {
        Formes::trait(fenetre, repere, 10.f, -70.f, 20.f, 0.f, noir);
        Formes::trait(fenetre, repere, 34.f, -68.f, 16.f, 0.f, noir);
    }
    else
    {
        sf::Color pupille = noir;
        if (apparenceStade(creature.getStade()).evoluee && apparenceForme(creature.getForme()).pupillesRouges)
            pupille = sf::Color(200, 30, 30);

        Formes::ellipse(fenetre, repere, 10.f, -70.f, 12.f, 12.f, sf::Color::White);
        Formes::ellipse(fenetre, repere, 34.f, -68.f, 10.f, 10.f, sf::Color::White);
        Formes::ellipse(fenetre, repere, 14.f, -69.f, 5.f, 5.f, pupille);
        Formes::ellipse(fenetre, repere, 37.f, -67.f, 5.f, 5.f, pupille);
    }

    // --- Bouche ---
    sf::Color bouche(110, 35, 45);
    if (tresMal)
        Formes::trait(fenetre, repere, 24.f, -40.f, 16.f, 0.f, bouche);                 // trait droit
    else if (reagit)
        Formes::demiDisque(fenetre, repere, 24.f, -46.f, 12.f, true, bouche);           // grand sourire
    else if (creature.aEtat(Etat::TRISTE) || creature.aEtat(Etat::MALADE))
        Formes::demiDisque(fenetre, repere, 24.f, -36.f, 10.f, false, bouche);          // bouche à l'envers
    else if (creature.aEtat(Etat::AFFAMEE))
        Formes::ellipse(fenetre, repere, 24.f, -40.f, 6.f, 8.f, bouche);                // bouche ouverte
    else if (creature.aEtat(Etat::HEUREUSE))
        Formes::demiDisque(fenetre, repere, 24.f, -46.f, 12.f, true, bouche);           // grand sourire
    else
        Formes::demiDisque(fenetre, repere, 24.f, -44.f, 7.f, true, bouche);            // petit sourire

    // Une larme qui coule quand elle est triste
    if (!tresMal && creature.aEtat(Etat::TRISTE))
    {
        float chute = std::fmod(temps * 14.f, 14.f);
        Formes::ellipse(fenetre, repere, 40.f, -54.f + chute, 3.f, 5.f, sf::Color(90, 170, 255));
    }
}
