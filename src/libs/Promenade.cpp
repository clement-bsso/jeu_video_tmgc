#include "Promenade.hpp"

const float VITESSE_MARCHE = 40.f;      // pixels par seconde

Promenade::Promenade(float xMin, float xMax)
    : xMin(xMin), xMax(xMax), x((xMin + xMax) / 2.f), direction(1), marche(false)
{
}

void Promenade::avancer(float dt, bool peutMarcher)
{
    marche = peutMarcher;
    if (!marche)
        return;

    x += direction * VITESSE_MARCHE * dt;
    if (x > xMax) { x = xMax; direction = -1; }     // demi-tour au bord
    if (x < xMin) { x = xMin; direction = 1; }
}

void Promenade::replacerAuCentre()
{
    x = (xMin + xMax) / 2.f;
    direction = 1;
}

float Promenade::getX() const
{
    return x;
}

int Promenade::getDirection() const
{
    return direction;
}

bool Promenade::estEnMarche() const
{
    return marche;
}
