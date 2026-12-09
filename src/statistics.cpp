#include "game.h"
#include <iostream>
#include <string>
// TODO DA-15: Estadisticas visibles
void statistics(Game &g)
{
    std::cout << "Victorias: " << g.wins << "  Nivel: " << g.hero->level << std::endl;
}