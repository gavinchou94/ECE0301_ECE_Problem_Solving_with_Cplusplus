Problem 11 simulator checker (provided, optional, not graded)

1. In VS Code, set the build target to "visualize" and run "CMake: Build".
2. This writes simulation_log.txt in your Problem 11 folder (next to CMakeLists.txt).
3. Load that file in the "Check my Simulator" screen of the Schenley Park game
   on Canvas. It shows "Your code" next to "Expected", tick by tick, for a few
   small scenes.

The scenes are ordered by milestone: acorns first, then squirrels, then foxes,
then the whole park. A scene whose classes are not written yet is reported as
"not implemented yet". If your code does not compile, the file says so and
holds the compiler messages. A scene that crashes or never ends is stopped and
reported; the other scenes still run.

You need Milestone 1 (the Grid template) before anything compiles.

bitmap.hpp, gif.h and GifFile.hpp in this folder are the drawing code behind
Simulator::export_image and Simulator::export_animation.

Do not edit the files in this folder. The autograder uses its own copies.
