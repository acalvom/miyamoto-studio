#include "game.h"
#include <iostream>

// TODO DA-10: Recompensas
void loot(Game &g)
{
	if (!g.rewarded && g.enemy->life)
	{
		g.enemy->reward(g);
			g.wins += 1;
		std::cout "---Recompensa Entregada---";
	}
	(void)g;
}

