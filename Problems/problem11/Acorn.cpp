#include "Acorn.hpp"

const int Acorn::PHOTO_ENERGY = 5;
const int Acorn::GROW_ENERGY = 20;
const int Acorn::MOVES = 4;

Acorn::Acorn()
{
    // TODO
}

Acorn::Acorn(int e)
{
    // TODO
}

AgentType Acorn::get_type() const
{
    // TODO
    return NONE;
}

int Acorn::get_energy() const
{
    // TODO
    return 0;
}

void Acorn::energize(int e)
{
    // TODO
}

Direction Acorn::action() const
{
    // TODO
    return RIGHT;
}

Direction Acorn::next_action()
{
    // TODO
    return RIGHT;
}

bool Acorn::can_act() const
{
    // TODO
    return false;
}

bool Acorn::act()
{
    // TODO
    return false;
}