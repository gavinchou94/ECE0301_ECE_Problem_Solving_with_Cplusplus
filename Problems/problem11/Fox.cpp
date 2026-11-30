#include "Fox.hpp"

const int Fox::MOVES = 4;
const int Fox::MOVE_ENERGY = 7;

Fox::Fox()
{
  // TODO
}

Fox::Fox(int e)
{
  // TODO
}

AgentType Fox::get_type() const
{
  // TODO
  return NONE;
}

int Fox::get_energy() const
{
  // TODO
  return 0;
}

void Fox::energize(int e)
{
  // TODO
}

Direction Fox::action() const
{
  // TODO
  return RIGHT;
}

Direction Fox::next_action()
{
  // TODO
  return RIGHT;
}

bool Fox::can_act() const
{
  // TODO
  return false;
}

bool Fox::act()
{
  // TODO
  return false;
}