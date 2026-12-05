#include "AffichageCreature.hpp"
#include "Outils.hpp"
#include "Parametres.hpp"
#include <cmath>
#include <algorithm>
#include <cstdint>

const float VITESSE_MARCHE = 40.f;      // pixels par seconde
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
// Construction et commandes
// ---------------------------------------------------------------------------

AffichageCreature::AffichageCreature(const sf::Font& police, float xMin, float xMax)
    : xMin(xMin), xMax(xMax), x((xMin + xMax) / 2.f), direction(1), marche(false),
      temps(0.f), tempsReaction(0.f), tempsEvolution(0.f),
      couleur(COULEUR_BEBE), taille(1.f), saut(0.f),
      texteBulle(creerTexte(police, "", 15, sf::Color(40, 40, 40)))
{
    fondBulle.setFillColor(sf::Color::White);
    fondBulle.setOutlineThickness(2.f);
    fondBulle.setOutlineColor(sf::Color(60, 60, 60));
}

void AffichageCreature::replacerAuCentre()
{
    x = (xMin + xMax) / 2.f;
    direction = 1;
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
    avancer(dt, creature);

    taille = apparenceStade(creature.getStade()).taille;
    couleur = choisirCouleur(creature);

    // Elle sautille quand elle réagit à une action ou qu'elle est en pleine forme
    saut = 0.f;
    if (tempsReaction > 0.f)
        saut = std::abs(std::sin(temps * 10.f)) * 25.f;
    else if (creature.aEtat(Etat::EN_PLEINE_FORME))
        saut = std::abs(std::sin(temps * 6.f)) * 10.f;

    preparerBulle(creature);
}

void AffichageCreature::avancer(float dt, const Creature& creature)
{
    temps += dt;
    if (tempsReaction > 0.f)  tempsReaction -= dt;
    if (tempsEvolution > 0.f) tempsEvolution -= dt;

    // La créature se promène, sauf si elle va trop mal ou qu'elle est en train d'évoluer
    marche = creature.estVivante()
          && !creature.aEtat(Etat::MALADE)
          && !creature.aEtat(Etat::MORIBONDE)
          && tempsEvolution <= 0.f;

    if (marche)
    {
        x += direction * VITESSE_MARCHE * dt;
        if (x > xMax) { x = xMax; direction = -1; }     // demi-tour au bord
        if (x < xMin) { x = xMin; direction = 1; }
    }
}

// La couleur dépend d'abord de la forme, puis elle est modifiée par la santé.
sf::Color AffichageCreature::choisirCouleur(const Creature& creature) const
{
    if (!creature.estVivante())
        return GRIS;

    // Pendant une évolution, elle clignote en blanc
    if (tempsEvolution > 0.f && static_cast<int>(tempsEvolution * 10.f) % 2 == 0)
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

std::string AffichageCreature::choisirTexteBulle(const Creature& creature) const
{
    if (!creature.estVivante())
        return "";
    if (tempsReaction > 0.f)
        return texteReaction;

    // Sinon elle se plaint de son problème le plus grave (la fiche dit quoi dire)
    return ficheEtat(creature.getEtats().front()).plainte;
}

// Bulle de texte au-dessus de la créature.
// Le texte et la largeur ne sont recalculés que quand la phrase change ;
// à chaque image on ne fait que déplacer la bulle pour suivre la créature.
void AffichageCreature::preparerBulle(const Creature& creature)
{
    std::string texte = choisirTexteBulle(creature);
    if (texte != texteBulleActuel)
    {
        texteBulleActuel = texte;
        texteBulle.setString(utf8(texte));
        centrerTexte(texteBulle, 0.f, 0.f);
        fondBulle.setSize({texteBulle.getLocalBounds().size.x + 24.f, 30.f});
    }

    float y = HAUTEUR_SOL - (saut + 150.f * taille) - 30.f;
    texteBulle.setPosition({x, y});
    fondBulle.setPosition({x - fondBulle.getSize().x / 2.f, y - 15.f});
}

// ---------------------------------------------------------------------------
// Dessin
// ---------------------------------------------------------------------------

void AffichageCreature::dessiner(sf::RenderWindow& fenetre, const Creature& creature) const
{
    // Ombre au sol (elle ne saute pas, elle)
    ellipse(fenetre, sf::Transform::Identity, x, HAUTEUR_SOL + 4.f,
            50.f * taille, 8.f * taille, sf::Color(0, 0, 0, 60));

    // Le repère place la créature, la grossit selon son stade
    // et la retourne quand elle marche vers la gauche.
    sf::Transform repere;
    repere.translate({x, HAUTEUR_SOL - saut});
    repere.scale({direction * taille, taille});

    dessinerDos(fenetre, repere, creature);
    dessinerCorps(fenetre, repere, creature);
    dessinerTete(fenetre, repere, creature);
    dessinerVisage(fenetre, repere, creature);

    if (!texteBulleActuel.empty())
    {
        fenetre.draw(fondBulle);
        fenetre.draw(texteBulle);
    }
}

// Ce qui est derrière le corps : queue, ailes, piques
void AffichageCreature::dessinerDos(sf::RenderWindow& fenetre, const sf::Transform& repere,
                                    const Creature& creature) const
{
    ApparenceStade stade = apparenceStade(creature.getStade());
    ApparenceForme forme = apparenceForme(creature.getForme());

    // Queue, qui remue
    if (stade.queue)
    {
        float remue = std::sin(temps * 5.f) * 6.f;
        triangle(fenetre, repere, sf::Vector2f(-45.f, -45.f), sf::Vector2f(-92.f, -62.f + remue),
                 sf::Vector2f(-48.f, -20.f), assombrir(couleur));
    }

    if (!stade.evoluee)
        return;     // avant la première évolution, la forme ne se voit pas

    // Des ailes blanches qui battent
    if (forme.ailes)
    {
        float battement = 14.f + std::sin(temps * 8.f) * 6.f;
        ellipse(fenetre, repere, -52.f, -78.f, 32.f, battement, sf::Color(250, 250, 255));
    }

    // Des piques dans le dos
    if (forme.piques)
    {
        sf::Color rouge(150, 30, 40);
        triangle(fenetre, repere, sf::Vector2f(-30.f, -98.f), sf::Vector2f(-62.f, -108.f), sf::Vector2f(-44.f, -80.f), rouge);
        triangle(fenetre, repere, sf::Vector2f(-48.f, -74.f), sf::Vector2f(-80.f, -70.f), sf::Vector2f(-54.f, -52.f), rouge);
        triangle(fenetre, repere, sf::Vector2f(-50.f, -44.f), sf::Vector2f(-74.f, -30.f), sf::Vector2f(-42.f, -24.f), rouge);
    }
}

void AffichageCreature::dessinerCorps(sf::RenderWindow& fenetre, const sf::Transform& repere,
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
    ellipse(fenetre, repere, -22.f, -7.f - pied1, 17.f, 8.f, assombrir(couleur));
    ellipse(fenetre, repere,  24.f, -7.f - pied2, 17.f, 8.f, assombrir(couleur));

    // Corps : il gonfle un peu, comme si elle respirait
    float respiration = std::sin(temps * 3.f) * 2.f;
    ellipse(fenetre, repere, 0.f, -56.f, 55.f, 50.f + respiration, couleur);

    // Taches de saleté
    if (creature.aEtat(Etat::SALE))
    {
        sf::Color marron(110, 80, 40);
        ellipse(fenetre, repere, -24.f, -38.f, 8.f, 6.f, marron);
        ellipse(fenetre, repere, -10.f, -86.f, 6.f, 5.f, marron);
        ellipse(fenetre, repere, -34.f, -64.f, 6.f, 7.f, marron);
        ellipse(fenetre, repere,   2.f, -22.f, 6.f, 4.f, marron);
    }
}

// Ce qui est sur la tête : oreilles ou cornes, auréole
void AffichageCreature::dessinerTete(sf::RenderWindow& fenetre, const sf::Transform& repere,
                                     const Creature& creature) const
{
    ApparenceStade stade = apparenceStade(creature.getStade());
    ApparenceForme forme = apparenceForme(creature.getForme());

    if (!stade.evoluee)
        return;     // le bébé n'a rien sur la tête

    if (forme.cornes)
    {
        sf::Color rouge(190, 40, 40);
        triangle(fenetre, repere, sf::Vector2f(-28.f, -95.f), sf::Vector2f(-34.f, -136.f), sf::Vector2f(-8.f, -103.f), rouge);
        triangle(fenetre, repere, sf::Vector2f(10.f, -104.f), sf::Vector2f(32.f, -138.f), sf::Vector2f(32.f, -96.f), rouge);
    }
    else
    {
        // Oreilles
        triangle(fenetre, repere, sf::Vector2f(-32.f, -92.f), sf::Vector2f(-22.f, -128.f), sf::Vector2f(-4.f, -103.f), assombrir(couleur));
        triangle(fenetre, repere, sf::Vector2f(8.f, -104.f), sf::Vector2f(24.f, -128.f), sf::Vector2f(34.f, -93.f), assombrir(couleur));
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
void AffichageCreature::dessinerVisage(sf::RenderWindow& fenetre, const sf::Transform& repere,
                                       const Creature& creature) const
{
    sf::Color noir(40, 40, 40);
    bool tresMal = !creature.estVivante() || creature.aEtat(Etat::MORIBONDE);
    bool cligne = std::fmod(temps, 3.f) < 0.15f;        // un clignement toutes les 3 secondes

    // --- Yeux ---
    if (tresMal)
    {
        // Des croix à la place des yeux
        trait(fenetre, repere, 10.f, -70.f, 18.f,  45.f, noir);
        trait(fenetre, repere, 10.f, -70.f, 18.f, -45.f, noir);
        trait(fenetre, repere, 34.f, -68.f, 16.f,  45.f, noir);
        trait(fenetre, repere, 34.f, -68.f, 16.f, -45.f, noir);
    }
    else if (cligne)
    {
        trait(fenetre, repere, 10.f, -70.f, 20.f, 0.f, noir);
        trait(fenetre, repere, 34.f, -68.f, 16.f, 0.f, noir);
    }
    else
    {
        sf::Color pupille = noir;
        if (apparenceStade(creature.getStade()).evoluee && apparenceForme(creature.getForme()).pupillesRouges)
            pupille = sf::Color(200, 30, 30);

        ellipse(fenetre, repere, 10.f, -70.f, 12.f, 12.f, sf::Color::White);
        ellipse(fenetre, repere, 34.f, -68.f, 10.f, 10.f, sf::Color::White);
        ellipse(fenetre, repere, 14.f, -69.f, 5.f, 5.f, pupille);
        ellipse(fenetre, repere, 37.f, -67.f, 5.f, 5.f, pupille);
    }

    // --- Bouche ---
    sf::Color bouche(110, 35, 45);
    if (tresMal)
        trait(fenetre, repere, 24.f, -40.f, 16.f, 0.f, bouche);                 // trait droit
    else if (tempsReaction > 0.f)
        demiDisque(fenetre, repere, 24.f, -46.f, 12.f, true, bouche);           // grand sourire
    else if (creature.aEtat(Etat::TRISTE) || creature.aEtat(Etat::MALADE))
        demiDisque(fenetre, repere, 24.f, -36.f, 10.f, false, bouche);          // bouche à l'envers
    else if (creature.aEtat(Etat::AFFAMEE))
        ellipse(fenetre, repere, 24.f, -40.f, 6.f, 8.f, bouche);                // bouche ouverte
    else if (creature.aEtat(Etat::HEUREUSE))
        demiDisque(fenetre, repere, 24.f, -46.f, 12.f, true, bouche);           // grand sourire
    else
        demiDisque(fenetre, repere, 24.f, -44.f, 7.f, true, bouche);            // petit sourire

    // Une larme qui coule quand elle est triste
    if (!tresMal && creature.aEtat(Etat::TRISTE))
    {
        float chute = std::fmod(temps * 14.f, 14.f);
        ellipse(fenetre, repere, 40.f, -54.f + chute, 3.f, 5.f, sf::Color(90, 170, 255));
    }
}

// ---------------------------------------------------------------------------
// Formes de base
// ---------------------------------------------------------------------------

// Une ellipse est un cercle qu'on étire dans un sens
void AffichageCreature::ellipse(sf::RenderWindow& fenetre, const sf::Transform& repere,
                                float cx, float cy, float rayonX, float rayonY, sf::Color couleurForme) const
{
    sf::CircleShape forme(rayonX);
    forme.setOrigin({rayonX, rayonX});
    forme.setScale({1.f, rayonY / rayonX});
    forme.setPosition({cx, cy});
    forme.setFillColor(couleurForme);
    fenetre.draw(forme, repere);
}

void AffichageCreature::triangle(sf::RenderWindow& fenetre, const sf::Transform& repere,
                                 sf::Vector2f a, sf::Vector2f b, sf::Vector2f c, sf::Color couleurForme) const
{
    sf::ConvexShape forme(3);
    forme.setPoint(0, a);
    forme.setPoint(1, b);
    forme.setPoint(2, c);
    forme.setFillColor(couleurForme);
    fenetre.draw(forme, repere);
}

// Un trait épais centré sur (x, y), incliné de "angle" degrés
void AffichageCreature::trait(sf::RenderWindow& fenetre, const sf::Transform& repere,
                              float cx, float cy, float longueur, float angle, sf::Color couleurForme) const
{
    sf::RectangleShape forme(sf::Vector2f(longueur, 4.f));
    forme.setOrigin({longueur / 2.f, 2.f});
    forme.setPosition({cx, cy});
    forme.setRotation(sf::degrees(angle));
    forme.setFillColor(couleurForme);
    fenetre.draw(forme, repere);
}

// Un demi-disque, utilisé pour la bouche : arrondi vers le bas pour un sourire,
// vers le haut pour une bouche triste.
void AffichageCreature::demiDisque(sf::RenderWindow& fenetre, const sf::Transform& repere,
                                   float cx, float cy, float rayon, bool versLeBas, sf::Color couleurForme) const
{
    const int NB_POINTS = 12;
    float sens = versLeBas ? 1.f : -1.f;

    sf::ConvexShape forme(NB_POINTS);
    for (int i = 0; i < NB_POINTS; i++)
    {
        float angle = PI * i / (NB_POINTS - 1);     // de 0 à 180 degrés
        forme.setPoint(i, sf::Vector2f(rayon * std::cos(angle), sens * rayon * std::sin(angle)));
    }
    forme.setPosition({cx, cy});
    forme.setFillColor(couleurForme);
    fenetre.draw(forme, repere);
}
