#include "game.h"

// TODO DA-05: Combate basico
void attack(Game& g)
{
    if (g.hero->hp <= 0 || g.enemy->hp <= 0)
    {
        g.message = "No se realizo ningun ataque";
        return;

    }

    g.enemy->hp -= g.hero->power();

    if (g.enemy->hp < 0) g.enemy->hp = 0;
    g.message = "Ataque realizado";


}
