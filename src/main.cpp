#include "game.h"
#include <array>
#include <iomanip>
#include <sstream>

namespace
{
    constexpr int width = 72;
    using Art = std::array<std::string, 7>;
    const Art warrior = {R"(       /\       )", R"(      /__\      )", R"(     |o  o|   / )", R"(  [] |____|  /  )", R"(  ||/|====|-/   )", R"(    /|____|\    )", R"(      /  \      )"};
    const Art goblin = {R"(  /\       /\  )", R"( /  \_____/  \ )", R"( \  o   o   /  )", R"(  |   ^    |   )", R"(   \_www__/    )", R"(   /|____|\    )", R"(     /  \      )"};
    const Art dragon = {R"( /\          /\ )", R"(/  \  /\_/\ /  \)", R"(\   \( o o )   /)", R"( \__/ \_v_/\__/ )", R"(    /|     |\   )", R"(   /_|_____|_\~~)", R"(      /  \      )"};

    void color(bool plain, const char *code)
    {
        if (!plain)
            std::cout << code;
    }
    std::string center(const std::string &s, int n)
    {
        if (static_cast<int>(s.size()) >= n)
            return s;
        int left = (n - static_cast<int>(s.size())) / 2;
        return std::string(left, ' ') + s + std::string(n - left - s.size(), ' ');
    }
    void border(const std::string &label = "", char ch = '-')
    {
        std::cout << '+';
        if (label.empty())
            std::cout << std::string(width, ch);
        else
        {
            std::string text = " " + label + " ";
            int left = (width - static_cast<int>(text.size())) / 2;
            std::cout << std::string(left, ch) << text << std::string(width - left - text.size(), ch);
        }
        std::cout << "+\n";
    }
    void row(const std::string &text)
    {
        std::cout << "|" << std::left << std::setw(width) << text << "|\n";
    }
    void messageRows(const std::string &text)
    {
        std::istringstream input(text);
        std::string word, line;
        while (input >> word)
        {
            if (!line.empty() && line.size() + word.size() + 1 > width - 2)
            {
                row(" " + line);
                line.clear();
            }
            if (!line.empty())
                line += ' ';
            line += word;
            while (line.size() > width - 2)
            {
                row(" " + line.substr(0, width - 2));
                line.erase(0, width - 2);
            }
        }
        if (!line.empty())
            row(" " + line);
    }
    std::string health(int hp, int maxHp)
    {
        return bar(hp, maxHp) + " " + std::to_string(hp) + "/" + std::to_string(maxHp);
    }
    void render(const Game &g, bool plain, bool first)
    {
        color(plain, "\033[2J\033[H\033[1;33m");
        border("MIYAMOTO STUDIO", '=');
        row(center(title(), width));
        row(center(first ? "UDIT | RPG POR TURNOS | BIENVENIDO" : "DUNGEON ARENA | RPG POR TURNOS", width));
        border("", '=');
        color(plain, "\033[0m");
        border("ARENA");
        const Art &enemyArt = g.enemy->name() == "Dragon" ? dragon : goblin;
        for (std::size_t i = 0; i < warrior.size(); ++i)
        {
            std::cout << '|';
            color(plain, "\033[36m");
            std::cout << center(warrior[i], 34);
            color(plain, "\033[0m");
            std::cout << " VS ";
            color(plain, "\033[31m");
            std::cout << center(enemyArt[i], 34);
            color(plain, "\033[0m");
            std::cout << "|\n";
        }
        std::cout << '|';
        color(plain, "\033[32m");
        std::cout << center(g.hero->name(), 36);
        color(plain, "\033[31m");
        std::cout << center(g.enemy->name(), 36);
        color(plain, "\033[0m");
        std::cout << "|\n|";
        color(plain, "\033[32m");
        std::cout << center(health(g.player.hp, g.player.maxHp), 36);
        color(plain, "\033[31m");
        std::cout << center(health(g.enemy->hp, g.enemy->maxHp), 36);
        color(plain, "\033[0m");
        std::cout << "|\n";
        border("RECURSOS");
        color(plain, "\033[33m");
        row(center("Oro: " + std::to_string(g.player.gold) + "   |   Pociones: " + std::to_string(g.player.potions) + "   |   Nivel: " + std::to_string(g.player.level), width));
        color(plain, "\033[0m");
        border("REGISTRO DE COMBATE");
        messageRows(g.message);
        border();
        if (g.player.hp <= 0)
        {
            color(plain, "\033[1;31m");
            border("GAME OVER", '=');
            row(center("El guerrero ha caido. Fin de la aventura.", width));
            row(center("Victorias: " + std::to_string(g.player.wins), width));
            border("", '=');
            color(plain, "\033[0m");
            return;
        }
        if (g.enemy->hp <= 0)
        {
            color(plain, "\033[1;32m");
            border("VICTORIA", '=');
            row(center("Enemigo derrotado!", width));
            row(center(g.rewarded ? "Pulsa 7 para buscar otro enemigo." : "Recompensa pendiente.", width));
            border("", '=');
            color(plain, "\033[0m");
        }
        border("ACCIONES");
        row("  1. Atacar                         2. Defender");
        row("  3. Pocion                         4. Especial");
        row("  5. Inventario                     6. Estadisticas");
        row("  7. Encuentro                      0. Salir");
        border();
        std::cout << "> " << std::flush;
    }
}

int main(int argc, char **argv)
{
    bool plain = argc > 1 && std::string(argv[1]) == "--plain";
    Game g;
    std::string choice;
    std::cout << "Heroe: 1. Guerrero\n> ";
    if (!std::getline(std::cin, choice) || choice != "1")
        return 0;
    bool first = true;
    while (true)
    {
        render(g, plain, first);
        first = false;
        if (g.player.hp <= 0)
            break;
        if (!std::getline(std::cin, choice) || choice == "0")
            break;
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
            heal(g);
        else if (choice == "4")
        {
            special(g);
            enemyTurn(g);
        }
        else if (choice == "5")
            inventory(g);
        else if (choice == "6")
            statistics(g);
        else if (choice == "7")
            nextEnemy(g);
        else
            g.message = "Opcion no valida";
        loot(g);
        levelUp(g);
    }
    std::cout << "Hasta la proxima aventura!\n";
}
