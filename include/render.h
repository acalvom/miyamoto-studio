#pragma once

#include "game.h"

#include <iostream>
#include <array>
#include <iomanip>
#include <sstream>

namespace ui
{
  // Constantes y dibujos ASCII
  inline constexpr int width = 72;

  using Art = std::array<std::string, 7>;

  inline const Art warrior = {
      R"(       /\       )",
      R"(      /__\      )",
      R"(     |o  o|   / )",
      R"(  [] |____|  /  )",
      R"(  ||/|====|-/   )",
      R"(    /|____|\    )",
      R"(      /  \      )"};

  inline const Art goblin = {
      R"(  /\       /\  )",
      R"( /  \_____/  \ )",
      R"( \  o   o   /  )",
      R"(  |   ^    |   )",
      R"(   \_www__/    )",
      R"(   /|____|\    )",
      R"(     /  \      )"};

  inline const Art dragon = {
      R"( /\          /\ )",
      R"(/  \  /\_/\ /  \)",
      R"(\   \( o o )   /)",
      R"( \__/ \_v_/\__/ )",
      R"(    /|     |\   )",
      R"(   /_|_____|_\~~)",
      R"(      /  \      )"};

  inline const Art mage = {
      R"(      /\        )",
      R"(     /  \    *  )",
      R"(    /____\   |  )",
      R"(    |o  o|   |  )",
      R"(    /|__|\---|  )",
      R"(   / |  | \  |  )",
      R"(  /__|__|__\ |  )"};

  inline const Art archer = {
      R"(      /\        )",
      R"(     /__\    )  )",
      R"(     |oo|   /|  )",
      R"(     |__|--->|  )",
      R"(    /|==|\  \|  )",
      R"(     |__|    )  )",
      R"(     /  \       )"};

  inline const Art skeleton = {
      R"(     _____      )",
      R"(    /     \     )",
      R"(   | O   O |    )",
      R"(    \_===_/     )",
      R"(    --| |--     )",
      R"(      |=|       )",
      R"(     /   \      )"};

  inline const Art orc = {
      R"(    ______      )",
      R"(   /      \  __ )",
      R"(  |  o  o  |/  \)",
      R"(  |  V__V  |\__/)",
      R"(   \______/  || )",
      R"(   /|====|\--|| )",
      R"(    /    \   || )"};

  // Funciones de UI para el juego
  inline void color(bool plain, const char *code)
  {
    if (!plain)
    {
      std::cout << code;
    }
  }

  inline std::string center(const std::string &s, int n)
  {
    if (static_cast<int>(s.size()) >= n)
      return s;
    int left = (n - static_cast<int>(s.size())) / 2;
    return std::string(left, ' ') + s + std::string(n - left - s.size(), ' ');
  }

  inline void border(const std::string &label = "", char ch = '-')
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

  inline void row(const std::string &text)
  {
    std::cout << "|" << std::left << std::setw(width) << text << "|\n";
  }

  inline void messageRows(const std::string &text)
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

  inline std::string health(int hp, int maxHp)
  {
    return bar(hp, maxHp) + " " + std::to_string(hp) + "/" + std::to_string(maxHp);
  }

  inline Art getArt(const std::string &name)
  {
    if (name == "Guerrero")
      return warrior;

    if (name == "Mago")
      return mage;

    if (name == "Arquero")
      return archer;

    if (name == "Dragon")
      return dragon;

    if (name == "Esqueleto")
      return skeleton;

    if (name == "Orco")
      return orc;

    return goblin;
  }

  inline void render(const Game &g, bool plain, bool first)
  {
    color(plain, "\033[2J\033[H\033[1;33m");
    border("MIYAMOTO STUDIO", '=');
    row(center(title(), width));
    row(center(first ? "UDIT | RPG POR TURNOS | BIENVENIDO" : "DUNGEON ARENA | RPG POR TURNOS", width));
    border("", '=');
    color(plain, "\033[0m");
    border("ARENA");

    Art heroArt = getArt(g.hero->name());
    Art enemyArt = getArt(g.enemy->name());

    for (std::size_t i = 0; i < heroArt.size(); i++)
    {
      std::cout << '|';

      color(plain, "\033[36m");
      std::cout << center(heroArt[i], 34);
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
    std::cout << center(health(g.hero->hp, g.hero->maxHp), 36);
    color(plain, "\033[31m");
    std::cout << center(health(g.enemy->hp, g.enemy->maxHp), 36);
    color(plain, "\033[0m");
    std::cout << "|\n";

    border("RECURSOS");
    color(plain, "\033[33m");
    row(center("Oro: " + std::to_string(g.hero->gold) + "   |   Pociones: " + std::to_string(g.hero->potions) + "   |   Nivel: " + std::to_string(g.hero->level), width));
    color(plain, "\033[0m");

    border("REGISTRO DE COMBATE");
    messageRows(g.message);
    border();
    if (g.hero->hp <= 0)
    {
      color(plain, "\033[1;31m");
      border("GAME OVER", '=');
      row(center("El heroe ha caido. Fin de la aventura.", width));
      row(center("Victorias: " + std::to_string(g.wins), width));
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
