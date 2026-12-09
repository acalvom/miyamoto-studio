#include "game.h"
#include <iostream>

// TODO DA-08: Contraataque enemigo
void enemyTurn(Game &g)
{
    int danio = g.enemy->power();

    if (g.hero->hp <= 0 || g.enemy->hp <= 0)
    {
        return;
    }
   

    if (g.hero->defending) {
        {
            danio /= 2;
            g.hero->defending = false;
        }

    } 
    g.hero->hp -= danio;

    if (g.hero->hp < 0)
    {
        g.hero->hp = 0;
    }
 
    std::cout << "Dano realizado: " << danio<<  '\n';

}
