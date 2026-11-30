#ifndef FOX_HPP
#define FOX_HPP

#include "Agent.hpp"

/*
TODO (Milestone 4 of the problem statement)
  1. Fox.hpp: add the private members you need under "private:".
  2. Fox.cpp: write every method body marked TODO:
       constructors:  Fox(), Fox(int e)
       getters:       get_type, get_energy
       energy:        energize
       direction:     action, next_action
       acting:        can_act, act
*/
class Fox : public Agent
{
private:
  // TODO: your private members

public:
  static const int MOVES;
  static const int MOVE_ENERGY;
  Fox();
  Fox(int e);
  AgentType get_type() const;
  int get_energy() const;
  void energize(int e);
  Direction action() const;
  Direction next_action();
  bool can_act() const;
  bool act();
};

#endif