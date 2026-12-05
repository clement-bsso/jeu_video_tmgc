#include "MiniJeu.hpp"

MiniJeu::MiniJeu(const sf::Font& police, const std::string& nom)
    : police(police), nom(nom), termine(false), resultat(Resultat::EGALITE)
{
}

MiniJeu::~MiniJeu()
{
}

const std::string& MiniJeu::getNom() const
{
    return nom;
}

bool MiniJeu::estTermine() const
{
    return termine;
}

Resultat MiniJeu::getResultat() const
{
    return resultat;
}

void MiniJeu::terminer(Resultat resultatFinal)
{
    termine = true;
    resultat = resultatFinal;
}
