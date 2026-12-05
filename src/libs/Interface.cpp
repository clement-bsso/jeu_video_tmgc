#include "Interface.hpp"
#include "Outils.hpp"
#include "Parametres.hpp"

const sf::Color COULEUR_TEXTE(40, 40, 40);
const float X_TEXTE = 22.f;

// Boutons d'action du bas de l'écran, de gauche à droite
const std::vector<Action> ACTIONS = { Action::NOURRIR, Action::NETTOYER, Action::JOUER };
const float LARGEUR_BOUTON = 150.f;
const float ECART_BOUTONS = 20.f;

Interface::Interface(const sf::Font& police)
    : police(police),
      actions(ACTIONS),
      texteNom(creerTexte(police, "", 22, COULEUR_TEXTE)),
      texteAge(creerTexte(police, "", 14, COULEUR_TEXTE)),
      texteStade(creerTexte(police, "", 14, COULEUR_TEXTE)),
      texteEvolution(creerTexte(police, "", 14, COULEUR_TEXTE)),
      titreEtats(creerTexte(police, "États :", 14, COULEUR_TEXTE)),
      aideDemo(creerTexte(police, "F1 : mode démo", 13, sf::Color(40, 70, 40))),
      texteMessage(creerTexte(police, "", 15, COULEUR_TEXTE)),
      tempsMessage(0.f)
{
    // Les boutons sont centrés en bas de l'écran, quel que soit leur nombre
    float largeurTotale = actions.size() * LARGEUR_BOUTON + (actions.size() - 1) * ECART_BOUTONS;
    float x = LARGEUR_FENETRE / 2.f - largeurTotale / 2.f;
    for (Action action : actions)
    {
        boutonsActions.push_back(Bouton(police, ficheAction(action).libelle, x, 535.f, LARGEUR_BOUTON, 45.f));
        x += LARGEUR_BOUTON + ECART_BOUTONS;
    }

    // Une jauge par besoin, les unes sous les autres
    for (int i = 0; i < NB_BESOINS; i++)
    {
        std::string nom = ficheBesoin(static_cast<TypeBesoin>(i)).nom;
        jauges.push_back(Jauge(police, nom, X_TEXTE, 118.f + i * 28.f));
    }

    panneau.setPosition({10.f, 10.f});
    panneau.setSize({250.f, 300.f});
    panneau.setFillColor(sf::Color(255, 255, 255, 235));
    panneau.setOutlineThickness(2.f);
    panneau.setOutlineColor(sf::Color(90, 90, 90));

    texteNom.setPosition({X_TEXTE, 16.f});
    texteAge.setPosition({X_TEXTE, 50.f});
    texteStade.setPosition({X_TEXTE, 70.f});
    texteEvolution.setPosition({X_TEXTE, 90.f});
    titreEtats.setPosition({X_TEXTE, 206.f});
    aideDemo.setPosition({780.f, 575.f});

    fondMessage.setFillColor(sf::Color(255, 240, 150));
    fondMessage.setOutlineThickness(2.f);
    fondMessage.setOutlineColor(sf::Color(150, 120, 30));
}

Action Interface::gererClic(sf::Vector2f souris) const
{
    for (std::size_t i = 0; i < boutonsActions.size(); i++)
    {
        if (boutonsActions[i].contient(souris))
            return actions[i];
    }
    return Action::AUCUNE;
}

// Le texte et la taille du bandeau ne sont calculés qu'ici, quand le message change
void Interface::afficherMessage(const std::string& texte)
{
    const float X_CENTRE = 455.f;

    texteMessage.setString(utf8(texte));
    centrerTexte(texteMessage, X_CENTRE, 31.f);

    float largeur = texteMessage.getLocalBounds().size.x + 30.f;
    fondMessage.setSize({largeur, 34.f});
    fondMessage.setPosition({X_CENTRE - largeur / 2.f, 14.f});

    tempsMessage = 5.f;
}

void Interface::effacerMessage()
{
    tempsMessage = 0.f;
}

// ---------------------------------------------------------------------------
// Mise à jour : on prépare tout ce qui sera dessiné
// ---------------------------------------------------------------------------

void Interface::mettreAJour(float dt, const Creature& creature)
{
    if (tempsMessage > 0.f)
        tempsMessage -= dt;

    mettreAJourInfos(creature);

    for (int i = 0; i < NB_BESOINS; i++)
        jauges[i].mettreAJour(creature.getBesoin(static_cast<TypeBesoin>(i)).getValeur());

    mettreAJourEtats(creature);
}

// Nom, âge, stade et temps restant avant la prochaine évolution.
// setString ne fait rien de coûteux si le texte est identique à celui d'avant.
void Interface::mettreAJourInfos(const Creature& creature)
{
    texteNom.setString(utf8(creature.getNom()));
    texteAge.setString(utf8("Âge : " + enTexte(creature.getAge(), 1) + " jours"));

    std::string stade = "Stade : " + ficheStade(creature.getStade()).nom;
    if (creature.getStade() != Stade::BEBE)
        stade += " (" + nomForme(creature.getForme()) + ")";
    texteStade.setString(utf8(stade));

    float prochaine = creature.getAgeProchaineEvolution();
    std::string evolution = "Forme finale atteinte";
    if (prochaine > 0.f)
        evolution = "Évolution dans " + enTexte(prochaine - creature.getAge(), 1) + " jours";
    texteEvolution.setString(utf8(evolution));
}

// La liste des états n'est reconstruite que si elle a changé depuis l'image précédente
void Interface::mettreAJourEtats(const Creature& creature)
{
    if (creature.getEtats() == etatsAffiches)
        return;

    etatsAffiches = creature.getEtats();
    textesEtats.clear();
    pastilles.clear();

    float y = 230.f;
    for (Etat etat : etatsAffiches)
    {
        // Pastille rouge (mauvais), grise (normal) ou verte (bon)
        sf::Color couleur(70, 190, 90);
        if (ficheEtat(etat).negatif)    couleur = sf::Color(220, 60, 60);
        else if (etat == Etat::NORMALE) couleur = sf::Color(150, 150, 150);

        sf::CircleShape pastille(6.f);
        pastille.setPosition({26.f, y + 3.f});
        pastille.setFillColor(couleur);
        pastilles.push_back(pastille);

        sf::Text texte = creerTexte(police, ficheEtat(etat).nom, 14, COULEUR_TEXTE);
        texte.setPosition({46.f, y});
        textesEtats.push_back(texte);

        y += 19.f;
    }
}

// ---------------------------------------------------------------------------
// Dessin : plus aucun calcul, on affiche ce qui a été préparé
// ---------------------------------------------------------------------------

void Interface::dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const
{
    fenetre.draw(panneau);
    fenetre.draw(texteNom);
    fenetre.draw(texteAge);
    fenetre.draw(texteStade);
    fenetre.draw(texteEvolution);

    for (const Jauge& jauge : jauges)
        jauge.dessiner(fenetre);

    fenetre.draw(titreEtats);
    for (std::size_t i = 0; i < textesEtats.size(); i++)
    {
        fenetre.draw(pastilles[i]);
        fenetre.draw(textesEtats[i]);
    }

    for (const Bouton& bouton : boutonsActions)
        bouton.dessiner(fenetre, souris);

    fenetre.draw(aideDemo);

    if (tempsMessage > 0.f)
    {
        fenetre.draw(fondMessage);
        fenetre.draw(texteMessage);
    }
}
