#pragma once

#include "enemy.h"

class Goblin : public Enemy
{
public:
  Goblin() : Enemy(60) {}

  std::string name() const override { return "Goblin"; }
  // TODO DA-03: Implementar la fuerza de ataque
  int power() const override { return 12; }
  int reward() const override { return 25; }
};
