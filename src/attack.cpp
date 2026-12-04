#include "game.h"
Hero _hero;
Enemy _enemy;

void attack(Game& g)
{
    g.message = "Ataque pendiente";

    if (_hero.hp = < 0 || _enemy.hp <= 0)
        return;

    _enemy.hp -= _hero.power();

    if (_enemy.hp < 0) _enemy.hp = 0;
}
