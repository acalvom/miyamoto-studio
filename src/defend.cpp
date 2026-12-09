#include "game.h"

// TODO DA-07: Defensa del heroe
void defend(Game &g)
{
    if (g.hero->hp > 0)
    {
        g.hero->defending = true;
        g.message = "Defensa activada";
    }
}
