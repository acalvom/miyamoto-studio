#pragma once

#include "enemy.h"

class Skeleton : public Enemy
{
public:
  Skeleton() : Enemy(45) {}

  std::string name() const override { return "Skeleton"; }
  // TODO DA-03: Implementar la fuerza de ataque
  int power() const override { return 9; }
  int reward() const override { return 15; }
};
