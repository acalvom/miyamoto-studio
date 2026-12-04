#pragma once

#include "character.h"

class Enemy : public Character
{
public:
  Enemy(int life) : Character(life) {}

  virtual int reward() const = 0;
};
