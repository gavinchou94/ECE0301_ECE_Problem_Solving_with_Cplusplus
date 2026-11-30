#ifndef ACORN_HPP
#define ACORN_HPP

#include "Agent.hpp"

/*
TODO (Milestone 2, Step 2a of the problem statement)
  1. Acorn.hpp: add the private members you need under "private:".
  2. Acorn.cpp: write every method body marked TODO:
       constructors:  Acorn(), Acorn(int e)
       getters:       get_type, get_energy
       energy:        energize
       direction:     action, next_action
       acting:        can_act, act
*/
class Acorn : public Agent
{
private:
  // TODO: your private members

public:
  static const int PHOTO_ENERGY;
  static const int GROW_ENERGY;
  static const int MOVES;

  Acorn();
  Acorn(int e);
  AgentType get_type() const;
  int get_energy() const;
  void energize(int e);
  Direction action() const;
  Direction next_action();
  bool can_act() const;
  bool act();
};

#endif