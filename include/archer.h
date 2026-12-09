#pragma once

#include "hero.h"

class Archer : public Hero
{
public:
  std::string name() const override { return "Arquero"; }
  int power() const override { return 24; }
};
