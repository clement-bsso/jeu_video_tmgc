#include "EcranTitre.hpp"
#include "Outils.hpp"
#include <cmath>

const sf::Color NOIR(40, 40, 40);
const std::size_t LONGUEUR_MAX_NOM = 12;

EcranTitre::EcranTitre(Partie& partie)
    : Ecran(partie, TypeEcran::TITRE),
      boutonCommencer(partie.police, "Commencer", 375.f, 395.f, 150.f, 45.f)
{
}

TypeEcran EcranTitre::gererClic(sf::Vector2f souris)
{
    if (boutonCommencer.contient(souris))
        return commencer();
    return type;
}

TypeEcran EcranTitre::gererTouche(sf::Keyboard::Key touche)
{
    if (touche == sf::Keyboard::Key::Enter)
        return commencer();
    return type;
}

// Saisie du nom de la créature
void EcranTitre::gererTexte(char32_t caractere)
{
    const char32_t TOUCHE_EFFACER = 8;

    if (caractere == TOUCHE_EFFACER)
    {
        if (!nomSaisi.empty())
            nomSaisi.pop_back();
    }
    else if (caractere >= 32 && caractere < 127 && nomSaisi.size() < LONGUEUR_MAX_NOM)
    {
        // On garde seulement les caractères simples (lettres sans accent, chiffres, espace)
        nomSaisi += static_cast<char>(caractere);
    }
}

TypeEcran EcranTitre::commencer()
{
    if (nomSaisi.empty())
        nomSaisi = "Cesichi";

    partie.nouvellePartie(nomSaisi);
    return TypeEcran::PRINCIPAL;
}

void EcranTitre::dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const
{
    const sf::Font& police = partie.police;

    dessinerPanneau(fenetre, 225.f, 130.f, 450.f, 340.f);
    dessinerTexteCentre(fenetre, police, "CESICHI", 48, sf::Color(60, 110, 170), 450.f, 190.f);
    dessinerTexteCentre(fenetre, police, "Comment s'appelle ta créature ?", 18, NOIR, 450.f, 260.f);

    // Zone de saisie, avec un curseur qui clignote au bout du nom
    bool curseurVisible = std::fmod(partie.horloge.getTempsTotal(), 1.f) < 0.5f;
    std::string texte = nomSaisi;
    if (curseurVisible)
        texte += "_";
    dessinerRectangle(fenetre, 330.f, 290.f, 240.f, 44.f, sf::Color::White, sf::Color(60, 110, 170));
    dessinerTexte(fenetre, police, texte, 22, NOIR, 342.f, 298.f);

    dessinerTexteCentre(fenetre, police, "Tape un nom puis appuie sur Entrée", 14,
                        sf::Color(110, 110, 110), 450.f, 362.f);
    boutonCommencer.dessiner(fenetre, souris);
}
