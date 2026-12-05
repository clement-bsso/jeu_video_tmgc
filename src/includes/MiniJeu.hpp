#ifndef MINI_JEU_HPP
#define MINI_JEU_HPP

#include <string>
#include <SFML/Graphics.hpp>

enum class Resultat { VICTOIRE, EGALITE, DEFAITE };

// Classe de base de tous les mini-jeux.
// Le jeu principal ne connaît que cette classe : il range tous les mini-jeux dans une liste
// et les lance de la même façon. Pour en ajouter un, on écrit une classe qui hérite de MiniJeu,
// puis on l'ajoute à la liste dans le constructeur de Jeu : rien d'autre à modifier.
class MiniJeu
{
public:
    MiniJeu(const sf::Font& police, const std::string& nom);
    virtual ~MiniJeu();

    // Ce que chaque mini-jeu doit obligatoirement savoir faire
    virtual void demarrer() = 0;                        // commence une nouvelle partie
    virtual void gererClic(sf::Vector2f souris) = 0;
    virtual void dessiner(sf::RenderWindow& fenetre, sf::Vector2f souris) const = 0;

    // Commun à tous les mini-jeux
    const std::string& getNom() const;                  // sert de texte au bouton qui le lance
    bool estTermine() const;
    Resultat getResultat() const;

protected:
    void terminer(Resultat resultatFinal);              // à appeler quand la partie est finie

    const sf::Font& police;
    std::string nom;
    bool termine;
    Resultat resultat;
};

#endif
