#include "Squirrel.hpp"

const int Squirrel::MOVES = 2;
const int Squirrel::MOVE_ENERGY = 5;

Squirrel::Squirrel()
{
  // TODO
}

Squirrel::Squirrel(int e)
{
  // TODO
}

AgentType Squirrel::get_type() const
{
  // TODO
  return NONE;
}

int Squirrel::get_energy() const
{
  // TODO
  return 0;
}

void Squirrel::energize(int e)
{
  // TODO
}

Direction Squirrel::action() const
{
  // TODO
  return RIGHT;
}

Direction Squirrel::next_action()
{
  // TODO
  return RIGHT;
}

bool Squirrel::can_act() const
{
  // TODO
  return false;
}

bool Squirrel::act()
{
  // TODO
  return false;
}