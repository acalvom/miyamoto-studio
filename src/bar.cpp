#include "game.h"

// TODO DA-04: Barra de salud
std::string bar(int hp, int maxHp)
{
    (void)hp;
    (void)maxHp;

    if (hp == maxHp)
    {
        return "[##########]";
    }
    else if (hp <= (maxHp*0.75))
    {
        return "[#######...]";
    }
    else if (hp <= (maxHp*0.5))
    {
        return "[#####.....]";
    }
    else if (hp <= (maxHp*0.25))
    {
        return "[###.......]";
    }
    else
    {
        return "[..........]";
    }
}