#include "game.h"
#include "render.h"

#include <iostream>

using namespace std;

int main(int argc, char **argv)
{
    bool plain = argc > 1 && string(argv[1]) == "--plain";

    // Crear la partida
    Game g;
    string choice;

    // Seleccionar el heroe
    cout << "Heroe: 1. Guerrero\n> ";

    if (!getline(cin, choice) || choice != "1")
        return 0;

    // DA-21: Ampliar el selector en la fase II.

    bool first = true;

    // Bucle principal del juego
    while (true)
    {
        // Mostrar el estado de la partida
        ui::render(g, plain, first);
        first = false;

        // Comprobar si el heroe ha muerto
        if (g.hero->hp <= 0)
            break;

        // Leer la opcion del jugador
        if (!getline(cin, choice) || choice == "0")
            break;

        // Ejecutar la accion seleccionada
        if (choice == "1")
        {
            attack(g);
            enemyTurn(g);
        }
        else if (choice == "2")
        {
            defend(g);
            enemyTurn(g);
        }
        else if (choice == "3")
        {
            heal(g);
        }
        else if (choice == "4")
        {
            bool canAttack = g.hero->hp > 10 && g.enemy->hp > 0;

            special(g);

            if (canAttack)
                enemyTurn(g);
        }
        else if (choice == "5")
        {
            inventory(g);
        }
        else if (choice == "6")
        {
            statistics(g);
        }
        else if (choice == "7")
        {
            nextEnemy(g);
        }
        else
        {
            g.message = "Opcion no valida";
        }

        // Comprobar recompensas y subida de nivel
        loot(g);
        levelUp(g);
    }

    cout << "Hasta la proxima aventura!\n";

    return 0;
}
