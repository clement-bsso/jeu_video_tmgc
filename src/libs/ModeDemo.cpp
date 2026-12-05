#include "ModeDemo.hpp"
#include "Outils.hpp"
#include "Parametres.hpp"

// Position du panneau et de ses lignes
const float X_PANNEAU = 650.f;
const float Y_PANNEAU = 10.f;
const float Y_LIGNES = 50.f;
const float ECART_LIGNES = 38.f;
const float PAS_BESOIN = 20.f;      // points ajoutés ou retirés à chaque clic
const sf::Color COULEUR_TEXTE(40, 40, 40);
const sf::Color ROUGE_DEMO(200, 60, 40);

ModeDemo::ModeDemo(const sf::Font& police)
    : police(police), actif(false),
      titre(creerTexte(police, "MODE DÉMO", 17, ROUGE_DEMO))
{
    // Une ligne par besoin, avec un bouton - et un bouton +
    for (int i = 0; i < NB_BESOINS; i++)
    {
        TypeBesoin type = static_cast<TypeBesoin>(i);
        ajouterLigne(ficheBesoin(type).nom);
        ajouterBouton("-20", 768.f, 54.f, CommandeDemo::MODIFIER_BESOIN, type, -PAS_BESOIN);
        ajouterBouton("+20", 828.f, 54.f, CommandeDemo::MODIFIER_BESOIN, type, PAS_BESOIN);
    }

    // Tous les besoins d'un coup
    ajouterLigne("");
    ajouterBouton("Tout à 100", 660.f, 108.f, CommandeDemo::FIXER_TOUS_LES_BESOINS, FAIM, 100.f);
    ajouterBouton("Tout à 10",  774.f, 108.f, CommandeDemo::FIXER_TOUS_LES_BESOINS, FAIM, 10.f);

    // L'âge
    ligneAge = textes.size();
    ajouterLigne("Âge");
    ajouterBouton("-1 j", 768.f, 54.f, CommandeDemo::MODIFIER_AGE, FAIM, -1.f);
    ajouterBouton("+1 j", 828.f, 54.f, CommandeDemo::MODIFIER_AGE, FAIM, 1.f);

    // La vitesse du temps
    ligneVitesse = textes.size();
    ajouterLigne("Vitesse");
    ajouterBouton("÷2", 768.f, 54.f, CommandeDemo::RALENTIR, FAIM, 0.f);
    ajouterBouton("×2", 828.f, 54.f, CommandeDemo::ACCELERER, FAIM, 0.f);

    // Évolution immédiate et remise à zéro
    ajouterLigne("");
    ajouterBouton("Évoluer maintenant", 660.f, 222.f, CommandeDemo::EVOLUER, FAIM, 0.f);
    ajouterLigne("");
    ajouterBouton("Réinitialiser", 660.f, 222.f, CommandeDemo::REINITIALISER, FAIM, 0.f);

    // Le panneau s'adapte au nombre de lignes
    float basDernierBouton = Y_LIGNES + (textes.size() - 1) * ECART_LIGNES + 30.f;
    panneau.setPosition({X_PANNEAU, Y_PANNEAU});
    panneau.setSize({240.f, basDernierBouton + 14.f - Y_PANNEAU});
    panneau.setFillColor(sf::Color(255, 245, 225, 235));
    panneau.setOutlineThickness(2.f);
    panneau.setOutlineColor(ROUGE_DEMO);

    centrerTexte(titre, X_PANNEAU + 120.f, Y_PANNEAU + 20.f);
}

// Une nouvelle ligne, sous la précédente, avec son texte à gauche
void ModeDemo::ajouterLigne(const std::string& texte)
{
    sf::Text ligne = creerTexte(police, texte, 13, COULEUR_TEXTE);
    ligne.setPosition({X_PANNEAU + 10.f, Y_LIGNES + textes.size() * ECART_LIGNES + 7.f});
    textes.push_back(ligne);
}

// Un bouton sur la dernière ligne ajoutée
void ModeDemo::ajouterBouton(const std::string& libelle, float x, float largeur,
                             CommandeDemo commande, TypeBesoin besoin, float valeur)
{
    float y = Y_LIGNES + (textes.size() - 1) * ECART_LIGNES;
    boutons.push_back({ Bouton(police, libelle, x, y, largeur, 30.f, 13), commande, besoin, valeur });
}

void ModeDemo::basculer(Horloge& horloge)
{
    if (actif)
        desactiver(horloge);
    else
        actif = true;
}

// En quittant le mode démo, le temps reprend sa vitesse normale
void ModeDemo::desactiver(Horloge& horloge)
{
    actif = false;
    horloge.setVitesse(1.f);
}

bool ModeDemo::estActif() const
{
    return actif;
}

bool ModeDemo::gererClic(sf::Vector2f souris, Creature& creature, Horloge& horloge)
{
    if (!actif)
        return false;

    for (const BoutonDemo& b : boutons)
    {
        if (b.bouton.contient(souris))
        {
            appliquer(b, creature, horloge);
            return true;
        }
    }
    return false;
}

void ModeDemo::appliquer(const BoutonDemo& b, Creature& creature, Horloge& horloge)
{
    switch (b.commande)
    {
        case CommandeDemo::MODIFIER_BESOIN:
            creature.ajouterAuBesoin(b.besoin, b.valeur);
            break;

        case CommandeDemo::FIXER_TOUS_LES_BESOINS:
            for (int i = 0; i < NB_BESOINS; i++)
                creature.fixerBesoin(static_cast<TypeBesoin>(i), b.valeur);
            break;

        case CommandeDemo::MODIFIER_AGE: creature.setAge(creature.getAge() + b.valeur); break;
        case CommandeDemo::RALENTIR:     horloge.ralentir();  break;
        case CommandeDemo::ACCELERER:    horloge.accelerer(); break;

        case CommandeDemo::EVOLUER:
            // On amène la créature pile à l'âge de sa prochaine évolution.
            // C'est ensuite le jeu normal qui la fait évoluer, avec les règles habituelles.
            if (creature.getAgeProchaineEvolution() > 0.f)
                creature.setAge(creature.getAgeProchaineEvolution());
            break;

        case CommandeDemo::REINITIALISER:
            creature.reinitialiser();
            horloge.setVitesse(1.f);
            break;
    }
}

// Les textes à gauche des boutons affichent les valeurs actuelles
void ModeDemo::mettreAJour(const Creature& creature, const Horloge& horloge)
{
    if (!actif)
        return;

    for (int i = 0; i < NB_BESOINS; i++)
    {
        const Besoin& besoin = creature.getBesoin(static_cast<TypeBesoin>(i));
        textes[i].setString(utf8(besoin.getNom() + " " + enTexte(besoin.getValeur())));
    }
    textes[ligneAge].setString(utf8("Âge " + enTexte(creature.getAge(), 1) + " j"));
    textes[ligneVitesse].setString(utf8("Vitesse ×" + enTexte(horloge.getVitesse())));
}

void ModeDemo::dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const
{
    if (!actif)
        return;

    fenetre.draw(panneau);
    fenetre.draw(titre);
    for (const sf::Text& texte : textes)
        fenetre.draw(texte);
    for (const BoutonDemo& b : boutons)
        b.bouton.dessiner(fenetre, souris);
}
