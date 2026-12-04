#pragma once

#include <string>

class Character
{
public:
  int hp;
  int maxHp;

  Character(int life) : hp(life), maxHp(life) {}

  virtual std::string name() const = 0;
  virtual int power() const = 0;

  virtual ~Character() = default;
};
