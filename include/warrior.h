#pragma once

#include "hero.h"

class Warrior : public Hero
{
public:
  std::string name() const override { return "Guerrero"; }
  // TODO DA-02: Implementar la fuerza de ataque
  int power() const override { return 0; }
};
