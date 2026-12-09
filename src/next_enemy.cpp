#include "game.h"
#include "goblin.h"
#include "dragon.h"

// TODO DA-11: Encuentros polimorficos
void nextEnemy(Game& g)
{
	bool combate()
	{
		if (g.enemy.life > 0)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	if (combate)
	{
		g.message = "Encuentro pendiente";
	}
	else
	{
		switch (g.wins % 2) // Número de enemigos
		{
		case 0:
			// Crear un enemigo de tipo Goblin
			Goblin goblin();
			break;
		case 1:
			// Crear un enemigo de tipo Dragon
			Dragon dragon();
			break;
		}
	}