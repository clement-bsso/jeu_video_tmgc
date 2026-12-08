#ifndef PROMENADE_HPP
#define PROMENADE_HPP

// Le déplacement de la créature : elle marche de gauche à droite dans sa zone
// et fait demi-tour aux bords.
class Promenade
{
public:
    Promenade(float xMin, float xMax);

    void avancer(float dt, bool peutMarcher);
    void replacerAuCentre();

    float getX() const;
    int getDirection() const;
    bool estEnMarche() const;

private:
    float xMin, xMax;       // zone de promenade
    float x;                // position horizontale
    int direction;          // 1 : va vers la droite, -1 : vers la gauche
    bool marche;
};

#endif
