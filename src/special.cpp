#include "game.h"

// TODO DA-09: Habilidad especial
void special(Game &g)
{
    if (g.hero->hp > 0 && g.enemy->hp > 0)
    {
        if (g.hero->hp > 10)
        {
            g.hero->hp -= 10;
            g.enemy->hp = g.hero->power() * 2;
            if (g.enemy->hp < 0)
            {
                g.enemy->hp = 0;
            }
            g.message = "Ataque realizado con exito.\n";

        }
        else {
            g.message = "No se puede realizar el ataque, no tienes suficiente HP.\n";
        }
    }

}
