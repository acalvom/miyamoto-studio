#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <algorithm>
struct Stats
{
    int hp = 100, maxHp = 100, gold = 0, potions = 3, wins = 0, level = 1;
    bool defending = false;
};
class Character
{
public:
    virtual ~Character() = default;
    virtual std::string name() const = 0;
    virtual int power() const = 0;
};
class Warrior : public Character
{
public:
    std::string name() const override { return "Guerrero"; }
    int power() const override;
};
class Enemy : public Character
{
public:
    int hp;
    int maxHp;
    Enemy(int life) : hp(life), maxHp(life) {}
    virtual int reward() const = 0;
};
class Goblin : public Enemy
{
public:
    Goblin() : Enemy(60) {}
    std::string name() const override { return "Goblin"; }
    int power() const override;
    int reward() const override { return 25; }
};
class Dragon : public Enemy
{
public:
    Dragon() : Enemy(100) {}
    std::string name() const override { return "Dragon"; }
    int power() const override;
    int reward() const override { return 60; }
};
struct Game
{
    Stats player;
    std::unique_ptr<Character> hero = std::make_unique<Warrior>();
    std::unique_ptr<Enemy> enemy = std::make_unique<Goblin>();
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
