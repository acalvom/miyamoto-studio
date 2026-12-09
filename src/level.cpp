#include "game.h"

// TODO DA-12: Progresion
void levelUp(Game &g)
{
    int targetLevel = (1 + g.wins / 2);
        if (g.hero->level < targetLevel)
        {
            g.hero->level++;
            g.hero->hp += 10;
            g.hero->maxHp += 10;
            g.message = "Subiste de nivel!";
        }
}
