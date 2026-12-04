#include "game.h"

// TODO DA-06: Consumir pociones
void heal(Game &g)
{
    g.message = "Curacion pendiente";
    if (g.hero->hp <= 0 && g.hero->potions < 0)
    {
        return;
    }

    g.gero->hp += 30;
    g.hero->potions--;
    g.message = "Se ha curado 30 puntos de vida. Quedan " + g.hero->potions ++ " pociones";
    if (g.hero->hp > g.hero->maxHp)
    {
        g.hero->hp = g.hero->maxHp;
        
    }
}
