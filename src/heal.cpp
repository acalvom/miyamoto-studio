#include "game.h"

// TODO DA-06: Consumir pociones
void heal(Game &g)
{
    if (g.hero->hp <= 0 || g.hero->potions < 0 || g.hero->hp >= g.hero->maxHp)
    {
        g.message = "No se ha podido curar";
        return;
    }

    g.hero->hp += 30;
    g.hero->potions--;
    g.message = "Se ha usado una poción";
    g.message = "Se ha curado 30 puntos de vida. Pociones restantes: " + g.hero->potions;
    if (g.hero->hp > g.hero->maxHp)
    {
        g.hero->hp = g.hero->maxHp;
        
    }
}
