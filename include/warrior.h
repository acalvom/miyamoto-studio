#pragma once

#include "hero.h"

class Warrior : public Hero
{
public:
  std::string name() const override { return "Guerrero"; }
  int power() const override { return 20; }
};
