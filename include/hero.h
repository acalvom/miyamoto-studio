#pragma once

#include "character.h"

class Hero : public Character
{
public:
  int gold = 0;
  int potions = 3;
  int level = 1;
  bool defending = false;

  Hero() : Character(100) {}
};
