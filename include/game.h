#pragma once

#include <string>
#include <memory>

#include "hero.h"
#include "enemy.h"
#include "warrior.h"
#include "archer.h"
#include "goblin.h"
#include "skeleton.h"
#include "orc.h"

struct Game
{
    std::unique_ptr<Hero> hero = std::make_unique<Warrior>();
    std::unique_ptr<Hero> hero = std::make_unique<Archer>();
    std::unique_ptr<Enemy> enemy = std::make_unique<Goblin>();
    std::unique_ptr<Enemy> enemy = std::make_unique<Skeleton>();
    std::unique_ptr<Enemy> enemy = std::make_unique<Orc>();

    int wins = 0;
    bool rewarded = false;

    std::string message = "Bienvenido a Miyamoto Studio: Dungeon Arena";
};

std::string title();
std::string bar(int hp, int maxHp);

void attack(Game &g);
void heal(Game &g);
void defend(Game &g);
void enemyTurn(Game &g);
void special(Game &g);
void loot(Game &g);
void nextEnemy(Game &g);
void inventory(Game &g);
void statistics(Game &g);
void levelUp(Game &g);
