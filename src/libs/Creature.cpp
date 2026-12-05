#include "Creature.hpp"
#include "Parametres.hpp"

Creature::Creature(const std::string& nom)
    : nom(nom)
{
    // Un besoin par TypeBesoin, créé à partir de sa fiche (nom et vitesse)
    for (int i = 0; i < NB_BESOINS; i++)
    {
        FicheBesoin fiche = ficheBesoin(static_cast<TypeBesoin>(i));
        besoins.push_back(Besoin(fiche.nom, fiche.vitesse));
    }
    reinitialiser();
}

void Creature::reinitialiser()
{
    for (Besoin& besoin : besoins)
        besoin.setValeur(VALEUR_DEPART);

    age = 0.f;
    stade = Stade::BEBE;
    forme = Forme::NEUTRE;
    vivante = true;
    causeMort = CauseMort::AUCUNE;
    tempsMoribonde = 0.f;
    calculerEtats();
}

// ---------------------------------------------------------------------------
// Le temps qui passe
// ---------------------------------------------------------------------------

bool Creature::mettreAJour(float dt)
{
    if (!vivante)
        return false;

    for (Besoin& besoin : besoins)
        besoin.mettreAJour(dt);
    age += dt / DUREE_JOUR;
    calculerEtats();

    verifierMort(dt);
    if (!vivante)
        return false;

    return verifierEvolution();
}

// Quand la créature atteint l'âge prévu par la fiche de son stade, elle passe au suivant.
// Sa forme est décidée à ce moment précis, d'après ses besoins.
bool Creature::verifierEvolution()
{
    FicheStade fiche = ficheStade(stade);
    if (fiche.ageEvolution < 0.f || age < fiche.ageEvolution)
        return false;

    forme = calculerForme();
    stade = fiche.stadeSuivant;
    return true;
}

// Les règles des formes. Pour une nouvelle forme, on ajoute sa condition ici.
Forme Creature::calculerForme() const
{
    bool tousAuDessus = true;       // tous les besoins au moins à SEUIL_FAVORABLE ?
    bool unEnDessous = false;       // au moins un besoin sous SEUIL_DEFAVORABLE ?
    for (const Besoin& besoin : besoins)
    {
        if (besoin.getValeur() < SEUIL_FAVORABLE)   tousAuDessus = false;
        if (besoin.getValeur() < SEUIL_DEFAVORABLE) unEnDessous = true;
    }

    if (tousAuDessus) return Forme::FAVORABLE;      // bien nourrie, propre et heureuse
    if (unEnDessous)  return Forme::DEFAVORABLE;    // au moins un besoin vraiment négligé
    return Forme::NEUTRE;
}

void Creature::verifierMort(float dt)
{
    if (age >= AGE_MORT)
    {
        vivante = false;
        causeMort = CauseMort::VIEILLESSE;
        return;
    }

    // Si elle reste moribonde trop longtemps, elle meurt de négligence
    if (aEtat(Etat::MORIBONDE))
        tempsMoribonde += dt;
    else
        tempsMoribonde = 0.f;

    if (tempsMoribonde >= DELAI_MORT_NEGLIGENCE)
    {
        vivante = false;
        causeMort = CauseMort::NEGLIGENCE;
    }
}

// ---------------------------------------------------------------------------
// Modification des besoins
// ---------------------------------------------------------------------------

void Creature::ajouterAuBesoin(TypeBesoin type, float quantite)
{
    if (!vivante)
        return;
    besoins[type].ajouter(quantite);
    calculerEtats();
}

void Creature::fixerBesoin(TypeBesoin type, float valeur)
{
    besoins[type].setValeur(valeur);
    calculerEtats();
}

// ---------------------------------------------------------------------------
// États
// ---------------------------------------------------------------------------

int Creature::compterBesoinsVides() const
{
    int nombre = 0;
    for (const Besoin& besoin : besoins)
    {
        if (besoin.estPresqueVide())
            nombre++;
    }
    return nombre;
}

int Creature::compterBesoinsPleins() const
{
    int nombre = 0;
    for (const Besoin& besoin : besoins)
    {
        if (besoin.estPresquePlein())
            nombre++;
    }
    return nombre;
}

// Calcule la liste des états, les plus graves en premier.
// Elle est rangée dans "etats" et n'est recalculée que quand les besoins changent :
// l'affichage peut la consulter autant qu'il veut sans rien recalculer.
void Creature::calculerEtats()
{
    etats.clear();

    int vides = compterBesoinsVides();
    if (vides == NB_BESOINS) etats.push_back(Etat::MORIBONDE);
    else if (vides >= 2)     etats.push_back(Etat::MALADE);

    // L'état "vide" de chaque besoin (affamée, sale, triste...)
    for (int i = 0; i < NB_BESOINS; i++)
    {
        if (besoins[i].estPresqueVide())
            etats.push_back(ficheBesoin(static_cast<TypeBesoin>(i)).etatVide);
    }

    if (compterBesoinsPleins() == NB_BESOINS)
        etats.push_back(Etat::EN_PLEINE_FORME);

    // L'état "plein" de chaque besoin (repue, propre, heureuse...)
    for (int i = 0; i < NB_BESOINS; i++)
    {
        if (besoins[i].estPresquePlein())
            etats.push_back(ficheBesoin(static_cast<TypeBesoin>(i)).etatPlein);
    }

    if (etats.empty())
        etats.push_back(Etat::NORMALE);
}

const std::vector<Etat>& Creature::getEtats() const
{
    return etats;
}

bool Creature::aEtat(Etat etat) const
{
    for (Etat e : etats)
    {
        if (e == etat)
            return true;
    }
    return false;
}

// ---------------------------------------------------------------------------
// Accesseurs
// ---------------------------------------------------------------------------

const std::string& Creature::getNom() const { return nom; }

const Besoin& Creature::getBesoin(TypeBesoin type) const { return besoins[type]; }

float Creature::getAge() const { return age; }

void Creature::setAge(float jours)
{
    age = jours;
    if (age < 0.f)
        age = 0.f;
}

float Creature::getAgeProchaineEvolution() const
{
    return ficheStade(stade).ageEvolution;
}

Stade Creature::getStade() const { return stade; }
Forme Creature::getForme() const { return forme; }
bool Creature::estVivante() const { return vivante; }
CauseMort Creature::getCauseMort() const { return causeMort; }
