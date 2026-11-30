#ifndef SIMULATOR_HPP
#define SIMULATOR_HPP

#include <ostream>
#include <string>

#include "Grid.hpp"
#include "Agent.hpp"
#include "Acorn.hpp"
#include "Squirrel.hpp"
#include "Fox.hpp"

/*
TODO (see the problem statement for each step)
  Milestone 1:           change "Grid simgrid;" to "Grid<Agent> simgrid;" (private section below).
  Milestone 2, Step 2b:  Simulator.cpp: get_type, set, done, update_acorn
  Milestone 3, Step 3b:  Simulator.cpp: update_squirrel
  Milestone 4:           Simulator.cpp: update_fox, and update_squirrel must not move onto a FOX
  Everything else in Simulator is provided; no changes needed.
*/
class Simulator
{
public:
      Simulator();
      Simulator(int start_size);
      int size() const;
      AgentType get_type(Location loc) const;
      bool set(Location loc, AgentType atype);
      bool done() const;
      bool remove(Location loc);
      void clear();
      bool energize(Location loc, int energy);
      void update();

      /*
      Writes a bitmap of the current grid to outfile (for example "output.bmp"), in the same style as
      export_animation: green checkerboard, gold circle = Acorn, blue square = Squirrel, red triangle = Fox,
      each with its energy (grids above 16 x 16 show no numbers). Returns false if the file cannot be created.
      */
      bool export_image(std::string outfile);

      /*
      Writes outfile.gif: tick 0 plus one frame per update, so steps + 1 frames.
      delay is in hundredths of a second per frame. Advances the simulation by steps ticks.
      Returns false if the name is empty, steps is negative, delay is outside 1..6000,
      the grid is larger than 100 x 100, or the file cannot be created.
      */
      bool export_animation(std::string outfile, int steps, int delay = 50);

      /*
      Writes the grid as text to out: tick 0 plus one frame per update, so steps + 1 frames.
      A frame is one line "TICK <tick> <done>" (done is 1 or 0), then one line "ROW <row> <cells>"
      per row, tab separated. A cell is "." if empty, otherwise A, S or F followed by the energy (S20).
      Advances the simulation by steps ticks. Used by the optional "visualize" build target.
      Returns false if steps is negative, the grid is larger than 100 x 100, or out cannot be written.
      */
      bool export_trace(std::ostream &out, int steps);

private:
      Grid simgrid; // TODO (Milestone 1): Grid<Agent> simgrid;
      Location loc_from_direction(Location loc, Direction dir);
      void update_acorn(Location loc);
      void update_squirrel(Location loc);
      void update_fox(Location loc);
};

#endif