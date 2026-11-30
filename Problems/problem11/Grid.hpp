#ifndef GRID_HPP
#define GRID_HPP

struct Location
{
  int row;
  int col;
};

/*
TODO (Milestone 1 of the problem statement)
  1. Grid.hpp: make Grid a template class (the cells hold T* instead of int*).
  2. Grid.hpp: add #include "Grid.tpp" just above #endif.
  3. Grid.tpp: turn every method definition into a template definition.
  4. Simulator.hpp: change "Grid simgrid;" to "Grid<Agent> simgrid;".
*/
class Grid // TODO: make this a template class
{
private:
  int size;
  int **data;

public:
  static const int DEFAULT_SIZE;
  Grid();
  Grid(int start_size);
  // Copying a grid of owning pointers is not supported.
  Grid(const Grid &gcopy) = delete;
  Grid operator=(const Grid &g) = delete;
  ~Grid();
  int get_size() const;
  int *get_cell(Location loc) const;
  void set_cell(Location loc, int *val);
  bool move(Location from, Location to);
  void clear();
  void resize(int new_size);
};

#endif