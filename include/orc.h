#pragma once

#include "enemy.h"

class Orc : public Enemy
{
public:
  Orc() : Enemy(80) {}

  std::string name() const override { return "Orc"; }
  // TODO DA-03: Implementar la fuerza de ataque
  int power() const override { return 18; }
  int reward() const override { return 40; }
};
