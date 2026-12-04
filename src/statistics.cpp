#include "game.h"
#include <iostream>
#include <string>
// TODO DA-15: Estadisticas visibles
void statistics(Game &g)
{
    g.message = "Estadisticas pendientes";
    std::cout << "Victorias: " << g.wins << "  Nivel: " << g.hero->level << std::endl;
}
