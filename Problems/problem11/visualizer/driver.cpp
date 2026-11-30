// Probe program for the Problem 11 trace checker (provided, do not edit; not graded).
// Built and run by the "visualize" build target (see visualize.cmake). It is compiled once
// with your classes and then started once per scene, so a crash or an endless loop in one
// scene does not lose the others.
//
//   viz count              prints the number of scenes
//   viz <k> <file>         runs scene k (1 = first) and writes its trace to <file>
//
// The trace goes to a file, not to the screen, so anything your own code prints does not
// end up in it. Output is line based, tab separated, and flushed after every line so that
// a crash still leaves everything written so far.
//
// Format of simulation_log.txt. Fields are separated by one tab. visualize.cmake writes the
// lines marked (cmake); this program writes the rest.
//
//   P11VIZ  1                              (cmake) first line: format name and version
//   BUILD   ok                             (cmake) your classes compiled with this program
//   BUILD   fail                           (cmake) they did not; no scene was run
//   LOG     <text>                         (cmake) one line of the compiler output, only after
//                                                  BUILD fail (at most 6000 characters in total)
//   SCENES  <n>                            (cmake) number of scenes, only after BUILD ok
//   RUNFAIL <code>                         (cmake) the program could not even report its scenes
//
// Then, for each scene k = 1..n, in this order:
//
//   RUN     <k>                            (cmake) scene k starts
//   SCENE   <id> <milestone> <size> <steps> <title>
//                                          id: short name without spaces
//                                          milestone: 2a, 2b, 3, 4 or park
//                                          size: the grid is size x size
//                                          steps: number of update() calls
//   PLACE   <row> <col> <type> <energy>    one line per agent, in the order they are set.
//                                          type: A (Acorn), S (Squirrel) or F (Fox).
//                                          energy: the second argument of
//                                          Simulator::energize(loc, energy), called right
//                                          after set, or "-" if energize is not called.
//                                          (Acorn::energize(e) adds e + PHOTO_ENERGY.)
//   SETFAIL <row> <col> <type> <reason> <got>
//                                          a PLACE line that did not work. reason is
//                                            set       set() returned false
//                                            type      set() returned true, but get_type()
//                                                      then gave <got> (".", A, S, F or ?)
//                                            energize  energize() returned false
//                                          got is "-" unless reason is type
//   NOTIMPL                                no agent of the scene could be placed, so the
//                                          classes it needs are not implemented yet
//   TICK    <tick> <done>                  start of a frame; tick 0 is the grid before the
//                                          first update(). done is 1 if done() returned
//                                          true, else 0
//   ROW     <row> <cell> ... <cell>        one line per row after each TICK, one cell per
//                                          column. A cell is "." if empty, otherwise the
//                                          type letter followed by the energy: A5, S20, F49
//                                          ("?" in place of a letter or a number means the
//                                          Simulator gave an answer that makes no sense)
//   EXC     <where> <type: message>        an exception was caught. where is construct,
//                                          set, energize or run; the scene stops for
//                                          construct and run
//   TRACEFAIL                              export_trace returned false
//   END     <id>                           this program reached the end of the scene
//   EXIT    <k> <code>                     (cmake) how the scene's process ended: 0 is
//                                                  normal; anything else is a crash, given
//                                                  as a number or as text such as
//                                                  "Segmentation fault"
//   TIMEOUT <k> <seconds>                  (cmake) the scene was stopped after this many
//                                                  seconds (endless loop); written in
//                                                  place of EXIT
//
// A scene with all steps + 1 frames, an END line and EXIT 0 ran to the end.

#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

#include "Simulator.hpp"

struct Place {
    int row;
    int col;
    AgentType type;
    bool boost;  // true: call energize(loc, energy) right after set
    int energy;
};

struct Scene {
    std::string id;
    std::string milestone;
    std::string title;
    int size;
    int steps;
    std::vector<Place> places;
};

// The scenes, ordered by milestone. Each one is small enough to follow by hand.
static std::vector<Scene> all_scenes()
{
    const bool NO = false, YES = true;
    return {
        {"acorn_place", "2a", "Three acorns are placed, no update", 3, 0,
            {{0, 0, ACORN, NO, 0}, {1, 1, ACORN, YES, 10}, {2, 2, ACORN, YES, -5}}},

        // the same start as "Test Simulator Acorn actions" in test_sim.cpp (acorn_animation.gif)
        {"acorn_lone", "2b", "One acorn with plenty of energy grows on all four sides", 15, 5,
            {{5, 5, ACORN, YES, 4 * Acorn::GROW_ENERGY}}},

        {"acorn_blocked", "2b", "An acorn in the corner: the edge and a neighbor block it", 4, 8,
            {{0, 0, ACORN, YES, 80}, {0, 1, ACORN, NO, 0}}},

        {"squirrel_lone", "3", "One squirrel moves until its energy is gone", 6, 6,
            {{4, 5, SQUL, NO, 0}}},

        {"squirrel_eats", "3", "A squirrel eats the acorns on its way", 5, 8,
            {{3, 2, SQUL, NO, 0}, {2, 2, ACORN, NO, 0}, {1, 1, ACORN, NO, 0}}},

        {"squirrel_stack", "3", "Two squirrels, one above the other, at the top edge", 4, 6,
            {{0, 2, SQUL, NO, 0}, {1, 2, SQUL, NO, 0}}},

        {"fox_lone", "4", "One fox moves until its energy is gone", 5, 9,
            {{4, 3, FOX, NO, 0}}},

        {"fox_eats", "4", "A fox catches a squirrel", 5, 8,
            {{4, 1, FOX, NO, 0}, {3, 2, SQUL, NO, 0}}},

        {"fox_blocked", "4", "An acorn is in the way of a fox", 4, 8,
            {{3, 2, FOX, NO, 0}, {1, 2, ACORN, NO, 0}}},

        {"squirrel_fox", "4", "A squirrel under a fox in the corner", 3, 3,
            {{0, 0, FOX, NO, 0}, {1, 0, SQUL, NO, 0}}},

        {"fox_fox", "4", "Two foxes in the corner", 3, 3,
            {{0, 0, FOX, NO, 0}, {1, 0, FOX, NO, 0}}},

        // the commented-out test "the whole park" at the end of test_sim.cpp (my_park.gif)
        {"park", "park", "The whole park from the top of the problem statement", 9, 18,
            {{2, 6, ACORN, YES, 10}, {5, 2, ACORN, YES, 5}, {6, 6, ACORN, YES, 10},
             {3, 3, ACORN, YES, 0}, {7, 4, ACORN, YES, -5}, {1, 2, ACORN, YES, 5},
             {8, 7, SQUL, NO, 0}, {7, 3, SQUL, NO, 0}, {4, 7, SQUL, NO, 0},
             {8, 5, FOX, NO, 0}, {6, 8, FOX, NO, 0}}},
    };
}

static std::string clean(const char* s)
{
    std::string out(s);
    for (std::size_t i = 0; i < out.size(); i++) {
        if (out[i] == '\t' || out[i] == '\n' || out[i] == '\r') {
            out[i] = ' ';
        }
    }
    return out;
}

// runs f and returns "ok" or "type: message"
static std::string attempt(const std::function<void()>& f)
{
    try {
        f();
    }
    catch (const std::out_of_range& e) {
        return "std::out_of_range: " + clean(e.what());
    }
    catch (const std::invalid_argument& e) {
        return "std::invalid_argument: " + clean(e.what());
    }
    catch (const std::logic_error& e) {
        return "std::logic_error: " + clean(e.what());
    }
    catch (const std::bad_alloc& e) {
        return "std::bad_alloc: " + clean(e.what());
    }
    catch (const std::exception& e) {
        return "std::exception: " + clean(e.what());
    }
    catch (...) {
        return "unknown exception: (not derived from std::exception)";
    }
    return "ok";
}

static std::string letter(AgentType type)
{
    switch (type) {
        case ACORN: return "A";
        case SQUL:  return "S";
        case FOX:   return "F";
        case NONE:  return ".";
    }
    return "?";
}

// writes one whole line and flushes it
static void put(std::ostream& out, const std::string& text)
{
    out << text + "\n" << std::flush;
}

static void run_scene(const Scene& sc, std::ostream& out)
{
    // the scene itself comes first, before any of your code runs
    put(out, "SCENE\t" + sc.id + "\t" + sc.milestone + "\t" + std::to_string(sc.size) + "\t" +
             std::to_string(sc.steps) + "\t" + sc.title);
    for (const Place& p : sc.places) {
        put(out, "PLACE\t" + std::to_string(p.row) + "\t" + std::to_string(p.col) + "\t" + letter(p.type) +
                 "\t" + (p.boost ? std::to_string(p.energy) : "-"));
    }

    std::unique_ptr<Simulator> si;
    std::string result = attempt([&]() { si = std::make_unique<Simulator>(sc.size); });
    if (result != "ok") {
        put(out, "EXC\tconstruct\t" + result);
        put(out, "END\t" + sc.id);
        return;
    }

    int placed = 0;
    for (const Place& p : sc.places) {
        Location loc{p.row, p.col};
        std::string where = std::to_string(p.row) + "\t" + std::to_string(p.col) + "\t" + letter(p.type);

        bool ok = false;
        AgentType got = NONE;
        result = attempt([&]() {
            ok = si->set(loc, p.type);
            if (ok) {
                got = si->get_type(loc);
            }
        });
        if (result != "ok") {
            put(out, "EXC\tset\t" + result);
            continue;
        }
        if (!ok) {
            put(out, "SETFAIL\t" + where + "\tset\t-");
            continue;
        }
        if (got != p.type) {
            put(out, "SETFAIL\t" + where + "\ttype\t" + letter(got));
            continue;
        }
        placed++;

        if (p.boost) {
            result = attempt([&]() { ok = si->energize(loc, p.energy); });
            if (result != "ok") {
                put(out, "EXC\tenergize\t" + result);
            }
            else if (!ok) {
                put(out, "SETFAIL\t" + where + "\tenergize\t-");
            }
        }
    }
    if (placed == 0) {
        put(out, "NOTIMPL");
    }

    bool ok = false;
    result = attempt([&]() { ok = si->export_trace(out, sc.steps); });
    if (result != "ok") {
        put(out, "EXC\trun\t" + result);
    }
    else if (!ok) {
        put(out, "TRACEFAIL");
    }
    put(out, "END\t" + sc.id);
}

int main(int argc, char* argv[])
{
    const std::vector<Scene> scenes = all_scenes();

    if (argc == 2 && std::string(argv[1]) == "count") {
        std::cout << scenes.size() << std::endl;
        return 0;
    }
    if (argc != 3) {
        std::cerr << "usage: viz count | viz <scene number> <output file>" << std::endl;
        return 2;
    }

    int k = std::atoi(argv[1]);
    if (k < 1 || k > int(scenes.size())) {
        std::cerr << "no scene number " << argv[1] << std::endl;
        return 2;
    }
    std::ofstream out(argv[2]);
    if (!out) {
        std::cerr << "cannot write " << argv[2] << std::endl;
        return 2;
    }

    run_scene(scenes[k - 1], out);
    return 0;
}
