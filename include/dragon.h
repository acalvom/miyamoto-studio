#pragma once

#include "enemy.h"

class Dragon : public Enemy
{
public:
  Dragon() : Enemy(100) {}

  std::string name() const override { return "Dragon"; }
  // TODO DA-13: Implementar la fuerza de ataque
  int power() const override { return 0; }
  int reward() const override { return 60; }
};
